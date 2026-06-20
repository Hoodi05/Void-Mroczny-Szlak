#include "../../include/game/UI.h"

#include <cstdlib> 
#include <iostream>
#include <thread>  
#include <chrono>  

void UI::clearScreen() const {
    // Prosty sposób na wyczyszczenie konsoli (dla Windowsa to "cls", dla Linuxa/Maca "clear")
    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif
}

void UI::displayLogo() const {
    std::cout << R"(
                         ██╗   ██╗ ██████╗ ██╗██████╗ 
                         ██║   ██║██╔═══██╗██║██╔══██╗
                         ██║   ██║██║   ██║██║██║  ██║
                         ╚██╗ ██╔╝██║   ██║██║██║  ██║
                          ╚████╔╝ ╚██████╔╝██║██████╔╝
                           ╚═══╝   ╚═════╝ ╚═╝╚═════╝ 
        ███╗   ███╗██████╗  ██████╗  ██████╗███████╗███╗   ██╗██╗   ██╗
        ████╗ ████║██╔══██╗██╔═══██╗██╔════╝╚══███╔╝████╗  ██║╚██╗ ██╔╝
        ██╔████╔██║██████╔╝██║   ██║██║       ███╔╝ ██╔██╗ ██║ ╚████╔╝ 
        ██║╚██╔╝██║██╔══██╗██║   ██║██║      ███╔╝  ██║╚██╗██║  ╚██╔╝  
        ██║ ╚═╝ ██║██║  ██║╚██████╔╝╚██████╗███████╗██║ ╚████║   ██║   
        ╚═╝     ╚═╝╚═╝  ╚═╝ ╚═════╝  ╚═════╝╚══════╝╚═╝  ╚═══╝   ╚═╝   
                    ███████╗███████╗██╗      █████╗ ██╗  ██╗
                    ██╔════╝╚══███╔╝██║     ██╔══██╗██║ ██╔╝
                    ███████╗  ███╔╝ ██║     ███████║█████╔╝ 
                    ╚════██║ ███╔╝  ██║     ██╔══██║██╔═██╗ 
                    ███████║███████╗███████╗██║  ██║██║  ██╗
                    ╚══════╝╚══════╝╚══════╝╚═╝  ╚═╝╚═╝  ╚═╝
    )" << "\n";
}

void UI::displayStartMenu() const {
    std::cout << "================================================================================\n";
    std::cout << "  [1] Wkrocz na Szlak (Stworz Bohatera)\n";
    std::cout << "  [2] Przewodnik Podroznika (Samouczek)\n";
    std::cout << "  [0] Wyjdz z gry\n";
    std::cout << "================================================================================\n";
    std::cout << "\n  Wybierz opcje: ";
}

void UI::displayGameMenu() const {
    std::cout << "================================================================================\n";
    std::cout << "  [1] Otworz Ekwipunek\n";
    std::cout << "  [2] Warsztat Alchemiczny\n";
    std::cout << "  [3] Kuznia (Ulepszanie broni)\n";
    std::cout << "  [4] Odwiedz Kupca (Silas Sakiewka)\n";
    std::cout << "  [5] Idz do Lochow (Walka ze Szkieletem!)\n";
    std::cout << "  [0] Zakoncz podroz (Wyjdz z gry)\n";
    std::cout << "================================================================================\n";
    std::cout << "\n  Wybierz opcje: ";
}

void UI::displayTutorial() const {
    std::cout << "\n================================================================================\n";
    std::cout << "  PRZEWODNIK PODROZNIKA (SAMOUCZEK)\n";
    std::cout << "================================================================================\n";
    std::cout << "  Witaj w grze Mroczny Szlak! Twoim celem jest przetrwanie i bogactwo.\n\n";
    std::cout << "  1. BOHATER: Zaczynasz od stworzenia postaci. Otrzymasz miecz i 150 zlota.\n";
    std::cout << "  2. EKWIPUNEK: Sprawdzisz tu swoje statystyki i posiadane przedmioty.\n";
    std::cout << "  3. WARSZTAT: Pozwala na warzenie mikstur leczniczych.\n";
    std::cout << "  4. KUZNIA: Kowal ulepszy twoja NAJLEPSZA bron. Przydaje sie przed walka!\n";
    std::cout << "  5. KUPIEC: Wydaj zarobione zloto u Silasa, by kupic orez rzadszej klasy.\n";
    std::cout << "  6. LOCHY: Zmierz sie ze szkieletami! Walka opiera sie na rzucie kostka\n";
    std::cout << "     (1-6) dodanym do sily twojej broni. Zwyciestwo to zloto, porazka to smierc.\n";
    std::cout << "================================================================================\n";
}

