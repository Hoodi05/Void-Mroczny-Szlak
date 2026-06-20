#include "../../include/game/Dungeon.h"
#include <iostream>
#include <cstdlib>
#include <string>
#include <thread> 
#include <chrono> 

void Dungeon::explore(Player* player) {
    if (player == nullptr) {
        std::cout << "\n  [INFO] Tylko istniejacy bohater moze wejsc do lochow. Stworz postac!\n";
        return;
    }
    if (player->getHealth() <= 0) {
        std::cout << "\n  [INFO] Jestes ranny i zbyt slaby na walke. Uzyj mikstury!\n";
        return;
    }

    int enemyHP = 40; // Zdrowie szkieletu
    std::cout << "\n================================================================================\n";
    std::cout << "  [LOCHY] Wkraczasz w mrok... Nagle z cienia wybiega SZKIELET (40 HP)!\n";
    std::cout << "================================================================================\n";

    // Pętla walki
    while (enemyHP > 0 && player->getHealth() > 0) {
        std::cout << "\n  --- NOWA TURA ---\n";
        std::cout << "  " << player->getName() << " HP: " << player->getHealth() << "  |  Szkielet HP: " << enemyHP << "\n";
        std::cout << "  Wpisz '1' i wcisnij ENTER, aby zaatakowac: ";
        
        std::string akcja;
        std::cin >> akcja;

        if (akcja == "1") {
            int diceRoll = (std::rand() % 6) + 1; 
            int playerDamage = player->getBestWeaponDamage() + diceRoll;
            
            std::cout << "\n  > Rzucasz kostka... ";
            // Zatrzymujemy gre na 800 milisekund (0.8 sekundy)
            std::this_thread::sleep_for(std::chrono::milliseconds(800)); 
            std::cout << "wyrzucasz [" << diceRoll << "]!\n";
            
            std::this_thread::sleep_for(std::chrono::milliseconds(600));
            std::cout << "  > Tniesz mieczem! Szkielet otrzymuje " << playerDamage << " obrazen!\n";
            enemyHP -= playerDamage;

            std::this_thread::sleep_for(std::chrono::milliseconds(800));

            if (enemyHP <= 0) {
                std::cout << "\n  [ZWYCIESTWO] Czaszka szkieletu toczy sie po ziemi.\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                std::cout << "  Znajdujesz przy nim 40 sztuk zlota!\n";
                player->addGold(40);
                break;
            }

            int enemyRoll = (std::rand() % 4) + 1;
            int enemyDamage = 2 + enemyRoll;
            
            std::cout << "  > Szkielet bierze zamach...\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            std::cout << "  > Kontratakuje! Otrzymujesz " << enemyDamage << " obrazen!\n";
            player->takeDamage(enemyDamage);

            std::this_thread::sleep_for(std::chrono::milliseconds(800));

            if (player->getHealth() <= 0) {
                std::cout << "\n  [PORAZKA] Upadasz na zimna posadzke lochow...\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(1500));
                std::cout << "  GAME OVER.\n";
            }
        } else {
            std::cout << "  > Zawahales sie! Tracisz ture!\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(800));
        }
    }
}