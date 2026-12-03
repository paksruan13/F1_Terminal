#include "Practice.h"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

Practice::Practice(int key, const string& name, const string& dateStart) :
    Session(key, name, dateStart) {}

string Practice::typeName() const {
    return "Practice";
}

void Practice::displayResults(const map<int, Driver>& drivers) const {
    cout << name_ << " (" << typeName() << ")\n";
    for(size_t i = 0; i < results_.size(); i++){
        const Result& r = results_[i];

        auto it = drivers.find(r.getDriverNumber());
        string driverName = (it == drivers.end()) ? "#" + to_string(r.getDriverNumber()) : it -> second.getFullName();

        cout << right << setw(3) << r.getPosition() << " "
             << left << setw(22) << driverName
             << Result::formatTime(r.getDuration()) << "\n";
    }
}