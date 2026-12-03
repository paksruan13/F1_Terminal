#include "Team.h"
#include <iostream>
#include <string>

Team::Team(const std::string& name) :
    name_(name),
    points_(0),
    position_(0) {}

const std::string& Team::getName() const {
    return name_;
}

double Team::getPoints() const {
    return points_;
}

int Team::getPosition() const {
    return position_;
}

void Team::addDriver(const Driver* d) {
    if(d != nullptr) {
        drivers_.push_back(d);
    }
}

void Team::setStanding(int position, double points) {
    position_ = position;
    points_ = points;
}

double Team::getDriverPointsSum() const {
    double sum = 0;
    for(size_t i = 0; i < drivers_.size(); i++){
        sum += drivers_[i] -> getPoints();
    }
    return sum;
}

void Team::displayTeam() const {
    if(position_ == 0){
        std::cout << "P0" << " " << name_ << " - " << points_ << " pts\n";
    } else {
        std::cout << "P" << position_ << " " << name_ << " - " << points_ << " pts\n";
    }
    for(size_t i = 0; i < drivers_.size(); i++){
        std::cout << "  " << drivers_[i] -> getFullName()
                  << ": " << drivers_[i] -> getPoints() << " pts\n";
    }
}
