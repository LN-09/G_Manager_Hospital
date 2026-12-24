#include "models/Doctor.h"
#include <iostream>

Doctor::Doctor(const std::string& id, const std::string& name, const std::string& phone, const std::string& specialty)
    : Person(id, name, phone), specialty_(specialty), active_(true) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

const std::string& Doctor::getSpecialty() const {
    return specialty_;
}

bool Doctor::isActive() const {
    return active_;
}

bool Doctor::setSpecialty(const std::string& specialty) {
    // TODO
    return false;
}

void Doctor::setActive(bool active) {
    active_ = active;
}

void Doctor::printInfo() const {
    // TODO
}
