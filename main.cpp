#include "ApiClient.h"
#include "Leaderboard.h"
#include <cctype>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

using namespace std;
using json = nlohmann::json;

static string readStr(const json& e, const string& key) {
    if(e.contains(key) && e[key].is_string()) {
        return e[key].get<string>();
    }
    return "";
}

static int readInt(const json& e, const string& key) {
    if(e.contains(key) && e[key].is_number()) {
        return e[key].get<int>();
    }
    return 0;
}

static string toUpper(string s) {
    for(size_t i = 0; i < s.size(); i++){
        s[i] = static_cast<char>(toupper(static_cast<unsigned char>(s[i])));
    }
    return s;
}

static string currentYear() {
    time_t now = time(nullptr);
    return to_string(gmtime(&now) -> tm_year + 1900);
}

static int readChoice() {
    int value;
    if(!(cin >> value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return -1;
    }
    cin.ignore(10000, '\n');
    return value;
}

static void showDriverProfile(const Leaderboard& lb) {
    cout << "Enter Driver acronym (e.g. NOR): ";
    string code;
    cin >> code;
    cin.ignore(10000, '\n');
    code = toUpper(code);

    const map<int, Driver>& drivers = lb.getDrivers();
    for(auto it = drivers.begin(); it != drivers.end(); ++it) {
        if(toUpper(it -> second.getAcronym()) == code) {
            it->second.displayProfile();
            return;
        }
    }
    cout << "Driver not found.\n";
}

static void browseWeekend(ApiClient& api, const Leaderboard& lb) {
    json races = api.get("sessions", "year=" + currentYear() + "&session_name=Race");
    if(races.empty()) {
        cout << "No races found.\n";
        return;
    }

    for(size_t i = 0; i < races.size(); i++){
        cout << (i + 1) << ". " << readStr(races[i], "country_name")
             << " (" << readStr(races[i], "date_start").substr(0, 10) << ")\n";
    }
    cout << "Pick a race weekend: ";
    int choice = readChoice();
    if(choice < 1 || choice > static_cast<int>(races.size())) {
        cout << "Invalid choice.\n";
        return;
    }

    int meetingKey = readInt(races[choice - 1], "meeting_key");
    json sessions = api.get("sessions", "meeting_key=" + to_string(meetingKey));

    vector<Session*> weekend;
    for(const auto& s : sessions) {
        Session* session = createSession(readStr(s, "session_type"),
                                         readInt(s, "session_key"),
                                         readStr(s, "session_name") + " - " + readStr(s, "country_name"),
                                         readStr(s, "date_start"));
        loadResults(api, session);
        weekend.push_back(session);
    }

    for(size_t i = 0; i < weekend.size(); i++){
        cout << "\n";
        weekend[i]->displayResults(lb.getDrivers());
    }

    for(size_t i = 0; i < weekend.size(); i++){
        delete weekend[i];
    }
}

int main() {
    ApiClient api;
    Leaderboard lb;

    int key = findLatestRaceKey(api);
    if(key == -1) {
        cout << "No completed race found this seasons.\n";
        return 0;
    }
    lb.load(api,key);

    int choice = -1;
    while(choice != 0){
        cout << "\n=== F1 Terminal ===\n"
             << "1. Driver Standings\n"
             << "2. Constructor standings\n"
             << "3. Driver Profile\n"
             << "4. Browse a race weekend\n"
             << "0. Quit\n"
             << "Choice: ";
        choice = readChoice();

        cout << "\n";
        if(choice == 1) {
            lb.displayDrivers();
        } else if(choice == 2){
            lb.displayTeams();
        } else if(choice == 3){
            showDriverProfile(lb);
        } else if(choice == 4){
            browseWeekend(api, lb);
        } else if(choice != 0) {
            cout << "Invalid Choice.\n";
        }
    }
    return 0;
}