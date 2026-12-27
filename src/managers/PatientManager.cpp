#include "managers/PatientManager.h"
#include <iostream>

//constructor
PatientManager::PatientManager(){
    nextId = 1;
}

//thêm bệnh nhân mới
void PatientManager::addPatient(){
    // Tạo đối tượng bệnh nhân rỗng
    Patient patient("", "", "", "", "");
    // Cho bệnh nhân tự nhập thông tin đăng ký
    patient.registerPatient();
    // Cấp ID tự động
    patient.setId(nextId);
    // Thêm bệnh nhân vào danh sách
    patients_.push_back(patient);
    std::cout << "\nDang ky thanh cong!\n";
    std::cout << "Ma benh nhan cua ban la: " << nextId << '\n';
    // Tăng ID cho bệnh nhân tiếp theo
    nextId++;
}

// Hiển thị danh sách bệnh nhân
void PatientManager::listPatients() const {
    if (patients_.empty()) {
        std::cout << "\nDanh sach benh nhan dang trong!\n";
        return;
    }

    std::cout << "\n========== DANH SACH BENH NHAN ==========\n";

    for (int i = 0; i < static_cast<int>(patients_.size()); i++) {
        patients_[i].displayInformation();//??????? cần xem kỹ
    }
}