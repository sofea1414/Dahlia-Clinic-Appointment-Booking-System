#include "Patient.h"
#include <iostream>
using namespace std;

Patient::Patient() {}

Patient::Patient(string i, string n, string p, string c) {
    id = i;
    name = n;
    phone = p;
    ic = c;
}

string Patient::getId() const { return id; }
string Patient::getName() const { return name; }
string Patient::getPhone() const { return phone; }
string Patient::getIc() const { return ic; }

void Patient::display() const {
    cout << "ID Number : " << id << endl;
    cout << "Name      : " << name << endl;
    cout << "IC Number : " << ic << endl;
    cout << "Phone     : " << phone << endl;
}