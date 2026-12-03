#ifndef RACE_H
#define RACE_H

#include "Session.h"

class Race : public Session {
    public: 
        Race(int key, const std::string& name, const std::string& dateStart);
        std::string typeName() const override;
        void displayResults(const std::map<int, Driver>& drivers) const override;
        int pointsFor(int position) const override;
};

#endif