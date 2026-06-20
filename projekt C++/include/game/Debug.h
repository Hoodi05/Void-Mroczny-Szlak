#pragma once
#include <exception>
#include <iostream>
#include <string>

// 1. Zostawiamy klasę wyjątku (Wymóg zaliczeniowy z użycia std::exception)
class InvalidInputException : public std::exception {
public:
    const char* what() const noexcept override {
        return "\n  [BLAD SYSTEMU] Nieprawidlowy wybor! Musisz wpisac liczbe.\n";
    }
};

// 2. Dodajemy nasz nowy system logowania dla programisty
class Debug {
public:
    // Metody statyczne (nie trzeba tworzyc obiektu klasy, wywolujemy np. Debug::LogInfo(...))
    static void LogError(const std::string& message) {
        std::cerr << "\n  [DEBUG ERROR] " << message << "\n";
    }

    static void LogInfo(const std::string& message) {
        std::cout << "\n  [DEBUG INFO] " << message << "\n";
    }
};