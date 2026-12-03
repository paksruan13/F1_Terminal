# F1_Terminal

A terminal based executable for browsing the current F1 Season, driver and constructor
standings, driver profiles, and results for every session of a race weekend.

*Data comes live from [OpenF1 API](https://openf1.org/)

## Features
- Driver and constructor championship standings (as of latest finished race)
- Driver profile lookup by acronym (e.g VER)
- Browse any race weekend: Practice, Qualifying, and Race results
- Responses are cached so repeat requests are fast and under API rate limit

## Requirements
- g++ with C++17 support
- `curl` available in command line
- Access to internet for first API request
- `json.hpp` ([nlohmann/json](https://github.com/nlohmann/json)) provided the project folder

## Build
 g++ -std=c++17 -Wall ApiClient.cpp Driver.cpp Team.cpp Result.cpp \
        Session.cpp Race.cpp Qualifying.cpp Practice.cpp Leaderboard.cpp \
        main.cpp -o F1_terminal

## Run
 ./F1_terminal

## Menu Options
1. Driver Standings
2. Constructor Standings
3. Driver Profile
4. Browse a race weekend
0. Quit

## OOP Architecture
`Session` (abstract) | Base type for any session, holds results
`Race`, `Qualifying`, `Practice` | Derived session types
`Result` | A Driver's result in a session
`Driver` | Driver profile and championship standing
`Team` | Constructor and its drivers
`ApiClient` | Fetches JSON thorugh `curl` and caches responses
`Leaderboard` | Loads and sorts standings

## Inheritance and polymorphism
- `Session` declares `displayResults()` and `typeName()` as pure virtual functions and     `pointsFor()` as a virtual function defaulted to 0
- `Race` prints times and gaps, and overrides `pointsFor()` with corresponding point distribution for session placement
- `Qualifying` prints Q1/Q2/Q3 times
- `Practice` prints best lap times

`createSession()` creates corresponding session type from API's session type
`main.cpp` calls `displayResults()` through `Session*` pointers for every session in a weekend
