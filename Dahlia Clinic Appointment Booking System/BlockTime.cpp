#include "BlockTime.h"
using namespace std;

BlockTime::BlockTime() {}

BlockTime::BlockTime(string doc, string d, string from, string to) {
    doctor = doc;
    date = d;
    fromTime = from;
    toTime = to;
}

string BlockTime::getDoctor() const { return doctor; }
string BlockTime::getDate() const { return date; }
string BlockTime::getFrom() const { return fromTime; }
string BlockTime::getTo() const { return toTime; }