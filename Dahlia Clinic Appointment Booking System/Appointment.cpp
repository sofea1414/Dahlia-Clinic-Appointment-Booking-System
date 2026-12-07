#include "Appointment.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
using namespace std;

Appointment::Appointment() {
    id = 0;
}

Appointment::Appointment(int i, string p, string d, string dt, string t) {
    id = i;
    patientId = p;
    doctor = d;
    date = dt;
    time = t;
}

int Appointment::getId() const { return id; }
string Appointment::getPatientId() const { return patientId; }
string Appointment::getDoctor() const { return doctor; }
string Appointment::getDate() const { return date; }
string Appointment::getTime() const { return time; }

// Change doctor, date and time (used when rescheduling)
void Appointment::setSchedule(string d, string dt, string t) {
    doctor = d;
    date = dt;
    time = t;
}

void Appointment::printHeader() {
    cout << left << setw(5) << "ID" << setw(9) << "Patient" << setw(14) << "Doctor"
        << setw(13) << "Date" << "Time" << endl;
}

void Appointment::display() const {
    cout << left << setw(5) << id << setw(9) << patientId << setw(14) << doctor
        << setw(13) << date << timeRange(time) << endl;
}