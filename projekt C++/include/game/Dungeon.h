#pragma once
#include "../characters/Player.h"

class Dungeon {
public:
    // Metoda przyjmuje wskaźnik na gracza, aby móc na nim operować (zadawać obrażenia, dawać złoto)
    void explore(Player* player);
};


