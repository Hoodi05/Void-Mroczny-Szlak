#include "../../include/characters/Player.h"
#include "../../include/items/Weapon.h"
#include <iostream>

// Konstruktor
Player::Player(std::string n) : name(n), health(100), gold(150) {}

// DESTRUKTOR - Zwalnia pamięć po wszystkich przedmiotach w wektorze
Player::~Player() {
    for (Item* item : inventory) {
        delete item; // Zapobiega wyciekom pamięci!
    }
    inventory.clear();
}

// KONSTRUKTOR KOPIUJĄCY - Głębokie kopiowanie (Deep Copy)
Player::Player(const Player& other) 
    : name(other.name), health(other.health), gold(other.gold) {
    
    // Klonujemy każdy przedmiot z wektora kopiowanego gracza, 
    // zeby nie wspoldzielic wskaznikow w pamieci!
    for (Item* item : other.inventory) {
        this->inventory.push_back(item->clone());
    }
}

// Dodawanie do plecaka
void Player::addItem(Item* item) {
    inventory.push_back(item);
}

// Wyświetlanie plecaka
void Player::showInventory() const {
    std::cout << "\n================================================================================\n";
    std::cout << "  EKWIPUNEK: " << name << " | Zloto: " << gold << " | HP: " << health << "\n";
    
    if (inventory.empty()) {
        std::cout << "================================================================================\n";
        std::cout << "  Plecak jest pusty...\n";
        std::cout << "================================================================================\n";
    } else {
        // Pętla przechodząca przez przedmioty
        for (size_t i = 0; i < inventory.size(); ++i) {
            std::cout << "\n  [ SLOT " << i + 1 << " ]\n";
            // TUTAJ JEST MAGIA: Wywołujemy polimorficzną metodę, która wie, jak się narysować!
            inventory[i]->display(); 
        }
    }
}

bool Player::upgradeWeaponInInventory() {
    for (Item* item : inventory) {
        // dynamic_cast sprawdza, czy dany Item to w rzeczywistosci Weapon
        Weapon* weapon = dynamic_cast<Weapon*>(item);
        
        if (weapon != nullptr) {
            // Jesli to jest bron, uzywamy naszego przeciazonego operatora += !
            *weapon += 5; // Dodajemy 5 punktow obrazen
            
            std::cout << "  [SUKCES] Kowal ulepszyl Twoj " << weapon->getName() << "!\n";
            std::cout << "  Nowe obrazenia: " << weapon->getDamage() << "\n";
            return true; // Ulepszylismy, wiec konczymy
        }
    }
    return false; // Przeszukalismy caly plecak i zadnej broni nie bylo
}

bool Player::spendGold(int amount) {
    if (gold >= amount) {
        gold -= amount;
        return true;
    }
    return false; // Za malo pieniedzy!
}

void Player::takeDamage(int amount) {
    health -= amount;
    if (health < 0) health = 0; // HP nie moze spasc ponizej zera
}

void Player::addGold(int amount) {
    gold += amount;
}

// Przeszukuje ekwipunek i zwraca obrazenia najlepszego miecza
int Player::getBestWeaponDamage() const {
    int maxDamage = 0; // Jeśli nie mamy broni, bijemy z piesci za 0 (plus rzut kostka)
    for (Item* item : inventory) {
        Weapon* weapon = dynamic_cast<Weapon*>(item);
        if (weapon != nullptr && weapon->getDamage() > maxDamage) {
            maxDamage = weapon->getDamage();
        }
    }
    return maxDamage;
}