void UI::animateTransition() const {
    std::string spaces = ""; // Zmienna, ktora bedzie przesuwac rycerza w prawo
    
    // Liczba klatek animacji (im wiecej, tym dluzsza podroz rycerza)
    for (int i = 0; i < 12; ++i) {
        clearScreen();
        std::cout << "\n\n\n";
        std::cout << "  ======================================================================\n";
        std::cout << "                             W DRODZE...\n";
        std::cout << "  ======================================================================\n\n";
        
        // Magia: Używamy R"( ... )", żeby po prostu wkleić rycerza.
        // Przed kazda linijka dodajemy zmienna 'spaces', ktora pcha go w prawo.
        std::cout << spaces << R"(             ,;~;,)" << "\n";
        std::cout << spaces << R"(                /\_)" << "\n";
        std::cout << spaces << R"(               (  /)" << "\n";
        std::cout << spaces << R"(               (()      //))" << "\n";
        std::cout << spaces << R"(               | \\  ,,;;'\)" << "\n";
        std::cout << spaces << R"(           __ _(  )m=(((((((((((((================--------)" << "\n";
        std::cout << spaces << R"(         /'  ' '()/~' '.(, |)" << "\n";
        std::cout << spaces << R"(      ,;(      )||     |  ~)" << "\n";
        std::cout << spaces << R"(     ,;' \    /-(.;,   ))" << "\n";
        std::cout << spaces << R"(          ) /       ) /)" << "\n";
        std::cout << spaces << R"(         //  PjP    ||)" << "\n";
        std::cout << spaces << R"(        )_\         )_\)" << "\n";

        std::cout << "\n  ======================================================================\n";
        
        // Zwiekszamy liczbe spacji, zeby w kolejnej klatce rycerz byl dalej
        spaces += "    "; // Dodajemy po 4 spacje na klatke
        
        // Czekamy 180 milisekund na klatke, zeby mozna bylo podziwiac detale
        std::this_thread::sleep_for(std::chrono::milliseconds(180));
    }
    clearScreen(); 
}

