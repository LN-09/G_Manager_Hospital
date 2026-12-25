#include "managers/DoctorManager.h"

#include <algorithm>
#include <cctype>
#include <string>

namespace {
    std::string toLower(const std::string& text){
        std::string result = text;
        std::transform(result.begin(), result.end(), result.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        return result;
    }
}

bool DoctorManager::add(const Doctor& doctor){
    if (findById(doctor.getId()) != nullptr){
        return false;
    }
    doctors_.push_back(doctor);
    return true;
}

Doctor* DoctorManager::findById(const std::string& id){
    for (Doctor& doctor : doctors_){
        if (doctor.getId() == id){
            return &doctor;
        }
    }
    return nullptr;
}

std::vector<const Doctor*> DoctorManager::search(const std::string& keyword) const{
    std::vector<const Doctor*> results;
    std::string key = toLower(keyword);

    for (const Doctor& doctor : doctors_){
        if (toLower(doctor.getId()).find(key) != std::string::npos ||
            toLower(doctor.getName()).find(key) != std::string::npos ||
            toLower(doctor.getSpecialty()).find(key) != std::string::npos ||
            toLower(doctor.getPhone()).find(key) != std::string::npos) {
            results.push_back(&doctor);
        }
    }
    return results;
}

bool DoctorManager::setActive(const std::string& id, bool active){
    Doctor* doctor = findById(id);
    if (doctor == nullptr) {
        return false;
    }
    doctor->setActive(active);
    return true;
}

const std::vector<Doctor>& DoctorManager::getAll() const{
    return doctors_;
}