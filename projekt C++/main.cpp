#include "include/game/Game.h"

#ifdef _WIN32
#include <windows.h>
#include <cstdlib>
#endif

#include <ctime>

int main() {

    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    Game game;
    game.run();
    return 0;
}