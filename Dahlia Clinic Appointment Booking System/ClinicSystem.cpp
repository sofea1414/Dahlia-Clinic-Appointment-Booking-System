#include "ClinicSystem.h"
#include <iostream>
#include <fstream>
using namespace std;

// ============ Constructor ============
ClinicSystem::ClinicSystem() {
    patientCount = 0;
    apptCount = 0;
    nextApptId = 1;
    doctorCount = 0;
    blockCount = 0;
    loadData();
}

// ============ Save & load data ============
void ClinicSystem::saveData() {
    ofstream f1("patients.txt");
    for (int i = 0; i < patientCount; i++)
        f1 << patients[i].getId() << "|" << patients[i].getName() << "|"
        << patients[i].getPhone() << "|" << patients[i].getIc() << "\n";

    ofstream f2("appointments.txt");
    for (int i = 0; i < apptCount; i++)
        f2 << appts[i].getId() << "|" << appts[i].getPatientId() << "|"
        << appts[i].getDoctor() << "|" << appts[i].getDate() << "|"
        << appts[i].getTime() << "\n";

    ofstream f3("doctors.txt");
    for (int i = 0; i < doctorCount; i++)
        f3 << doctors[i].getName() << "|" << (doctors[i].isAvailable() ? 1 : 0) << "\n";

    ofstream f4("blocked.txt");
    for (int i = 0; i < blockCount; i++)
        f4 << blocked[i].getDoctor() << "|" << blocked[i].getDate() << "|"
        << blocked[i].getFrom() << "|" << blocked[i].getTo() << "\n";
}

void ClinicSystem::loadData() {
    string ln;
    string p[5];

    ifstream f1("patients.txt");
    while (getline(f1, ln) && patientCount < MAX_PATIENT) {
        if (splitLine(ln, p, 5) == 4)
            patients[patientCount++] = Patient(p[0], p[1], p[2], p[3]);
    }

    ifstream f2("appointments.txt");
    while (getline(f2, ln) && apptCount < MAX_APPT) {
        if (splitLine(ln, p, 5) == 5) {
            int id = stoi(p[0]);
            appts[apptCount++] = Appointment(id, p[1], p[2], p[3], p[4]);
            if (id >= nextApptId) nextApptId = id + 1;
        }
    }

    ifstream f3("doctors.txt");
    while (getline(f3, ln) && doctorCount < MAX_DOCTOR) {
        if (splitLine(ln, p, 5) == 2)
            doctors[doctorCount++] = Doctor(p[0], p[1] == "1");
    }
    if (doctorCount == 0) {   // default doctors on first run
        doctors[0] = Doctor("Dr. Aisyah", true);
        doctors[1] = Doctor("Dr. Hafiz", true);
        doctors[2] = Doctor("Dr. Lim", true);
        doctorCount = 3;
    }

    ifstream f4("blocked.txt");
    while (getline(f4, ln) && blockCount < MAX_BLOCK) {
        if (splitLine(ln, p, 5) == 4)
            blocked[blockCount++] = BlockTime(p[0], p[1], p[2], p[3]);
    }
}

// ============ Slot checking ============
// Does this doctor already have an appointment at this date and time?
bool ClinicSystem::isTaken(const string& doctor, const string& date, const string& time) const {
    for (int i = 0; i < apptCount; i++)
        if (appts[i].getDoctor() == doctor && appts[i].getDate() == date
            && appts[i].getTime() == time) return true;
    return false;
}

// A 1-hour slot is blocked if ANY part of it overlaps a block period of that doctor
bool ClinicSystem::isBlocked(const string& doctor, const string& date, const string& time) const {
    int slotStart = timeToMinutes(time);
    int slotEnd = slotStart + SLOT_MINUTES;
    for (int i = 0; i < blockCount; i++) {
        if (blocked[i].getDoctor() == doctor && blocked[i].getDate() == date) {
            int bFrom = timeToMinutes(blocked[i].getFrom());
            int bTo = timeToMinutes(blocked[i].getTo());
            if (slotStart < bTo && bFrom < slotEnd) return true;
        }
    }
    return false;
}

// A doctor is free if marked available, not booked and not blocked
bool ClinicSystem::doctorIsFree(int doctorIndex, const string& date, const string& time) const {
    const string name = doctors[doctorIndex].getName();
    return doctors[doctorIndex].isAvailable()
        && !isTaken(name, date, time)
        && !isBlocked(name, date, time);
}

int ClinicSystem::countFreeDoctors(const string& date, const string& time) const {
    int n = 0;
    for (int i = 0; i < doctorCount; i++)
        if (doctorIsFree(i, date, time)) n++;
    return n;
}

