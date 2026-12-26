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
int Patient::getId() const {
    return id;
}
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
// void Patient::ListPatient() const {
//     displayInformation();
// }

// Bệnh nhân tự đăng ký
void Patient::registerPatient() {
    std::cout << "\n========== DANG KY BENH NHAN ==========\n";
    std::cout << "Nhap ho ten: ";
    std::getline(std::cin, fullName);
    std::cout << "Nhap ngay sinh (dd/mm/yyyy): ";
    std::getline(std::cin, birthDate);
    std::cout << "Nhap gioi tinh: ";
    std::getline(std::cin, gender);
    std::cout << "Nhap dia chi: ";
    std::getline(std::cin, address);
    std::cout << "Nhap so dien thoai: ";
    std::getline(std::cin, phone);
    std::cout << "\nDang ky thong tin thanh cong!\n";
}

// Tìm bệnh nhân theo từ khóa chuyển sang patientmanager.cpp
// Patient* findPatientByKeyWord(
//     const std::vector<Patient>& patients,
//     const std::string& keyword
// ) {
//     for (int i = 0; i < static_cast<int>(patients.size()); i++) {

//         if (std::to_string(patients[i].id).find(keyword) != std::string::npos ||
//             patients[i].fullName.find(keyword) != std::string::npos ||
//             patients[i].phone.find(keyword) != std::string::npos) {

//             return const_cast<Patient*>(&patients[i]);
//         }
//     }

//     return nullptr;
// }