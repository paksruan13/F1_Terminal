#include "Qualifying.h"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

Qualifying::Qualifying(int key, const string& name, const string& dateStart) :
    Session(key, name, dateStart) {}

string Qualifying::typeName() const {
    return "Qualifying";
}

void Qualifying::displayResults(const map<int, Driver>& drivers) const {
    cout << name_ << " (" << typeName() << ")\n";
    for(size_t i = 0; i < results_.size(); i++) {
        const Result& r = results_[i];

        auto it = drivers.find(r.getDriverNumber());
        string driverName = (it == drivers.end()) ? "#" + to_string(r.getDriverNumber()) : it -> second.getFullName();

        cout << right << setw(3) << r.getPosition() << " "
             << left << setw(22) << driverName;

        const vector<double>& times = r.getQualiTimes();
        for(size_t j = 0; j < times.size(); j++) {
            cout << "Q" << (j + 1) << " " << setw(10) << Result::formatTime(times[j]);
        }
        cout << "\n";
    }
}