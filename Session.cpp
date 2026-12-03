#include "Session.h"
#include <string>
#include <map>
#include "Race.h"
#include "Qualifying.h"
#include "Practice.h"

using namespace std;

Session::Session(int key, const string& name, const string& dateStart) :
        key_(key),
        name_(name),
        dateStart_(dateStart) {}

int Session::getKey() const {
    return key_;
}

const string& Session::getName() const {
    return name_;
}

const string& Session::getDateStart() const {
    return dateStart_;
}

void Session::addResult(const Result& r) {
    results_.push_back(r);
}

int Session::pointsFor(int position) const {
    return 0;
}

Session* createSession(const string& type, int key, const string& name, const string& dateStart) {
    if(type == "Race") {
        return new Race(key, name, dateStart);
    }
    if(type.find("Qualifying") != string::npos) {
        return new Qualifying(key, name, dateStart);
    }
    return new Practice(key, name, dateStart);
}

