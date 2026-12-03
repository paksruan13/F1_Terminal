#ifndef SESSION_H
#define SESSION_H

#include <string>
#include <map>
#include <vector>
#include "Driver.h"
#include "Result.h"

class Session {
    public:
        Session(int key, const std::string& name, const std::string& dateStart);
        virtual ~Session() {}
        int getKey() const;
        const std::string& getName() const;
        const std::string& getDateStart() const;
        void addResult(const Result& r);

        virtual std::string typeName() const = 0;
        virtual void displayResults(const std::map<int, Driver>& drivers) const = 0;
        virtual int pointsFor(int position) const;

    protected:
        int key_;
        std::string name_, dateStart_;
        std::vector<Result> results_;

};

Session* createSession(const std::string& type, int key, const std::string& name, const std::string& dateStart);

#endif