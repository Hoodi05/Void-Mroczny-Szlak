#pragma once
#include "Item.h"

class Potion : public Item {
private:
    int healingPower; // Ile HP leczy potka

    // Prywatna metoda do rysowania flaszki
    void drawAsciiPotion() const;

public:
    // Konstruktor
    Potion(std::string n, std::string d, Rarity r, int v, int hp);

    // Nadpisujemy wirtualne metody!
    void display() const override;
    Item* clone() const override;

    int getHealingPower() const { return healingPower; }
};