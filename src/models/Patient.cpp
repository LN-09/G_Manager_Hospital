#include "models/Patient.h"

Patient::Patient(std::string fullName, std::string birthDate, std::string gender,
                 std::string address, std::string phone)
    : Patient(0, fullName, birthDate, gender, address, phone) {}

Patient::Patient(int id, const std::string& fullName, const std::string& birthDate,
                 const std::string& gender, const std::string& address, const std::string& phone)
    : id(id), fullName(fullName), birthDate(birthDate), gender(gender), address(address), phone(phone) {}

int Patient::getId() const { return id; }
const std::string& Patient::getFullName() const { return fullName; }
const std::string& Patient::getPhone() const { return phone; }

Patient::~Patient() {
    // TODO: Implement destructor
}

void Patient::updateInformation(std::string fullName, std::string birthDate, std::string gender,
                                std::string address, std::string phone) {
    // TODO: Implement update information
}

void Patient::displayInformation() const {
    // TODO: Implement display information
}

void Patient::ListPatient() const {
    // TODO: Implement list patient
}

Patient* findPatientByKeyWord(const std::string& keyword) {
    // TODO: Implement find patient by key word
    return nullptr;
}
