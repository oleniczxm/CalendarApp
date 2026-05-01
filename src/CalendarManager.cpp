#include "CalendarManager.hpp"
#include "Meeting.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

// Dodanie nowego wydarzenia do glownej listy
void CalendarManager::addEvent(std::shared_ptr<Event> event) {
    events.push_back(event);
}

// Przeszukuje baze wydarzen i zwrace te w podanym dniu
std::vector<std::shared_ptr<Event>> CalendarManager::getEventsForDate(const Date& date) const {
    std::vector<std::shared_ptr<Event>> result;
    for (const auto& event : events) {
        if (event->getDate() == date) {
            result.push_back(event);
        }
    }
    return result;
}

// Usuwa wszystkie wydarzenia z dnia
void CalendarManager::deleteEventsForDate(const Date& date) {
    auto newEnd = std::remove_if(events.begin(), events.end(),
        [&date](const std::shared_ptr<Event>& e) {
            return e->getDate() == date;
        });
    events.erase(newEnd, events.end());
}

// Otwiera plik i zapisuje wydarzenia
void CalendarManager::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Blad: Nie mozna otworzyc pliku do zapisu: " << filename << std::endl;
        return;
    }

    for (const auto& event : events) {
        file << event->serialize() << "\n";
    }
    file.close();
    std::cout << "Zapisano dane do pliku." << std::endl;
}

// Dzieli ciag znakow na kawalki
std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// Deserializacja
void CalendarManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    events.clear();
    std::string line;

    // Odczyt pliku
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        auto parts = split(line, '|');
        if (parts.empty()) continue;

        std::string type = parts[0];

        // Sprawdza typ i liczbe danych, konwersja danych
        if (type == "MEETING" && parts.size() >= 7) {
            std::string title = parts[1];
            int d = std::stoi(parts[2]);
            int m = std::stoi(parts[3]);
            int y = std::stoi(parts[4]);
            std::string desc = parts[5];
            std::string loc = parts[6];

            events.push_back(std::make_shared<Meeting>(title, Date(d, m, y), desc, loc));
        }
    }
    file.close();
    std::cout << "Wczytano " << events.size() << " wydarzen." << std::endl;
}