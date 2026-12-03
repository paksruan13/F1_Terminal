#include "Result.h"
#include <sstream>
#include <iomanip>
#include <cmath>

Result::Result(int driverNumber, int position, double duration,
                const std::vector<double>& qualiTimes, const std::string& gap,
                bool dnf, bool dns, bool dsq) :
                driverNumber_(driverNumber),
                position_(position),
                duration_(duration),
                qualiTimes_(qualiTimes),
                gap_(gap),
                dnf_(dnf),
                dns_(dns),
                dsq_(dsq) {}

int Result::getDriverNumber() const {
    return driverNumber_;
}

int Result::getPosition() const {
    return position_;
}

double Result::getDuration() const {
    return duration_;
}

const std::vector<double>& Result::getQualiTimes() const {
    return qualiTimes_;
}

const std::string& Result::getGap() const {
    return gap_;
}

std::string Result::getStatusText() const {
    if(dsq_) return "DSQ";
    if(dns_) return "DNS";
    if(dnf_) return "DNF";
    return "Finished";
}

std::string Result::formatTime(double secs) {
    if(secs <= 0) return "--";
    long totalMs = std::lround(secs * 1000);
    long minutes = totalMs / 60000;
    long seconds = (totalMs % 60000) / 1000;
    long millis = totalMs % 1000;

    std::ostringstream out;
    out << minutes << ':'
        << std::setfill('0') << std::setw(2) << seconds << '.'
        << std::setw(3) << millis;

    return out.str();
}