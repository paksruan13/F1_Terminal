#ifndef PRACTICE_H
#define PRACTICE_H

#include "Session.h"

class Practice : public Session {
    public: 
        Practice(int key, const std::string& name, const std::string& dateStart);
        std::string typeName() const override;
        void displayResults(const std::map<int, Driver>& drivers) const override;
};

#endif