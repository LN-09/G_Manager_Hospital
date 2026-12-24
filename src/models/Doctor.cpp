#include "models/Doctor.h"
#include <iostream>

using namespace std;

Doctor::Doctor(string fullName, string specialty, string phone) {
    this->fullName = fullName;
    this->specialty = specialty;
    this->phone = phone;
}

Doctor::~Doctor() {
    
}

Doctor Doctor::updateInformation(string fullName, string specialty, string phone) {
    this->fullName = fullName;
    this->specialty = specialty;
    this->phone = phone;
    return *this;
}

void Doctor::setActive(bool active) {
    this->active = active;
}

bool Doctor::isActive() const {
    return this->active;
}