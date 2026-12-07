#pragma once
#include <string>

// A period (from - to) when one doctor cannot take appointments
class BlockTime {
private:
    std::string doctor, date, fromTime, toTime;
public:
    BlockTime();
    BlockTime(std::string doc, std::string d, std::string from, std::string to);

    std::string getDoctor() const;
    std::string getDate() const;
    std::string getFrom() const;
    std::string getTo() const;
};
