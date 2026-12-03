#include "Driver.h"
#include <iostream>

Driver::Driver(int number, const std::string& fullName, const std::string& acronym, const std::string& teamName) :
                number_(number),
                fullName_(fullName),
                acronym_(acronym),
                teamName_(teamName),
                points_(0),
                position_(0) {}

int Driver::getNumber() const {
    return number_;
}

const std::string& Driver::getFullName() const {
    return fullName_;
}

const std::string& Driver::getAcronym() const {
    return acronym_;
}

const std::string& Driver::getTeamName() const {
    return teamName_;
}

double Driver::getPoints() const {
    return points_;
}

int Driver::getPosition() const {
    return position_;
}

void Driver::setStanding(int position, double points) {
    position_ = position;
    points_ = points;
}

void Driver::displayProfile() const {
    std::cout << fullName_ << " (#" << number_ << ", " << acronym_ << ")\n"
              << " Team: " << teamName_ << "\n";
    if(position_ == 0) {
        std::cout << " Standing: N/A\n";
    } else {
        std::cout << " Standing: P" << position_ << ", " << points_ << " pts\n";
    }
}

