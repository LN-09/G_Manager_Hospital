#pragma once
// Danh sách bệnh nhân: thêm, sửa, tìm kiếm
#include <vector>
#include "models/Patient.h"

class PatientManager {
private:
    std::vector<Patient> patients_;
    int nextId = 1;
public:
    int addPatient(const std::string& fullName, const std::string& birthDate,
                   const std::string& gender, const std::string& address, const std::string& phone);
    const Patient* findById(int id) const;
    bool add(const Patient& patient);
    Patient* findById(const std::string& id);
    std::vector<const Patient*> search(const std::string& keyword) const;
    const std::vector<Patient>& getAll() const;
};
