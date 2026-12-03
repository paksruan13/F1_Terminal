#include "Leaderboard.h"
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;
using json = nlohmann::json;

static string readString(const json& e, const string& key) {
    if(e.contains(key) && e[key].is_string()) {
        return e[key].get<string>();
    }
    return "";
}

static double readNumber(const json& e, const string& key) {
    if(e.contains(key) && e[key].is_number()) {
        return e[key].get<double>();
    }
    return 0;  
}

static bool readBool(const json& e, const string& key) {
    return e.contains(key) && e[key].is_boolean() && e[key].get<bool>();
}

static int rankOf(int position) {
    return position == 0 ? 9999 : position;
}

int findLatestRaceKey(ApiClient& api) {
    time_t now = time(nullptr);
    tm* utc = gmtime(&now);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", utc);
    string nowText = buf;
    string year = to_string(utc -> tm_year + 1900);

    //refresh
    json races = api.get("sessions", "year=" + year + "&session_name=Race", true);

    int latestKey = -1;
    string latestEnd = "";
    for(const auto& r : races) {
        string end = readString(r, "date_end").substr(0, 19);
        if(!end.empty() && end < nowText && end > latestEnd) {
            latestEnd = end;
            latestKey = static_cast<int>(readNumber(r, "session_key"));
        }
    }
    return latestKey;
}

void Leaderboard::load(ApiClient& api, int sessionKey) {
    drivers_.clear();
    teams_.clear();
    string query = "session_key=" + to_string(sessionKey);

    json driverList = api.get("drivers", query);
    for(const auto& d : driverList) {
        int number = static_cast<int>(readNumber(d, "driver_number"));
        drivers_.emplace(number, Driver(number,
                        readString(d, "full_name"),
                        readString(d, "name_acronym"),
                        readString(d, "team_name")));
    }

    json driverStandings = api.get("championship_drivers", query);
    for(const auto& s : driverStandings) {
        auto it = drivers_.find(static_cast<int>(readNumber(s, "driver_number")));
        if(it != drivers_.end()) {
            it -> second.setStanding(static_cast<int>(readNumber(s, "position_current")), readNumber(s, "points_current"));
        }
    }

    json teamStandings = api.get("championship_teams", query);
    for (const auto& t : teamStandings) {
        Team team(readString(t, "team_name"));
        team.setStanding(static_cast<int>(readNumber(t, "position_current")),
                        readNumber(t, "points_current"));
        for(auto it = drivers_.begin(); it != drivers_.end(); ++it) {
            if(it -> second.getTeamName() == team.getName()) {
                team.addDriver(&it -> second);
            }
        }
        teams_.push_back(team);
    }
    sort(teams_.begin(), teams_.end(), [](const Team& a, const Team& b) {
        return rankOf(a.getPosition()) < rankOf(b.getPosition());
    });
}

void Leaderboard::displayDrivers() const {
    vector<const Driver*> sorted;
    for(auto it = drivers_.begin(); it != drivers_.end(); ++it) {
        sorted.push_back(&it -> second);
    }
    sort(sorted.begin(), sorted.end(), [](const Driver* a, const Driver* b) {
        return rankOf(a -> getPosition()) < rankOf(b -> getPosition());
    });

    cout << "Driver Standings\n";
    for(size_t i = 0; i < sorted.size(); i++){
        const Driver* d = sorted[i];
        cout << right << setw(3) << d->getPosition() << " "
             << left << setw(22) << d->getFullName()
             << setw(22) << d->getTeamName()
             << right << setw(6) << d->getPoints() << " pts\n";
    }
}

void Leaderboard::displayTeams() const {
    cout << "Constructor Standings\n";
    for(size_t i = 0; i < teams_.size(); i++) {
        teams_[i].displayTeam();
    }
}

const map<int, Driver>& Leaderboard::getDrivers() const {
    return drivers_;
}

void loadResults(ApiClient& api, Session* session) {
    json rows = api.get("session_result", "session_key=" + to_string(session->getKey()));
    for(const auto& row : rows) {
        double duration = 0;
        vector<double> qualiTimes;
        if(row.contains("duration")) {
            const json& d = row["duration"];
            if(d.is_number()) {
                duration = d.get<double>();
            } else if(d.is_array()) {
                for(const auto& x : d) {
                    qualiTimes.push_back(x.is_number() ? x.get<double>() : 0);
                }
            }
        }

        string gap = "";
        if (row.contains("gap_to_leader")) {
            const json& g = row["gap_to_leader"];
            if(g.is_number() && g.get<double>() > 0) {
                ostringstream out;
                out << "+" << fixed << setprecision(3) << g.get<double>();
                gap = out.str();
            } else if (g.is_string()) {
                gap = g.get<string>();
            }
        }

        session -> addResult(Result(static_cast<int>(readNumber(row, "driver_number")),
                                    static_cast<int>(readNumber(row, "position")),
                                    duration, qualiTimes, gap,
                                    readBool(row, "dnf"), readBool(row, "dns"), readBool(row, "dsq")));
    }
}