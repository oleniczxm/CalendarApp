#ifndef MEETING_HPP
#define MEETING_HPP

#include "Event.hpp"
#include <string>

class Meeting : public Event {
private:
    std::string description;
    std::string location;

public:
    Meeting(const std::string& title, const Date& date,
        const std::string& desc, const std::string& loc);

    void printDetails() const override;
    std::string serialize() const override;
};

#endif