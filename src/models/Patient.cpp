#include "models/Patient.h"

// Constructor (hàm tạo)
Patient::Patient(
    std::string fullName,
    std::string birthDate,
    std::string gender,
    std::string address,
    std::string phone
) {
    this->id = 0;
    this->fullName = fullName;
    this->birthDate = birthDate;
    this->gender = gender;
    this->address = address;
    this->phone = phone;
}


// Destructor
Patient::~Patient() {
}

// Getter
// int Patient::getId() const {
//     return id;
// }// lỗi
std::string Patient::getFullName() const {
    return fullName;
}
std::string Patient::getBirthDate() const {
    return birthDate;
}
std::string Patient::getGender() const {
    return gender;
}
std::string Patient::getAddress() const {
    return address;
}
std::string Patient::getPhone() const {
    return phone;
}

// Cập nhật bệnh nhân
void Patient::updateInformation(
    std::string fullName,
    std::string birthDate,
    std::string gender,
    std::string address,
    std::string phone
) {
    this->fullName = fullName;
    this->birthDate = birthDate;
    this->gender = gender;
    this->address = address;
    this->phone = phone;
}

// Hiển thị một bệnh nhân
void Patient::displayInformation() const {
    std::cout << "\n========== THONG TIN BENH NHAN ==========\n";
    std::cout << "ID: " << id << '\n';
    std::cout << "Ho ten: " << fullName << '\n';
    std::cout << "Ngay sinh: " << birthDate << '\n';
    std::cout << "Gioi tinh: " << gender << '\n';
    std::cout << "Dia chi: " << address << '\n';
    std::cout << "So dien thoai: " << phone << '\n';
    std::cout << "=========================================\n";
}

// Hiển thị thông tin bệnh nhân
void Patient::ListPatient() const {
    displayInformation();
}

// Tìm bệnh nhân theo từ khóa
Patient* findPatientByKeyWord(const std::string& keyword) {
    // Chưa triển khai vì chưa có danh sách bệnh nhân.
    return nullptr;
}