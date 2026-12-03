#include "Race.h"
#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

Race::Race(int key, const string& name, const string& dateStart) :
    Session(key, name, dateStart) {}

string Race::typeName() const {
    return "Race";
}

int Race::pointsFor(int position) const {
    static const int table[10] = {25, 18, 15, 12, 10, 8, 6, 4, 2, 1};
    if(position < 1 || position > 10) {
        return 0;
    }
    return table[position - 1];
}

void Race::displayResults(const map<int, Driver>& drivers) const {
    cout << name_ << " (" << typeName() << ")\n";
    for(size_t i = 0; i < results_.size(); i++) {
        const Result& r = results_[i];
        auto it = drivers.find(r.getDriverNumber());
        string driverName = (it == drivers.end()) ? "#" + to_string(r.getDriverNumber()) : it -> second.getFullName();

        string timeText;
        if(r.getStatusText() != "Finished") {
            timeText = r.getStatusText();
        } else if (r.getPosition() == 1) {
            timeText = Result::formatTime(r.getDuration());
        } else {
            timeText = r.getGap();
        }

        string posText = (r.getPosition() == 0) ? "-" : to_string(r.getPosition());

        cout << right << setw(3) << posText<< " "
             << left << setw(22) << driverName
             << setw(14) << timeText
             << right << setw(3) << pointsFor(r.getPosition()) << " pts\n";
    }
}
