#pragma once
#include <string>

// One booking = one patient
class Appointment {
private:
    int id;
    std::string patientId, doctor, date, time;
public:
    Appointment();
    Appointment(int i, std::string p, std::string d, std::string dt, std::string t);

    int getId() const;
    std::string getPatientId() const;
    std::string getDoctor() const;
    std::string getDate() const;
    std::string getTime() const;

    void setSchedule(std::string d, std::string dt, std::string t);

    static void printHeader();
    void display() const;
};