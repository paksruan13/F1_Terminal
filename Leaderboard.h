#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <map>
#include <vector>
#include "ApiClient.h"
#include "Driver.h"
#include "Team.h"
#include "Session.h"


class Leaderboard {
    public:
        void load(ApiClient& api, int sessionKey);
        void displayDrivers() const;
        void displayTeams() const;
        const std::map<int, Driver>& getDrivers() const;

    private:
        std::map<int, Driver> drivers_;
        std::vector<Team> teams_;
};

int findLatestRaceKey(ApiClient& api);
void loadResults(ApiClient& api, Session* session);

#endif