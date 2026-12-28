#pragma once
// Danh sách bệnh nhân: thêm, sửa, tìm kiếm
#include <vector>
#include <string>
#include "models/Patient.h"

class PatientManager {
private:
    std::vector<Patient> patients_;
    int nextId;
public:
    PatientManager();
    void addPatient();
    int addPatient(const std::string& fullName, const std::string& birthDate,
                   const std::string& gender, const std::string& address, const std::string& phone);
    const Patient* findById(int id) const;
    const std::vector<Patient>& getAll() const;
    void listPatients() const;
    Patient* findPatientByKeyWord(const std::string& keyword);
    bool updatePatient(int id);
};
