#include "managers/PatientManager.h"
#include "managers/ClinicTime.h"
#include <iostream>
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

bool validPatientInfo(const std::string& fullName, const std::string& birthDate,
                      const std::string& gender, const std::string& address,
                      const std::string& phone) {
    return fullName.find_first_not_of(" \t\r\n") != std::string::npos &&
           address.find_first_not_of(" \t\r\n") != std::string::npos &&
           validBirthDate(birthDate) && (gender == "Nam" || gender == "Nu" || gender == "Khac") &&
           !phone.empty() && phone.find_first_not_of("0123456789") == std::string::npos;
}
}

PatientManager::PatientManager() : nextId(1) {}

// Đăng ký hồ sơ ngay tại quầy tiếp nhận.
int PatientManager::addPatient(const std::string& fullName, const std::string& birthDate,
                               const std::string& gender, const std::string& address,
                               const std::string& phone) {
    if (nextId == std::numeric_limits<int>::max() ||
        !validPatientInfo(fullName, birthDate, gender, address, phone)) {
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

const std::vector<Patient>& PatientManager::getAll() const {
    return patients_;
}

void PatientManager::addPatient() {
    std::cout << "\n========== DANG KY BENH NHAN ==========\n";
    Patient input("", "", "", "", "");
    input.registerPatient();
    if (!std::cin) return;

    const int id = addPatient(input.getFullName(), input.getBirthDate(), input.getGender(),
                              input.getAddress(), input.getPhone());
    if (id == 0) {
        std::cout << "\nDang ky that bai. Kiem tra thong tin benh nhan.\n";
        return;
    }
    std::cout << "\nDang ky thanh cong!\nMa benh nhan cua ban la: " << id << '\n';
}

void PatientManager::listPatients() const {
    if (patients_.empty()) {
        std::cout << "\nDanh sach benh nhan dang trong!\n";
        return;
    }

    std::cout << "\n========== DANH SACH BENH NHAN ==========\n";
    for (const Patient& patient : patients_) {
        patient.displayInformation();
    }
}

Patient* PatientManager::findPatientByKeyWord(const std::string& keyword) {
    if (keyword.empty()) return nullptr;
    for (Patient& patient : patients_) {
        if (std::to_string(patient.getId()) == keyword ||
            patient.getFullName().find(keyword) != std::string::npos ||
            patient.getPhone().find(keyword) != std::string::npos) {
            return &patient;
        }
    }
    return nullptr;
}

bool PatientManager::updatePatient(int id) {
    for (Patient& patient : patients_) {
        if (patient.getId() != id) continue;

        std::cout << "\n========== CAP NHAT BENH NHAN ==========\n";
        Patient input("", "", "", "", "");
        input.registerPatient();
        if (!std::cin) return false;
        if (!validPatientInfo(input.getFullName(), input.getBirthDate(), input.getGender(),
                              input.getAddress(), input.getPhone())) {
            std::cout << "\nThong tin benh nhan khong hop le!\n";
            return false;
        }
        patient.updateInformation(input.getFullName(), input.getBirthDate(), input.getGender(),
                                  input.getAddress(), input.getPhone());
        std::cout << "\nCap nhat thanh cong!\n";
        return true;
    }
    std::cout << "\nKhong tim thay benh nhan\n";
    return false;
}
