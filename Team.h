#ifndef TEAM_H
#define TEAM_H

#include <string>
#include <vector>
#include "Driver.h"

class Team {
    public:
        explicit Team(const std::string& name);
        const std::string& getName() const;
        double getPoints() const;
        int getPosition() const;
        void addDriver(const Driver* d);
        void setStanding(int position, double points);
        double getDriverPointsSum() const;
        void displayTeam() const;

    private:
        std::string name_;
        double points_;
        int position_;
        std::vector<const Driver*> drivers_;
};

#endif