#pragma once
#include "UI.h"
#include "Dungeon.h"
#include "../characters/Player.h"
#include "../items/Weapon.h"
// Tutaj w przyszlosci zaincludujemy: Player.h, Merchant.h, Exceptions.h itd.

class Game {
private:
    bool isRunning;
    UI ui; // Nasz interfejs
    Player* player; 
    Dungeon dungeon;

    void handleInput(); // Metoda przetwarzajaca to, co wpisze uzytkownik
    void waitForReturn();
    void exploreDungeon();

public:
    Game();
    ~Game(); 
    void run(); // Glowna petla
};