#pragma once
#include <iostream>

class UI {
public:
    void clearScreen() const;
    void displayLogo() const;
    
    // Zastępujemy stare menu trzema nowymi ekranami
    void displayStartMenu() const; 
    void displayGameMenu() const;  
    void displayTutorial() const;  

    void animateTransition() const;

    void displayMerchant() const;
    void displayDungeonEntrance() const;
};