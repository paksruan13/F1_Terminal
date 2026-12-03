#ifndef DRIVER_H
#define DRIVER_H
#include <string>

class Driver {
    public:
        Driver(int number, const std::string& fullName, const std::string& acronym, const std::string& teamName);
        int getNumber() const;
        const std::string& getFullName() const;
        const std::string& getAcronym() const;
        const std::string& getTeamName() const;
        double getPoints() const;
        int getPosition() const;
        void setStanding(int position, double points);
        void displayProfile() const;

    private:
        int number_;
        std::string fullName_, acronym_, teamName_;
        double points_;
        int position_;
};

#endif