#include "models/Patient.h"
#include <iostream>

Patient::Patient(const std::string& id, const std::string& name, const std::string& phone, int birthYear, const std::string& address)
    : Person(id, name, phone), birthYear_(birthYear), address_(address) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

int Patient::getBirthYear() const {
    return birthYear_;
}

const std::string& Patient::getAddress() const {
    return address_;
}

bool Patient::setAddress(const std::string& address) {
    // TODO
    return false;
}

void Patient::printInfo() const {
    // TODO
}
