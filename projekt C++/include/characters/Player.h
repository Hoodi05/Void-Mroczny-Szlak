#pragma once
#include <string>
#include <vector>
#include "../items/Item.h"

class Player {
private:
    std::string name;
    int health;
    int gold;
    
    // Użycie STL - wektor przechowujący wskaźniki na polimorficzne przedmioty
    std::vector<Item*> inventory; 

public:
    // Zwykły konstruktor
    Player(std::string n);

    // DESTRUKTOR (Wymóg: Zarządzanie pamięcią)
    ~Player();

    // KONSTRUKTOR KOPIUJĄCY (Wymóg: Zarządzanie pamięcią)
    Player(const Player& other);

    // Metody do obsługi ekwipunku
    void addItem(Item* item);
    void showInventory() const;

    bool upgradeWeaponInInventory();
    bool spendGold(int amount);

    void takeDamage(int amount);
    void addGold(int amount);
    int getHealth() const { return health; }
    int getBestWeaponDamage() const;

    // Gettery
    std::string getName() const { return name; }
    int getGold() const { return gold; }
};