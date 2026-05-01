#ifndef DATE_HPP
#define DATE_HPP

#include <string>
#include <iostream>

class Date {
private:
    int day;
    int month;
    int year;

public:
    Date();
    Date(int d, int m, int y);

    bool isValid() const;
    static bool isLeapYear(int y);
    static int daysInMonth(int m, int y);
    int getDayOfWeek() const;
    std::string toString() const;

    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }

    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;
};

#endif