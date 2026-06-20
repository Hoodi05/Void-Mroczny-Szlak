#include "../../include/items/Potion.h"

// Lista inicjalizacyjna wywoluje konstruktor klasy bazowej Item
Potion::Potion(std::string n, std::string d, Rarity r, int v, int hp)
    : Item(n, d, r, v), healingPower(hp) {
}

// Głębokie kopiowanie
Item* Potion::clone() const {
    return new Potion(*this);
}

void Potion::drawAsciiPotion() const {
    std::cout << R"(
                 _____
                `.___,'
                 (___)
                 <   >
                  ) (
                 /`-.|
                /    \
               /      \
              /        \
             /==========\
            /  * * * \
           / * * * * \
          |================|
           \              /
            `============'
    )" << "\n";
}

// Nadpisana metoda display (zauważ, że wypisujemy tu "Leczenie" zamiast "Obrażenia")
void Potion::display() const {
    std::cout << "================================================================================\n";
    std::cout << "  MIKSTURA: " << name << "\n";
    std::cout << "  Leczenie: +" << healingPower << " HP  |  Wartosc: " << value << " zl\n";
    std::cout << "================================================================================\n";
    
    drawAsciiPotion();
    
    std::cout << "================================================================================\n";
    std::cout << "  " << description << "\n";
    std::cout << "================================================================================\n";
}