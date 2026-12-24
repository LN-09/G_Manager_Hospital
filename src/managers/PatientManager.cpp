#include "managers/PatientManager.h"
#include <iostream>

bool PatientManager::add(const Patient& patient) {
    // TODO
    return false;
}

Patient* PatientManager::findById(const std::string& id) {
    // TODO
    return nullptr;
}

std::vector<const Patient*> PatientManager::search(const std::string& keyword) const {
    // TODO
    return {};
}

const std::vector<Patient>& PatientManager::getAll() const {
    return patients_;
}
