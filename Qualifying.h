#ifndef QUALIFYING_H
#define QUALIFYING_H

#include "Session.h"

class Qualifying : public Session {
    public: 
        Qualifying(int key, const std::string& name, const std::string& dateStart);
        std::string typeName() const override;
        void displayResults(const std::map<int, Driver>& drivers) const override;
};

#endif