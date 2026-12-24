#include "managers/DoctorManager.h"
#include <iostream>

bool DoctorManager::add(const Doctor& doctor) {
    // TODO
    return false;
}

Doctor* DoctorManager::findById(const std::string& id) {
    // TODO
    return nullptr;
}

std::vector<const Doctor*> DoctorManager::search(const std::string& keyword) const {
    // TODO
    return {};
}

bool DoctorManager::setActive(const std::string& id, bool active) {
    // TODO
    return false;
}

const std::vector<Doctor>& DoctorManager::getAll() const {
    return doctors_;
}
