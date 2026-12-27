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
    // Đăng ký bệnh nhân
    void addPatient();
    // Hiển thị danh sách bệnh nhân
    void listPatients() const;
    // Tìm bệnh nhân
    Patient* findPatientByKeyWord(const std::string& keyword);
    // Cập nhật thông tin bệnh nhân
    bool updatePatient(int id);
};
