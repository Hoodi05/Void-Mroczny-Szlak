#include "../../include/game/Game.h"
#include "../../include/game/Debug.h"
#include "../../include/items/Potion.h"

#include <iostream>
#include <limits>
#include <cstdlib>
#include <thread>
#include <chrono>

// Konstruktor - na starcie gra dziala (isRunning = true)
Game::Game() : isRunning(true), player(nullptr) {}

Game::~Game() {
    delete player; // Zwolnienie pamieci zajmowanej przez gracza
}

void Game::waitForReturn() {
    std::string input;
    std::cout << "\n  [0] Wroc do menu\n\n  Wybierz: ";
    
    // Zapętlamy się, dopóki gracz nie wpisze 0
    while (true) {
        std::cin >> input;
        if (input == "0") {
            break; // Wyjście z pętli i powrót do menu
        }
    }
}

void Game::run() {
    while (isRunning) {
        // Czyscimy ekran TYLKO gdy wracamy do glownego menu
        ui.clearScreen();
        ui.displayLogo();
        
        if (player == nullptr) {
            ui.displayStartMenu();
        } else {
            ui.displayGameMenu();
        }
        
        try {
            handleInput();
        } 
        catch (const InvalidInputException& e) {
            ui.clearScreen(); // W razie bledu czyscimy
            std::cout << e.what();
            waitForReturn();
        }
    }
}

void Game::handleInput() {
    int choice;

    if (!(std::cin >> choice)) {
        std::cin.clear(); 
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw InvalidInputException(); 
    }

    if (player == nullptr) {
        switch (choice) {
            case 1: {
                std::string playerName;
                std::cout << "\n  Podaj imie swojego nowo narodzonego bohatera: ";
                std::cin >> std::ws; 
                std::getline(std::cin, playerName);

                player = new Player(playerName);
                player->addItem(new Weapon("Zardzewialy Miecz", "Stare, zardzewiale ostrze.", Rarity::Common, 15, 5));

                std::cout << "\n  [SUKCES] Bohater " << player->getName() << " wkracza na Mroczny Szlak!\n";
                waitForReturn();
                break;
            }
            case 2:
                ui.displayTutorial();
                waitForReturn();
                break;
            case 0:
                std::cout << "\n  Opuszczasz Mroczny Szlak. Do zobaczenia...\n";
                isRunning = false;
                break;
            default:
                std::cout << "\n  Nieznana komenda! Wpisz poprawna liczbe (0-2).\n";
                waitForReturn();
                break;
        }
    } 
    // --- LOGIKA DLA GLOWNEGO EKRANU GRY (Gracz istnieje) ---
    else {
        switch (choice) {
            case 1:
                ui.clearScreen(); 
                player->showInventory();
                waitForReturn();
                break;

            case 2: // WARSZTAT
                ui.animateTransition();
                std::cout << "\n  [WARSZTAT ALCHEMICZNY]\n";
                std::cout << "  W powietrzu unosi sie zapach ziol i siarki.\n";
                std::cout << "  Czy chcesz sprobowac zwarzyc Miksture Zycia? (t/n): ";
                
                {
                    std::string dec;
                    std::cin >> dec;
                    if (dec == "t" || dec == "T") {
                        std::cout << "\n  [PROCES] Rozpalasz ogien pod kociolkiem...\n";
                        std::this_thread::sleep_for(std::chrono::milliseconds(1500)); 
                        player->addItem(new Potion("Maly Eliksir Zycia", "Bulgoczacy, czerwony plyn.", Rarity::Common, 10, 25));
                        std::cout << "  [SUKCES] Eliksir zostal dodany do ekwipunku!\n";
                    } else {
                        std::cout << "  [INFO] Decydujesz sie nic nie warzyc tym razem.\n";
                    }
                }
                waitForReturn();
                break;

            case 3: // KUZNIA
                ui.animateTransition();
                std::cout << "\n  [KUZNIA MROZNEGO MLOTA]\n";
                std::cout << "  Kowal zerka na Ciebie zza kowadla: 'Moge ulepszyc Twoj orez... za odpowiednia cene.'\n";
                std::cout << "  Ulepszyc aktualnie posiadana bron o +5 obrazen? (t/n): ";
                
                {
                    std::string dec;
                    std::cin >> dec;
                    if (dec == "t" || dec == "T") {
                        std::cout << "\n  [PROCES] Kowal bierze sie do roboty...\n";
                        std::this_thread::sleep_for(std::chrono::milliseconds(1500));
                        if (!player->upgradeWeaponInInventory()) {
                            std::cout << "  [INFO] Kowal mruczy: 'Nie masz broni, ktorej moglbym pomoc.'\n";
                        }
                    } else {
                        std::cout << "  [INFO] Wychodzisz z kuzni bez ulepszen.\n";
                    }
                }
                waitForReturn();
                break;

            case 4: // KUPIEC
                ui.animateTransition();
                ui.displayMerchant(); // <--- O WIELE CZYSTSZY KOD!
                
                std::cout << "\n  [KUPIEC SILAS SAKIEWKA]\n";
                std::cout << "  'Witaj podrozniku! Mam dzis dla ciebie cos specjalnego.'\n";
                std::cout << "  Oferta: [Stalowy Miecz] (Rzadki) - Obrazenia: 15 | Cena: 50 zl\n";
                std::cout << "  Twoje zloto: " << player->getGold() << " zl\n";
                std::cout << "  Kupujesz? (t/n): ";
                
                {
                    std::string answer;
                    std::cin >> answer;
                    if (answer == "t" || answer == "T") {
                        if (player->spendGold(50)) {
                            player->addItem(new Weapon("Stalowy Miecz", "Porzadny miecz wykuty ze stali.", Rarity::Rare, 50, 15));
                            std::cout << "\n  [SUKCES] Silas zaciera rece. Zloto zmienilo wlasciciela!\n";
                        } else {
                            std::cout << "\n  [ODRZUCONO] Silas parska: 'Brakuje ci monet, biedaku!'\n";
                        }
                    } else {
                        std::cout << "\n  [INFO] Silas wzdycha: 'Szkoda, taki wspanialy orez...' \n";
                    }
                }
                waitForReturn();
                break;

            case 5: // LOCHY
                ui.animateTransition();
                ui.displayDungeonEntrance(); // <--- O WIELE CZYSTSZY KOD!
                
                std::cout << "\n  [WEJSCIE DO LOCHOW]\n";
                std::cout << "  Przed Toba rozposciera sie mrozna otchlan. Czujesz obecnosc nieumarlych.\n";
                std::cout << "  Czy chcesz wkroczyc w ciemnosc? (t/n): ";
                
                {
                    std::string dec;
                    std::cin >> dec;
                    ui.clearScreen(); 
                    if (dec == "t" || dec == "T") {
                        ui.displayDungeonEntrance();
                        dungeon.explore(player);
                    } else {
                        ui.displayDungeonEntrance();
                        std::cout << "\n  [INFO] Zawracasz spod bram lochow. Strach ma wielkie oczy.\n";
                    }
                }
                waitForReturn();
                break;

            case 0:
                std::cout << "\n  Opuszczasz Mroczny Szlak. Do zobaczenia...\n";
                isRunning = false;
                break;
                
            default:
                ui.clearScreen();
                std::cout << "\n  Nieznana komenda! Wpisz poprawna liczbe (0-5).\n";
                waitForReturn();
                break;
        }
    }
}

