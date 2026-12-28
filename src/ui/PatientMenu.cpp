
#include "ui/PatientMenu.h"

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

void patientMenu(PatientManager& manager) {
    std::string choice;

    while (true) {
        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "             MENU BENH NHAN             \n";
        std::cout << "========================================\n";
        std::cout << "1. Dang ky benh nhan\n";
        std::cout << "2. Xem danh sach benh nhan\n";
        std::cout << "3. Tim kiem benh nhan\n";
        std::cout << "4. Cap nhat thong tin benh nhan\n";
        std::cout << "0. Quay lai menu chinh\n";
        std::cout << "========================================\n";
        std::cout << "Nhap lua chon: ";

        if (!std::getline(std::cin, choice)) {
            break;
        }

        // 1. Đăng ký bệnh nhân
        if (choice == "1") {
            std::string fullName;
            std::string birthDate;
            std::string gender;
            std::string address;
            std::string phone;

            std::cout << "\n========== DANG KY BENH NHAN ==========\n";
            std::cout << "Nhap ho ten: ";
            std::getline(std::cin, fullName);
            std::cout << "Nhap ngay sinh: ";
            std::getline(std::cin, birthDate);
            std::cout << "Nhap gioi tinh: ";
            std::getline(std::cin, gender);
            std::cout << "Nhap dia chi: ";
            std::getline(std::cin, address);
            std::cout << "Nhap so dien thoai: ";
            std::getline(std::cin, phone);

            try {
                manager.addPatient(
                    fullName,
                    birthDate,
                    gender,
                    address,
                    phone
                );
            }
            catch (const std::invalid_argument& e) {
                std::cout << "\nDang ky that bai: "
                          << e.what() << '\n';
            }
        }

        // 2. Xem danh sách bệnh nhân
        else if (choice == "2") {
            const std::vector<Patient>& patients =
                manager.getPatients();

            if (patients.empty()) {
                std::cout << "\nDanh sach benh nhan dang trong!\n";
            }
            else {
                std::cout << "\n========== DANH SACH BENH NHAN ==========\n";

                for (const Patient& patient : patients) {
                    std::cout << "\nID: "
                              << patient.getId() << '\n';
                    std::cout << "Ho ten: "
                              << patient.getFullName() << '\n';
                    std::cout << "Ngay sinh: "
                              << patient.getBirthDate() << '\n';
                    std::cout << "Gioi tinh: "
                              << patient.getGender() << '\n';
                    std::cout << "Dia chi: "
                              << patient.getAddress() << '\n';
                    std::cout << "So dien thoai: "
                              << patient.getPhone() << '\n';
                }
            }
        }

        // 3. Tìm kiếm bệnh nhân
        else if (choice == "3") {
            std::string keyword;

            std::cout << "\nNhap ID, ho ten hoac so dien thoai: ";
            std::getline(std::cin, keyword);

            std::vector<Patient*> results =
                manager.findPatientsByKeyWord(keyword);

            if (results.empty()) {
                std::cout << "\nKhong tim thay benh nhan!\n";
            }
            else {
                std::cout << "\nTim thay "
                          << results.size()
                          << " benh nhan:\n";
                for (Patient* patient : results) {
                    std::cout << "\nID: "
                              << patient->getId() << '\n';
                    std::cout << "Ho ten: "
                              << patient->getFullName() << '\n';
                    std::cout << "So dien thoai: "
                              << patient->getPhone() << '\n';
                }
            }
        }
        // 4. Cập nhật thông tin bệnh nhân
        else if (choice == "4") {
            std::string idInput;
            std::string fullName;
            std::string birthDate;
            std::string gender;
            std::string address;
            std::string phone;

            std::cout << "\nNhap ID benh nhan can cap nhat: ";
            std::getline(std::cin, idInput);

            int id;

            try {
                id = std::stoi(idInput);

                if (id <= 0 || std::to_string(id) != idInput) {
                    throw std::invalid_argument("ID khong hop le");
                }
            }
            catch (const std::exception& e) {
                std::cout << "\nID khong hop le!\n";
                continue;
            }
            std::cout << "Nhap ho ten moi: ";
            std::getline(std::cin, fullName);
            std::cout << "Nhap ngay sinh moi: ";
            std::getline(std::cin, birthDate);
            std::cout << "Nhap gioi tinh moi: ";
            std::getline(std::cin, gender);
            std::cout << "Nhap dia chi moi: ";
            std::getline(std::cin, address);
            std::cout << "Nhap so dien thoai moi: ";
            std::getline(std::cin, phone);

            if (manager.updatePatient(
                id,
                fullName,
                birthDate,
                gender,
                address,
                phone
            )) {
                std::cout << "\nCap nhat thanh cong!\n";
            }
            else {
                std::cout << "\nCap nhat that bai!\n";
                std::cout << "Vui long kiem tra ID va thong tin nhap vao.\n";
            }
        }
        // 0. Quay lại menu chính
        else if (choice == "0") {
            std::cout << "\nDang quay lai menu chinh...\n";
            break;
        }
        else {
            std::cout << "\nLua chon khong hop le!\n";
        }
    }
}
