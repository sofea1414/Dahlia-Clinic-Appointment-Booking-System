#pragma once
#include <string>
#include "Utils.h"
#include "Patient.h"
#include "Appointment.h"
#include "Doctor.h"
#include "BlockTime.h"

class ClinicSystem {
private:
    // ----- Data (arrays) -----
    Patient patients[MAX_PATIENT];
    int patientCount;

    Appointment appts[MAX_APPT];
    int apptCount;
    int nextApptId;

    Doctor doctors[MAX_DOCTOR];
    int doctorCount;

    BlockTime blocked[MAX_BLOCK];
    int blockCount;

    // ----- File handling -----
    void saveData();
    void loadData();

    // ----- Slot checking -----
    bool isTaken(const std::string& doctor, const std::string& date, const std::string& time) const;
    bool isBlocked(const std::string& doctor, const std::string& date, const std::string& time) const;
    bool doctorIsFree(int doctorIndex, const std::string& date, const std::string& time) const;
    int countFreeDoctors(const std::string& date, const std::string& time) const;
    bool patientBusy(const std::string& pid, const std::string& date, const std::string& time) const;
    std::string findBookedInRange(const std::string& doctor, const std::string& date,
        int fromMin, int toMin) const;
    void removeAppt(int index);
    bool chooseSchedule(const std::string& pid, std::string& doctor,
        std::string& date, std::string& time);

    // ----- Patient -----
    void registerPatient();
    std::string loginPatient();
    void displayProfile(const std::string& pid);
    int countMine(const std::string& pid) const;
    void displayRecord(const std::string& pid);
    void bookAppointment(const std::string& pid);
    int findMyAppt(const std::string& pid);
    void rescheduleAppointment(const std::string& pid);
    void cancelAppointment(const std::string& pid);
    void patientMenu(const std::string& pid);

    // ----- Admin -----
    bool adminLogin();
    void adminRecord();
    void adminSelectDate();
    void adminDoctor();
    void adminBlockTime();
    void adminDelete();
    void adminMenu();

public:
    ClinicSystem();
    void run();
};