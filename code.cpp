#include "code.h"

/* =========================
   Helper
   ========================= */
static int clamp(int value)
{
    if (value < 0) return 0;
    if (value > 100) return 100;
    return value;
}

/* =========================
   Pet implementation
   ========================= */
Pet::Pet()
    : m_name("Unknown"),
      m_species(Species::DOG),
      m_hunger(50),
      m_energy(50),
      m_happiness(50)
{
}

Pet::Pet(const std::string& pet_name,
         Species pet_species,
         int hunger,
         int energy,
         int happiness)
    : m_name(pet_name),
      m_species(pet_species),
      m_hunger(clamp(hunger)),
      m_energy(clamp(energy)),
      m_happiness(clamp(happiness))
{
}

std::string Pet::getName() const
{
    return m_name;
}

int Pet::getWellBeingScore() const
{
    double score =
        (100 - m_hunger) * 0.4 +
        m_energy * 0.3 +
        m_happiness * 0.3;

    return static_cast<int>(score + 0.5);
}

void Pet::feed()
{
    m_hunger = clamp(m_hunger - 20);
    m_happiness = clamp(m_happiness + 5);
}

void Pet::play()
{
    m_energy = clamp(m_energy - 10);
    m_happiness = clamp(m_happiness + 15);
    m_hunger = clamp(m_hunger + 5);
}

void Pet::rest()
{
    m_energy = clamp(m_energy + 20);
}

/* =========================
   Owner implementation
   ========================= */
Owner::Owner()
    : m_name("Unknown"),
      m_pet_list(nullptr),
      m_num_of_pets(0)
{
}

Owner::Owner(const std::string& owner_name)
    : m_name(owner_name),
      m_pet_list(nullptr),
      m_num_of_pets(0)
{
}

Owner::Owner(const Owner& owner)
    : m_name(owner.m_name),
      m_num_of_pets(owner.m_num_of_pets)
{
    if (m_num_of_pets == 0)
    {
        m_pet_list = nullptr;
    }
    else
    {
        m_pet_list = new Pet[m_num_of_pets];
        for (int i = 0; i < m_num_of_pets; ++i)
        {
            m_pet_list[i] = owner.m_pet_list[i];
        }
    }
}

Owner::~Owner()
{
    delete[] m_pet_list;
}

int Owner::getPetCount() const
{
    return m_num_of_pets;
}

bool Owner::adoptPet(const Pet& pet)
{
    for (int i = 0; i < m_num_of_pets; ++i)
    {
        if (m_pet_list[i].getName() == pet.getName())
            return false;
    }

    Pet* new_list = new Pet[m_num_of_pets + 1];

    for (int i = 0; i < m_num_of_pets; ++i)
    {
        new_list[i] = m_pet_list[i];
    }

    new_list[m_num_of_pets] = pet;

    delete[] m_pet_list;
    m_pet_list = new_list;
    ++m_num_of_pets;

    return true;
}

bool Owner::removePet(const std::string& pet_name)
{
    int index = -1;
    for (int i = 0; i < m_num_of_pets; ++i)
    {
        if (m_pet_list[i].getName() == pet_name)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
        return false;

    Pet* new_list = nullptr;

    if (m_num_of_pets > 1)
    {
        new_list = new Pet[m_num_of_pets - 1];
        int j = 0;
        for (int i = 0; i < m_num_of_pets; ++i)
        {
            if (i != index)
                new_list[j++] = m_pet_list[i];
        }
    }

    delete[] m_pet_list;
    m_pet_list = new_list;
    --m_num_of_pets;

    return true;
}

bool Owner::transferPetTo(const std::string& pet_name, Owner& other_owner)
{
    for (int i = 0; i < m_num_of_pets; ++i)
    {
        if (m_pet_list[i].getName() == pet_name)
        {
            if (!other_owner.adoptPet(m_pet_list[i]))
                return false;

            removePet(pet_name);
            return true;
        }
    }
    return false;
}

/* =========================
   Free function
   ========================= */
bool isPetBelongsToOwner(const Pet& pet, const Owner& owner)
{
    for (int i = 0; i < owner.m_num_of_pets; ++i)
    {
        if (owner.m_pet_list[i].getName() == pet.getName())
        {
            return true;
        }
    }
    return false;
}
