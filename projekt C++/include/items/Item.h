#pragma once
#include <string>
#include <iostream>

enum class Rarity {
    Common,
    Rare,
    Epic,
    Mythic
};

class Item {
protected:
    std::string name;
    std::string description;
    Rarity rarity;
    int value;

public:
    Item(std::string n, std::string d, Rarity r, int v);
    virtual ~Item() = default;

    virtual void display() const = 0;
    
    // Wirtualna metoda do klonowania (wymóg do glebokiego kopiowania wektora)
    virtual Item* clone() const = 0;

    std::string getName() const { return name; }
    std::string getDescription() const { return description; }
    Rarity getRarity() const { return rarity; }
    int getValue() const { return value; }

    friend std::ostream& operator<<(std::ostream& os, const Item& item);
};