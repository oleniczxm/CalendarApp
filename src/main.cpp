#include <iostream>
#include "CalendarManager.hpp"
#include "ConsoleUI.hpp"

const std::string DB_FILENAME = "calendar_data.txt"; // Nazwa pliku bazy danych

int main() {
    std::cout << "Uruchamianie Systemu Kalendarza...\n";


    CalendarManager manager; // Inicjalizacja
    manager.loadFromFile(DB_FILENAME); // Wczytanie danych


    ConsoleUI ui(manager); // Inicjalizacja interfejsu
    ui.run(); // Uruchomienie petli glownej


    manager.saveToFile(DB_FILENAME); // Zamykanie i zapis

    std::cout << "Do widzenia!\n";
    return 0;
}