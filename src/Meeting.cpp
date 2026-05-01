#include "Meeting.hpp"
#include <iostream>
#include <sstream>

Meeting::Meeting(const std::string& title, const Date& date,
    const std::string& desc, const std::string& loc)
    : Event(title, date), description(desc), location(loc) {
}

// Wyswietlanie szczegolow spotkanie w konsoli
void Meeting::printDetails() const {
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "[SPOTKANIE] " << title << std::endl;
    std::cout << "Data:       " << date.toString() << std::endl;
    std::cout << "Opis:       " << description << std::endl;
    std::cout << "Lokalizacja: " << location << std::endl;
    std::cout << "----------------------------------------" << std::endl;
}

// Budowanie stringa
std::string Meeting::serialize() const {
    std::stringstream ss;
    ss << "MEETING|" << title << "|"
        << date.getDay() << "|" << date.getMonth() << "|" << date.getYear() << "|"
        << description << "|" << location;
    return ss.str();
}