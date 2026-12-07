#pragma once
#include <string>

// ===== Constants =====
const int MAX_PATIENT = 100;
const int MAX_APPT = 200;
const int MAX_DOCTOR = 3;
const int MAX_BLOCK = 100;

// Clinic hours: 08:00 - 17:00, every appointment lasts 1 hour
const int CLINIC_OPEN = 8 * 60;      // 08:00 in minutes
const int CLINIC_CLOSE = 17 * 60;    // 17:00 in minutes
const int SLOT_MINUTES = 60;         // length of one appointment
const int NUM_SLOTS = 9;             // 08:00 until the 16:00-17:00 slot
const std::string SLOTS[NUM_SLOTS] = { "08:00", "09:00", "10:00", "11:00", "12:00",
                                       "13:00", "14:00", "15:00", "16:00" };

const std::string ADMIN_PASSWORD = "admin123";
const std::string CLINIC_NAME = "DAHLIA CLINIC APPOINTMENT BOOKING SYSTEM";

// ===== Helper functions =====
void line();
std::string readLine(const std::string& prompt);
int readInt(const std::string& prompt);
bool isDigits(const std::string& s);
bool isLeap(int y);
int daysInMonth(int m, int y);
bool isValidDate(const std::string& d);
int dateToInt(const std::string& d);
int todayInt();
std::string askDate(const std::string& prompt, bool allowPast);
int splitLine(const std::string& s, std::string parts[], int maxParts);

// ===== Time helpers =====
bool isValidTime(const std::string& t);               // HH:MM, 00:00 - 23:59
int timeToMinutes(const std::string& t);              // "10:30" -> 630
std::string minutesToTime(int m);                     // 630 -> "10:30"
std::string timeRange(const std::string& start);      // "08:00" -> "08:00-09:00"
std::string askTime(const std::string& prompt);       // returns "" if user cancels
int nowMinutes();                                     // current time in minutes
bool isPastSlot(const std::string& date, const std::string& slot);  // slot already started today?