// A patient cannot have two appointments at the same date and time
bool ClinicSystem::patientBusy(const string& pid, const string& date, const string& time) const {
    for (int i = 0; i < apptCount; i++)
        if (appts[i].getPatientId() == pid && appts[i].getDate() == date
            && appts[i].getTime() == time) return true;
    return false;
}

// Returns the start time of a booked appointment of this doctor that overlaps
// the period fromMin-toMin (in minutes), or "" if there is none
string ClinicSystem::findBookedInRange(const string& doctor, const string& date,
    int fromMin, int toMin) const {
    for (int i = 0; i < apptCount; i++) {
        if (appts[i].getDoctor() == doctor && appts[i].getDate() == date) {
            int s = timeToMinutes(appts[i].getTime());
            if (s < toMin && fromMin < s + SLOT_MINUTES) return appts[i].getTime();
        }
    }
    return "";
}

void ClinicSystem::removeAppt(int index) {
    for (int i = index; i < apptCount - 1; i++)
        appts[i] = appts[i + 1];
    apptCount--;
}

// Booking flow: date -> time (with number of free doctors) -> doctor
// Returns false if the patient cancels or makes an invalid choice
bool ClinicSystem::chooseSchedule(const string& pid, string& doctor, string& date, string& time) {
    // Step 1: date
    date = askDate("Date", false);
    if (date.empty()) return false;

    // Step 2: times that still have at least one free doctor
    string times[NUM_SLOTS];
    int freeCount[NUM_SLOTS];
    int n = 0;
    for (int i = 0; i < NUM_SLOTS; i++) {
        if (isPastSlot(date, SLOTS[i])) continue;          // already started today
        if (patientBusy(pid, date, SLOTS[i])) continue;    // patient already booked then
        int cnt = countFreeDoctors(date, SLOTS[i]);
        if (cnt > 0) {
            times[n] = SLOTS[i];
            freeCount[n] = cnt;
            n++;
        }
    }
    if (n == 0) {
        cout << "No free times on this date." << endl;
        return false;
    }

    cout << "Available times on " << date << ":" << endl;
    for (int i = 0; i < n; i++)
        cout << i + 1 << ". " << timeRange(times[i]) << "  ("
        << freeCount[i] << (freeCount[i] == 1 ? " doctor free)" : " doctors free)") << endl;

    int c = readInt("Select time: ");
    if (c < 1 || c > n) {
        cout << "Invalid choice." << endl;
        return false;
    }
    time = times[c - 1];

    // Step 3: doctors who are free at that time
    string names[MAX_DOCTOR];
    int m = 0;
    for (int i = 0; i < doctorCount; i++)
        if (doctorIsFree(i, date, time)) names[m++] = doctors[i].getName();

    cout << "Doctors available at " << timeRange(time) << ":" << endl;
    for (int i = 0; i < m; i++)
        cout << i + 1 << ". " << names[i] << endl;

    int d = readInt("Select doctor: ");
    if (d < 1 || d > m) {
        cout << "Invalid choice." << endl;
        return false;
    }
    doctor = names[d - 1];
    return true;
}

// ============ Register & Login ============
void ClinicSystem::registerPatient() {
    line();
    cout << "REGISTER PATIENT" << endl;
    if (patientCount >= MAX_PATIENT) {
        cout << "System is full, cannot register more patients." << endl;
        return;
    }

    string name = readLine("Patient name : ");
    if (name.empty()) {
        cout << "Name is required!" << endl;
        return;
    }

    string phone = readLine("Phone number : ");
    if (!isDigits(phone) || phone.size() < 10 || phone.size() > 11) {
        cout << "Invalid phone number (10-11 digits, numbers only)." << endl;
        return;
    }

    string ic = readLine("IC number (12 digits, no '-'): ");
    if (!isDigits(ic) || ic.size() != 12) {
        cout << "Invalid IC number (must be 12 digits)." << endl;
        return;
    }
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].getIc() == ic) {
            cout << "This IC number is already registered." << endl;
            return;
        }
    }

    string num = to_string(patientCount + 1);
    while (num.size() < 3) num = "0" + num;
    string pid = "P" + num;

    patients[patientCount++] = Patient(pid, name, phone, ic);
    saveData();
    cout << "Registration successful! Your ID: " << pid << endl;
}

string ClinicSystem::loginPatient() {
    line();
    cout << "LOGIN PATIENT" << endl;
    string pid = readLine("ID Number    : ");
    string phone = readLine("Phone number : ");

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].getId() == pid && patients[i].getPhone() == phone) {
            cout << "Welcome, " << patients[i].getName() << "!" << endl;
            return pid;
        }
    }
    cout << "Wrong ID or phone number." << endl;
    return "";
}

// ============ Patient functions ============
void ClinicSystem::displayProfile(const string& pid) {
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].getId() == pid) {
            line();
            cout << "PROFILE" << endl;
            patients[i].display();
        }
    }
}