void UI::displayMerchant() const {
    std::cout << R"(
                                     ,╖╖,╖╓
                                  ╓║▒▒▒▒▒▒▒▒▒░░,
                                ¿H▒▒▒▒▒▒▒▒▒▒▒▒▒░░░,
                               ╢▒▒▒m▒▒░▒░▒▒▒▒░ ▒▒░░░╓▒
                                ╙▒▄▒░▒▒▓▒░▒▒▒▒░ ░░░ ▒▒m,
                                ░░░▒▒▒░▐▓░▒░░▒░ ░ ▒▒▒▒▒▒▒
                                 ░░░░░░░░░░░░░░░ ░░▒░░░╜
                               ░░░░''╙╜░░░░░░▄█████▄▄''
                               ░░░,┌`   ░░▒░░░▀█▀░░░╙
                               ,' ░^   ]▒▓░╙▒▒██▒░╙▒░
                              ░░░░`   ,╫██▒▒████▒▒▄▒▒
                       ,,,   ░  ░ ░   á████████▌░▀█▌▒
                  ,▒▒▒▒▒▀░     ░¡░   ,▒██████Ñ░░░▒▒▒
                  ╫▓▒▒▒╜░░   ░░░    ╙ ╙▀█████▌╓▓▒"   ░
                 ▒▒W░▒░░░░    ' ░      ░ '╙╙╙╙┘,
                ¡░░╫╜  ░░  ,▒▒▒      ,░░╖     ,,      ,,
                ░'░▒░ ''  ,▒▒▒▒▒╖╖╖╥▒▒▒░▒▒▒▒▒▒▒▒░░░   ░▒▒.
               ░░    ░░  ╓▒░░▒▒g▓╙▒▓▒▒▒╜░░░░░░░░░░'  ┌▒▒▒▒
              ░░'  ░  ░  ░▒░g░▒▒▒░▒╨▒▒▒▒▒▒░░░░░░,    ▒▒▒▒░║
             ░░░   ░'    ▒g░░░░▒▒▒░░▒▒▒░▒▒▒▒▒▒░░'  ╓▒▒▒▒▒▒▒
            ░░'`  ░░░░  ░░▒▒▒░▒▒▒▒▒▒▒▒▒▒▒▒░░░░░░░ ╓▄▒▒▒░░"
  ▒╖       ░░░    ░¡░░  ▒░▒▒▒▒▒░▒▒▒▒▒▒░░░╓▒░░░░░"╨╨▒╜╙░ ¡
 ╙░▒─      ░░'     ░░░░ ]▒▒▒▒g▒▒░▒░░▒▒▒▒▒╜▒▒▒▒░░      ░░░░░░
   ╙      ;░      ,░░░' ]▒▒▒▒▒░▒░░▒▒░░▒Ñ▒▒▒░▒▒▒         '░░░
   ░░   ░'      ''░░ '▒▒▒▒░▒▒▒░▒░▒╨▒░░░" "`" `         ░░░`
    ░  '             ╙"╙╙╙▒╣██╣███▄▄▄▒▒░░░░░░░░░░░;¡░░░░░░░
▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒Ñ▀▓▓▒Ñ▀██████▌▒▒░░░░░░░░░░░░░░░'░'       ░░░▒▒▒▒▒╖
▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒░▒▒▒▒▓██████▀▀░▒╜                         ░░░▒▒▒▒▒▒,
▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒░░░░░░░╜╙░"▒╨╜                          ░░░░▒▒▒▒▒▒▒▒,
░░░░░░░░░░░░░░░░░░░░░░░░░░░░'░░'░' ░                                     ░░░░░'
    )" << "\n";
}

void UI::displayDungeonEntrance() const {
    std::cout << R"(
                                ▄█▒   ║        ╓ppp╥██   '╖
                               ███▒,p@╜▒,,           ╙╙      ,,
                              ,████▓░%░└`"``` ` `           ▀█
                              ███▀▀└`                       ╨
                              █▀
                              └░
                                ╟▄▄▄╖░▒@H╥╖╓p╖░   ┌
                                ██▓█▓▒█▓Ñ▒█▓▒█▓░╓¡ ╓╓
                               ╓████▒▒▓▀Ñ▒█▒▒█▒░▒░╓▒░, '
                               ██▓█▓▒█▓╜▒▓▒▒█▒▒▒░╖▒░╖░,╓,'
                               ██▓█▓▒█▓▒▓▓▄▒▓@▒░µ▒░µ▒░╓░.`
                              ▄████▀░▓▓▒░░▒@▒▓@H╫░░╫░░░░,«~
                              ██▓██▓▒▓▒░╜░▒░░▒░░░`,░ ,░  ░─
                              ██▓██▓▒█▓╨▒▓▓░▀▒░╙░░╙░░╙░░░░
    ,       ,                 ███▓█▓░▄▒░▄▄▒▒▒▒▓Ñ▒╜░░▒░░▒░░,.                 ,   ,╓▒▒
    ▒▒░╓╓╓╓▒▒╖╓               █████▓▒█▓φ▒▓▄█▀▀╜▓▓╜╜░░╜░'¡.░╓.                ░▒╖╓▒╖▒╖╓
    "░▒╖▒▒░░░░▒▒▒╖           ,██▓█▓▒░▒▒▒░▒▒░░,,░@@@@┐,, '          ╓╖╖╖ ╓≡╖╖,▒╖▒▒▒▒▒░'
    ░░░░░░░░░░░░░▒▒▒▒▒░╖╗╗∩██████╜▒▓▒░░▒▓▒▒██▀╜▒` ░░╙  └  `      ]▒╜▒▒▒╗▒░░▒░░▒░░░m░
    ▒░░░░░░░░░m░░░░░░ ▒▒╜` ███▓█▓▒▓▓▒▒░▄░▓▓▒`░░▒░▒,╨░   ░'      ╙░ ░░░░░░░░▒▒░░░░░
    '░╖╓░░░░░░░░░░,░░░░░  ,██▓█▓░▄▒░░░▒▒▓▓▒░,░░▒▒▒░░░, '░,.,.     ░░╙░░░▒ ░░░░░░░▒░%
    )" << "\n";
}