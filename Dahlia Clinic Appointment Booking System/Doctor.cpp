#include "Doctor.h"
using namespace std;

Doctor::Doctor() {
    available = true;
}

Doctor::Doctor(string n, bool a) {
    name = n;
    available = a;
}

string Doctor::getName() const { return name; }
bool Doctor::isAvailable() const { return available; }

void Doctor::toggle() {
    available = !available;
}