#pragma once
#include "Item.h"

class Weapon : public Item {
private:
    int damage;
    void drawAsciiSword() const;

public:
    Weapon(std::string n, std::string d, Rarity r, int v, int dmg);
    
    void display() const override;
    Item* clone() const override;
    
    Weapon& operator+=(int extraDamage);
    int getDamage() const { return damage; }
};