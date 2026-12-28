#include "models/Patient.h"
#include <iostream>

Patient::Patient(std::string fullName, std::string birthDate, std::string gender,
                 std::string address, std::string phone)
    : Patient(0, fullName, birthDate, gender, address, phone) {}

Patient::Patient(int id, const std::string& fullName, const std::string& birthDate,
                 const std::string& gender, const std::string& address, const std::string& phone)
    : id(id), fullName(fullName), birthDate(birthDate), gender(gender), address(address), phone(phone) {}

int Patient::getId() const { return id; }
const std::string& Patient::getFullName() const { return fullName; }
const std::string& Patient::getPhone() const { return phone; }
const std::string& Patient::getBirthDate() const { return birthDate; }
const std::string& Patient::getGender() const { return gender; }
const std::string& Patient::getAddress() const { return address; }

Patient::~Patient() = default;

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

void Patient::registerPatient() {
    std::cout << "Nhap ho ten: ";
    std::getline(std::cin, fullName);
    std::cout << "Nhap ngay sinh (YYYY-MM-DD): ";
    std::getline(std::cin, birthDate);
    std::cout << "Nhap gioi tinh (Nam/Nu/Khac): ";
    std::getline(std::cin, gender);
    std::cout << "Nhap dia chi: ";
    std::getline(std::cin, address);
    std::cout << "Nhap so dien thoai: ";
    std::getline(std::cin, phone);
}
