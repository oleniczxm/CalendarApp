#include "Date.hpp"
#include <ctime>
#include <iomanip>
#include <sstream>

Date::Date() {
    std::time_t t = std::time(nullptr); // Pobiera czas systemowy
    std::tm* now = std::localtime(&t); // Konwertuje na strukture kalendarza

    day = now->tm_mday;
    month = now->tm_mon + 1;
    year = now->tm_year + 1900;
}

Date::Date(int d, int m, int y) : day(d), month(m), year(y) {}

// Sprawdza czy rok jest przestepny
bool Date::isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}
// Zwraca liczbe dni w podanym miesiacu
int Date::daysInMonth(int m, int y) {
    switch (m) {
    case 4: case 6: case 9: case 11: 
        return 30;
    case 2:
        return isLeapYear(y) ? 29 : 28;
    default:
        return 31;
    }
}

// Sprawdza czy przechowywana data jest poprawna
bool Date::isValid() const {
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > daysInMonth(month, year)) return false;
    return true;
}

// Oblicza dzien tygodnia dla danej daty (Algorytm Sakamoto)
int Date::getDayOfWeek() const {
    static int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    int y = year;
    if (month < 3) {
        y -= 1;
    }
    return (y + y / 4 - y / 100 + y / 400 + t[month - 1] + day) % 7;
}
// Konwersja daty na zapis
std::string Date::toString() const {
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << day << "."
        << std::setw(2) << month << "." << year;
    return ss.str();
}
// Sortowanie dat
bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

// Porównanie dat
bool Date::operator==(const Date& other) const {
    return day == other.day && month == other.month && year == other.year;
}