int ClinicSystem::countMine(const string& pid) const {
    int n = 0;
    for (int i = 0; i < apptCount; i++)
        if (appts[i].getPatientId() == pid) n++;
    return n;
}

void ClinicSystem::displayRecord(const string& pid) {
    line();
    cout << "RECORD APPOINTMENT" << endl;
    if (countMine(pid) == 0) {
        cout << "No appointments." << endl;
        return;
    }
    Appointment::printHeader();
    for (int i = 0; i < apptCount; i++)
        if (appts[i].getPatientId() == pid) appts[i].display();
}

void ClinicSystem::bookAppointment(const string& pid) {
    line();
    cout << "BOOKING APPOINTMENT" << endl;
    if (apptCount >= MAX_APPT) {
        cout << "System is full." << endl;
        return;
    }

    string doctor, date, time;
    if (!chooseSchedule(pid, doctor, date, time)) return;

    appts[apptCount++] = Appointment(nextApptId, pid, doctor, date, time);
    cout << "Booking successful! Appointment ID: " << nextApptId << endl;
    cout << doctor << " on " << date << " at " << timeRange(time) << endl;
    nextApptId++;
    saveData();
}

int ClinicSystem::findMyAppt(const string& pid) {
    displayRecord(pid);
    if (countMine(pid) == 0) return -1;

    int aid = readInt("Enter Appointment ID: ");
    for (int i = 0; i < apptCount; i++)
        if (appts[i].getId() == aid && appts[i].getPatientId() == pid) return i;

    cout << "Appointment not found." << endl;
    return -1;
}

void ClinicSystem::rescheduleAppointment(const string& pid) {
    line();
    cout << "RESCHEDULE APPOINTMENT" << endl;
    int i = findMyAppt(pid);
    if (i == -1) return;

    string doctor, date, time;
    if (!chooseSchedule(pid, doctor, date, time)) return;

    appts[i].setSchedule(doctor, date, time);
    saveData();
    cout << "Rescheduled successfully!" << endl;
    cout << doctor << " on " << date << " at " << timeRange(time) << endl;
}

void ClinicSystem::cancelAppointment(const string& pid) {
    line();
    cout << "CANCEL APPOINTMENT" << endl;
    int i = findMyAppt(pid);
    if (i == -1) return;

    string yn = readLine("Are you sure you want to cancel? (y/n): ");
    if (yn == "y" || yn == "Y") {
        removeAppt(i);
        saveData();
        cout << "Appointment cancelled." << endl;
    }
}

void ClinicSystem::patientMenu(const string& pid) {
    int c;
    do {
        line();
        cout << "PATIENT MENU" << endl;
        cout << "1. Display Profile" << endl;
        cout << "2. Display Record Appointment" << endl;
        cout << "3. Booking Appointment" << endl;
        cout << "4. Reschedule Appointment" << endl;
        cout << "5. Cancel Appointment" << endl;
        cout << "6. Logout" << endl;
        c = readInt("Choose: ");

        switch (c) {
        case 1: displayProfile(pid); break;
        case 2: displayRecord(pid); break;
        case 3: bookAppointment(pid); break;
        case 4: rescheduleAppointment(pid); break;
        case 5: cancelAppointment(pid); break;
        case 6: break;
        default: cout << "Invalid choice." << endl;
        }
    } while (c != 6);
}

// ============ Admin functions ============
bool ClinicSystem::adminLogin() {
    line();
    string pw = readLine("Admin password: ");
    return pw == ADMIN_PASSWORD;
}

void ClinicSystem::adminRecord() {
    line();
    cout << "RECORD APPOINTMENT (ALL)" << endl;
    if (apptCount == 0) {
        cout << "No appointments." << endl;
        return;
    }
    Appointment::printHeader();
    for (int i = 0; i < apptCount; i++) appts[i].display();
}

void ClinicSystem::adminSelectDate() {
    line();
    cout << "SELECT DATE APPOINTMENT" << endl;
    string date = askDate("Date", true);
    if (date.empty()) return;

    int n = 0;
    for (int i = 0; i < apptCount; i++)
        if (appts[i].getDate() == date) n++;

    if (n == 0) {
        cout << "No appointments on " << date << "." << endl;
        return;
    }
    cout << "Appointments on " << date << ":" << endl;
    Appointment::printHeader();
    for (int i = 0; i < apptCount; i++)
        if (appts[i].getDate() == date) appts[i].display();
}

void ClinicSystem::adminDoctor() {
    line();
    cout << "DOCTOR AVAILABLE" << endl;
    for (int i = 0; i < doctorCount; i++)
        cout << i + 1 << ". " << doctors[i].getName() << " - "
        << (doctors[i].isAvailable() ? "Available" : "Not available") << endl;

    int c = readInt("Doctor number to toggle status (0 = skip): ");
    if (c >= 1 && c <= doctorCount) {
        doctors[c - 1].toggle();
        saveData();
        cout << "Status updated." << endl;
    }
}

