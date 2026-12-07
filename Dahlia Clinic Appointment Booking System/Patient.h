#pragma once
#include <string>

class Patient {
private:
    std::string id, name, phone, ic;
public:
    Patient();
    Patient(std::string i, std::string n, std::string p, std::string c);

    std::string getId() const;
    std::string getName() const;
    std::string getPhone() const;
    std::string getIc() const;

    void display() const;
};
