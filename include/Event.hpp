#ifndef EVENT_HPP
#define EVENT_HPP

#include <string>
#include <iostream>
#include "Date.hpp"

class Event {
protected:
    std::string title;
    Date date;

public:
    Event(const std::string& title, const Date& date)
        : title(title), date(date) {
    }

    virtual ~Event() = default;

    virtual void printDetails() const = 0;
    virtual std::string serialize() const = 0;

    virtual bool isRecurring() const {
        return false;
    }

    Date getDate() const { return date; }
    std::string getTitle() const { return title; }
};

#endif