void ClinicSystem::adminBlockTime() {
    line();
    cout << "BLOCK TIME" << endl;
    if (blockCount >= MAX_BLOCK) {
        cout << "Block list is full." << endl;
        return;
    }

    // Step 1: choose which doctor to block
    for (int i = 0; i < doctorCount; i++)
        cout << i + 1 << ". " << doctors[i].getName() << endl;
    int d = readInt("Select doctor: ");
    if (d < 1 || d > doctorCount) {
        cout << "Invalid choice." << endl;
        return;
    }
    string doctor = doctors[d - 1].getName();

    // Step 2: choose the date
    string date = askDate("Date", false);
    if (date.empty()) return;

    // Show the doctor's schedule for that date
    cout << "Schedule for " << doctor << " on " << date << ":" << endl;
    for (int i = 0; i < NUM_SLOTS; i++) {
        cout << "  " << timeRange(SLOTS[i]) << "  ";
        if (isBlocked(doctor, date, SLOTS[i])) cout << "(BLOCKED)";
        else if (isTaken(doctor, date, SLOTS[i])) cout << "(BOOKED)";
        else cout << "(free)";
        cout << endl;
    }

    // Step 3: choose the period to block (from - to)
    cout << "Clinic hours: " << minutesToTime(CLINIC_OPEN) << " - "
        << minutesToTime(CLINIC_CLOSE) << endl;
    string from = askTime("Block FROM time");
    if (from.empty()) return;
    string to = askTime("Block TO time");
    if (to.empty()) return;

    int fromMin = timeToMinutes(from);
    int toMin = timeToMinutes(to);

    if (fromMin < CLINIC_OPEN || toMin > CLINIC_CLOSE) {
        cout << "Time must be within clinic hours ("
            << minutesToTime(CLINIC_OPEN) << " - " << minutesToTime(CLINIC_CLOSE) << ")." << endl;
        return;
    }
    if (fromMin >= toMin) {
        cout << "The FROM time must be earlier than the TO time." << endl;
        return;
    }

    // Step 4: refuse if the doctor already has a booking in that period
    string booked = findBookedInRange(doctor, date, fromMin, toMin);
    if (!booked.empty()) {
        cout << "Cannot block: " << doctor << " already has an appointment at "
            << timeRange(booked) << " on " << date << "." << endl;
        return;
    }

    blocked[blockCount++] = BlockTime(doctor, date, from, to);
    saveData();
    cout << doctor << " is blocked on " << date << " from " << from << " to " << to << "." << endl;
}

void ClinicSystem::adminDelete() {
    line();
    cout << "DELETE APPOINTMENT" << endl;
    if (apptCount == 0) {
        cout << "No appointments." << endl;
        return;
    }
    Appointment::printHeader();
    for (int i = 0; i < apptCount; i++) appts[i].display();

    int aid = readInt("Appointment ID to delete: ");
    for (int i = 0; i < apptCount; i++) {
        if (appts[i].getId() == aid) {
            removeAppt(i);
            saveData();
            cout << "Appointment deleted." << endl;
            return;
        }
    }
    cout << "Not found." << endl;
}

void ClinicSystem::adminMenu() {
    int c;
    do {
        line();
        cout << "ADMIN MENU" << endl;
        cout << "1. Record Appointment" << endl;
        cout << "2. Select Date Appointment" << endl;
        cout << "3. Doctor Available" << endl;
        cout << "4. Block Time" << endl;
        cout << "5. Delete Appointment" << endl;
        cout << "6. Logout" << endl;
        c = readInt("Choose: ");

        switch (c) {
        case 1: adminRecord(); break;
        case 2: adminSelectDate(); break;
        case 3: adminDoctor(); break;
        case 4: adminBlockTime(); break;
        case 5: adminDelete(); break;
        case 6: break;
        default: cout << "Invalid choice." << endl;
        }
    } while (c != 6);
}

// ============ Main Menu ============
void ClinicSystem::run() {
    int c;
    do {
        line();
        cout << "  " << CLINIC_NAME << endl;
        line();
        cout << "1. Register" << endl;
        cout << "2. Log in patient" << endl;
        cout << "3. Admin Log in" << endl;
        cout << "4. Exit" << endl;
        c = readInt("Choose: ");

        switch (c) {
        case 1:
            registerPatient();
            break;
        case 2: {
            string pid = loginPatient();
            if (!pid.empty()) patientMenu(pid);
            break;
        }
        case 3:
            if (adminLogin()) adminMenu();
            else cout << "Wrong password." << endl;
            break;
        case 4:
            cout << "Thank you! Goodbye." << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (c != 4);
}