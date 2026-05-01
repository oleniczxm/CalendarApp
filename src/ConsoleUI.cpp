#include "ConsoleUI.hpp"
#include "Meeting.hpp"
#include <iostream>
#include <iomanip>
#include <limits>

// Inicjalizacja interfejsu
ConsoleUI::ConsoleUI(CalendarManager& mgr) : manager(mgr) {
    Date now;
    currentViewMonth = now.getMonth();
    currentViewYear = now.getYear();
}

// Czyszczenie ekranu konsoli
void ConsoleUI::clearScreen() {
    std::cout << "\n\n\n\n\n\n\n\n\n\n";
}

// Walidacja wprowadzonych danych
int ConsoleUI::getIntInput(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (value >= min && value <= max) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Czyszczenie buforu wejscia
                return value;
            }
            else {
                std::cout << ">> BLAD: Liczba poza zakresem.\n";
            }
        }
        else {
            std::cout << ">> BLAD: To nie jest liczba!\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

// Wczytywanie linii tekstu
std::string ConsoleUI::getStringInput(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    return line;
}


void ConsoleUI::drawCalendar(int month, int year) {
    const std::string monthNames[] = {
        "", "Styczen", "Luty", "Marzec", "Kwiecien", "Maj", "Czerwiec",
        "Lipiec", "Sierpien", "Wrzesien", "Pazdziernik", "Listopad", "Grudzien"
    };

    std::cout << "\n========================================\n";
    std::cout << "   " << monthNames[month] << " " << year << "\n";
    std::cout << "========================================\n";
    std::cout << " Pn Wt Sr Cz Pt Sb Nd\n";

    // Obliczanie 1 dnia miesiaca
    Date firstDay(1, month, year);
    int startDay = firstDay.getDayOfWeek();
    int padding = (startDay == 0) ? 6 : startDay - 1;

    for (int i = 0; i < padding; ++i) std::cout << "   ";

    int daysInMonth = Date::daysInMonth(month, year);
    int currentWeekDay = padding;

    // Petla rysujaca kolejne dni miesiaca
    for (int day = 1; day <= daysInMonth; ++day) {
        Date currentDate(day, month, year);
        auto events = manager.getEventsForDate(currentDate);

        if (!events.empty()) {
            std::cout << std::setw(2) << day << "*"; // Jesli jest wydarzenie dodaje *
        }
        else {
            std::cout << std::setw(2) << day << " ";
        }

        // Nowa linia po kazdej niedzieli
        currentWeekDay++;
        if (currentWeekDay > 6) {
            std::cout << "\n";
            currentWeekDay = 0;
        }
    }
    std::cout << "\n\n[*] - oznacza dzien z wydarzeniami\n";
}

// Zmiana aktualnego miesiaca
void ConsoleUI::changeMonth(int offset) {
    currentViewMonth += offset;
    if (currentViewMonth > 12) {
        currentViewMonth = 1;
        currentViewYear++;
    }
    else if (currentViewMonth < 1) {
        currentViewMonth = 12;
        currentViewYear--;
    }
}

// Proces dodawania nowego wydarzenia
void ConsoleUI::handleAddEvent() {
    std::cout << "\n--- DODAWANIE NOWEGO SPOTKANIA ---\n";
    int d = getIntInput("Podaj dzien: ", 1, 31);
    std::string title = getStringInput("Podaj tytul: ");
    std::string desc = getStringInput("Podaj opis: ");
    std::string loc = getStringInput("Podaj lokalizacje: ");

    Date date(d, currentViewMonth, currentViewYear);
    if (!date.isValid()) {
        std::cout << ">> BLAD: Niepoprawna data!\n";
        return;
    }

    manager.addEvent(std::make_shared<Meeting>(title, date, desc, loc));
    std::cout << ">> Dodano wydarzenie!\n";
}

// Lista wydarzen dla konkretnego dnia
void ConsoleUI::showDayDetails() {
    int d = getIntInput("\nPodaj numer dnia (0 anuluje): ", 0, 31);
    if (d == 0) return;

    Date date(d, currentViewMonth, currentViewYear);
    auto events = manager.getEventsForDate(date);

    if (events.empty()) {
        std::cout << ">> Brak wydarzen w dniu " << date.toString() << ".\n";
    }
    else {
        std::cout << "\n=== WYDARZENIA Z DNIA " << date.toString() << " ===\n";
        for (const auto& e : events) {
            e->printDetails();
        }

        // Opcja usuniecia wydarzen
        std::cout << "\n1. Usun wszystkie wydarzenia z tego dnia\n2. Wroc\n";
        int choice = getIntInput("Wybor: ", 1, 2);
        if (choice == 1) {
            manager.deleteEventsForDate(date);
            std::cout << ">> Usunieto wydarzenia.\n";
        }
    }
    std::cout << "\nNacisnij ENTER aby kontynuowac...";
    std::cin.get();
}

// Glowna petla
void ConsoleUI::run() {
    bool running = true;
    while (running) {
        clearScreen();
        drawCalendar(currentViewMonth, currentViewYear);

        std::cout << "\n--- MENU GLOWNE ---\n";
        std::cout << "1. Nastepny miesiac (>>>)\n";
        std::cout << "2. Poprzedni miesiac (<<<)\n";
        std::cout << "3. Pokaz szczegoly dnia / Usun\n";
        std::cout << "4. Dodaj wydarzenie\n";
        std::cout << "0. Wyjscie\n";

        int choice = getIntInput("Twoj wybor: ", 0, 4);

        switch (choice) {
        case 1: changeMonth(1); break;
        case 2: changeMonth(-1); break;
        case 3: showDayDetails(); break;
        case 4: handleAddEvent(); break;
        case 0: running = false; break;
        }
    }
}