#ifndef CONSOLEUI_HPP
#define CONSOLEUI_HPP

#include "CalendarManager.hpp"
#include <string>

class ConsoleUI {
private:
    CalendarManager& manager;
    int currentViewMonth;
    int currentViewYear;

public:
    ConsoleUI(CalendarManager& mgr);
    void run();

private:
    void printMenu();
    void drawCalendar(int month, int year);
    void showDayDetails();
    void handleAddEvent();

    void clearScreen();
    int getIntInput(const std::string& prompt, int min, int max);
    std::string getStringInput(const std::string& prompt);
    void changeMonth(int offset);
};

#endif