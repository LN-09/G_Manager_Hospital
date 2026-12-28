#include "managers/PatientManager.h"
#include <iostream>
#include <algorithm>
#include <cctype>

//constructor
PatientManager::PatientManager(){
    nextId = 1;
}
// Trả về danh sách bệnh nhân để bên ngoài đọc
const std::vector<Patient>& PatientManager::getPatients() const {
    return patients_;
}

//Manager chỉ trả về danh sách để bên ngoài đọc
// Tìm kiếm bệnh nhân theo ID, họ tên hoặc số điện thoại
std::vector<Patient*> PatientManager::findPatientsByKeyWord(
    const std::string& keyword
) {
    std::vector<Patient*> results;

    // Không tìm kiếm nếu từ khóa rỗng
    if (keyword.empty()) {
        return results;
    }

    // Chuyển từ khóa thành chữ thường
    std::string lowerKeyword = keyword;

    std::transform(
        lowerKeyword.begin(),
        lowerKeyword.end(),
        lowerKeyword.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        }
    );

    // Duyệt danh sách bệnh nhân
    for (Patient& patient : patients_) {
        // Lấy thông tin cần tìm kiếm
        std::string id = std::to_string(patient.getId());
        std::string fullName = patient.getFullName();
        std::string phone = patient.getPhone();

        // Chuyển họ tên thành chữ thường
        std::transform(
            fullName.begin(),
            fullName.end(),
            fullName.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            }
        );

        // Kiểm tra từ khóa có xuất hiện trong ID, tên hoặc số điện thoại
        if (id == lowerKeyword ||
            fullName.find(lowerKeyword) != std::string::npos ||
            phone.find(lowerKeyword) != std::string::npos) {

            results.push_back(&patient);
        }
    }

    return results;
}

//thêm bệnh nhân mới
void PatientManager::addPatient(
    std::string fullName,
    std::string birthDate,
    std::string gender,
    std::string address,
    std::string phone
) {
    // Tạo bệnh nhân với dữ liệu được truyền vào
    Patient patient(
        fullName,
        birthDate,
        gender,
        address,
        phone
    );
    // Cấp ID
    patient.setId(nextId);
    // Lưu vào danh sách
    patients_.push_back(patient);
    std::cout << "\nDang ky benh nhan thanh cong!\n";
    std::cout << "Ma benh nhan: " << nextId << '\n';
    nextId++;
}


bool PatientManager::updatePatient(
    int id,
    std::string fullName,
    std::string birthDate,
    std::string gender,
    std::string address,
    std::string phone
) {
    for (int i = 0; i < static_cast<int>(patients_.size()); i++) {
        if (patients_[i].getId() == id) {
            return patients_[i].updateInformation(
                fullName,
                birthDate,
                gender,
                address,
                phone
            );
        }
    }

    return false;
}
