#ifndef CODE_H
#define CODE_H

#include <string>

/* =========================
   Species enum
   ========================= */
enum class Species
{
    DOG,
    CAT,
    BIRD,
    FISH
};

/* =========================
   Pet class
   ========================= */
class Pet
{
private:
    std::string m_name;
    Species     m_species;
    int         m_hunger;
    int         m_energy;
    int         m_happiness;

public:
    Pet();
    Pet(const std::string& pet_name,
        Species pet_species,
        int hunger,
        int energy,
        int happiness);

    std::string getName() const;
    int getWellBeingScore() const;

    void feed();
    void play();
    void rest();
};

/* =========================
   Owner class
   ========================= */
class Owner
{
private:
    std::string m_name;
    Pet*        m_pet_list;
    int         m_num_of_pets;

public:
    Owner();
    Owner(const std::string& owner_name);
    Owner(const Owner& owner);
    ~Owner();

    int getPetCount() const;

    bool removePet(const std::string& pet_name);
    bool adoptPet(const Pet& pet);
    bool transferPetTo(const std::string& pet_name, Owner& other_owner);

    // Required for isPetBelongsToOwner
    friend bool isPetBelongsToOwner(const Pet& pet, const Owner& owner);
};

/* =========================
   Free function
   ========================= */
bool isPetBelongsToOwner(const Pet& pet, const Owner& owner);

#endif
