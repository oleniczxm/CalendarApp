#ifndef CALENDARMANAGER_HPP
#define CALENDARMANAGER_HPP

#include <vector>
#include <memory>
#include <string>
#include <algorithm>
#include "Event.hpp"
#include "Date.hpp"

class CalendarManager {
private:
    std::vector<std::shared_ptr<Event>> events;

public:
    CalendarManager() = default;

    void addEvent(std::shared_ptr<Event> event);
    std::vector<std::shared_ptr<Event>> getEventsForDate(const Date& date) const;
    void deleteEventsForDate(const Date& date);
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif