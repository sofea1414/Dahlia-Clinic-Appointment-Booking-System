#pragma once
#include <string>

class Doctor {
private:
    std::string name;
    bool available;
public:
    Doctor();
    Doctor(std::string n, bool a);

    std::string getName() const;
    bool isAvailable() const;
    void toggle();
};
