#include "Utils.h"
#include <iostream>
#include <ctime>
#include <cctype>
using namespace std;

void line() {
    cout << string(45, '-') << endl;
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '|') s[i] = ' ';   // avoid breaking the save file
    }
    return s;
}

int readInt(const string& prompt) {
    string s = readLine(prompt);
    if (s.empty() || s.size() > 6) return -1;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return -1;
    return stoi(s);
}

bool isDigits(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int daysInMonth(int m, int y) {
    int days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m == 2 && isLeap(y)) return 29;
    return days[m - 1];
}

// Check DD-MM-YYYY format and that the date really exists
bool isValidDate(const string& d) {
    if (d.size() != 10) return false;
    if (d[2] != '-' || d[5] != '-') return false;
    if (!isDigits(d.substr(0, 2)) || !isDigits(d.substr(3, 2)) || !isDigits(d.substr(6, 4)))
        return false;
    int dd = stoi(d.substr(0, 2));
    int mm = stoi(d.substr(3, 2));
    int yy = stoi(d.substr(6, 4));
    if (yy < 2000 || mm < 1 || mm > 12) return false;
    return dd >= 1 && dd <= daysInMonth(mm, yy);
}

// "25-12-2030" -> 20301225 (so dates can be compared as numbers)
int dateToInt(const string& d) {
    return stoi(d.substr(6, 4)) * 10000 + stoi(d.substr(3, 2)) * 100 + stoi(d.substr(0, 2));
}

int todayInt() {
    time_t t = time(0);
    tm now;
    localtime_s(&now, &t);
    return (now.tm_year + 1900) * 10000 + (now.tm_mon + 1) * 100 + now.tm_mday;
}

// Ask for a date until it is valid. Returns "" if the user types 0 (cancel)
string askDate(const string& prompt, bool allowPast) {
    while (true) {
        string d = readLine(prompt + " (DD-MM-YYYY, 0 = cancel): ");
        if (d == "0") return "";
        if (!isValidDate(d)) {
            cout << "Invalid date. Use DD-MM-YYYY, for example 25-12-2030" << endl;
            continue;
        }
        if (!allowPast && dateToInt(d) < todayInt()) {
            cout << "That date has already passed. Please choose another date." << endl;
            continue;
        }
        return d;
    }
}

// Split one line of a file by '|'
int splitLine(const string& s, string parts[], int maxParts) {
    int n = 0;
    string cur = "";
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '|') {
            if (n < maxParts) parts[n++] = cur;
            cur = "";
        }
        else {
            cur += s[i];
        }
    }
    if (n < maxParts) parts[n++] = cur;
    return n;
}

// ============ Time helpers ============
// Check HH:MM format (24-hour)
bool isValidTime(const string& t) {
    if (t.size() != 5 || t[2] != ':') return false;
    if (!isDigits(t.substr(0, 2)) || !isDigits(t.substr(3, 2))) return false;
    int h = stoi(t.substr(0, 2));
    int m = stoi(t.substr(3, 2));
    return h <= 23 && m <= 59;
}

int timeToMinutes(const string& t) {
    return stoi(t.substr(0, 2)) * 60 + stoi(t.substr(3, 2));
}

string minutesToTime(int m) {
    string h = to_string(m / 60);
    string mi = to_string(m % 60);
    if (h.size() < 2) h = "0" + h;
    if (mi.size() < 2) mi = "0" + mi;
    return h + ":" + mi;
}

// Appointment start time -> "start-end" (each appointment is 1 hour)
string timeRange(const string& start) {
    return start + "-" + minutesToTime(timeToMinutes(start) + SLOT_MINUTES);
}

// Ask for a time until it is valid. Returns "" if the user types 0 (cancel)
string askTime(const string& prompt) {
    while (true) {
        string t = readLine(prompt + " (HH:MM, 0 = cancel): ");
        if (t == "0") return "";
        if (!isValidTime(t)) {
            cout << "Invalid time. Use HH:MM, for example 10:30" << endl;
            continue;
        }
        return t;
    }
}

int nowMinutes() {
    time_t t = time(0);
    tm now;
    localtime_s(&now, &t);
    return now.tm_hour * 60 + now.tm_min;
}

// True if the date is today and the slot has already started
bool isPastSlot(const string& date, const string& slot) {
    return dateToInt(date) == todayInt() && timeToMinutes(slot) <= nowMinutes();
}