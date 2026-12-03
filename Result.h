#ifndef RESULT_H
#define RESULT_H

#include <string>
#include <vector>

class Result {
    public:
        Result(int driverNumber, int position, double duration, 
            const std::vector<double>& qualiTimes, const std::string& gap, bool dnf, bool dns, bool dsq);
        
        int getDriverNumber() const;
        int getPosition() const;
        double getDuration() const;
        const std::vector<double>& getQualiTimes() const;
        const std::string& getGap() const;

        std::string getStatusText() const;
        static std::string formatTime(double secs);

    private:
        int driverNumber_;
        int position_;
        double duration_;
        std::vector<double> qualiTimes_;
        std::string gap_;
        bool dnf_, dns_, dsq_;
};


#endif