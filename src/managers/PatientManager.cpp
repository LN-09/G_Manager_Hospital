#include "managers/PatientManager.h"
#include "managers/ClinicTime.h"
#include <limits>

namespace {
bool validBirthDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (int i = 0; i < 10; ++i) {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) return false;
    }
    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));
    if (year == 0 || month < 1 || month > 12 || day < 1) return false;
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    const int maxDay = month == 2 && leap ? 29 : days[month - 1];
    return day <= maxDay && date <= currentDateTime().substr(0, 10);
}
}

// Đăng ký hồ sơ ngay tại quầy tiếp nhận.
int PatientManager::addPatient(const std::string& fullName, const std::string& birthDate,
                               const std::string& gender, const std::string& address,
                               const std::string& phone) {
    if (nextId == std::numeric_limits<int>::max() ||
        fullName.find_first_not_of(" \t\r\n") == std::string::npos ||
        address.find_first_not_of(" \t\r\n") == std::string::npos ||
        !validBirthDate(birthDate) || (gender != "Nam" && gender != "Nu" && gender != "Khac") ||
        phone.empty() || phone.find_first_not_of("0123456789") != std::string::npos) {
        return 0;
    }
    patients_.emplace_back(nextId, fullName, birthDate, gender, address, phone);
    return nextId++;
}

const Patient* PatientManager::findById(int id) const {
    for (const Patient& patient : patients_) {
        if (patient.getId() == id) return &patient;
    }
    return nullptr;
}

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
