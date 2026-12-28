#include "ui/PatientMenu.h"
#include "ui/ClinicConsole.h"
#include <iostream>
#include <string>

void patientMenu(PatientManager& manager) {
    std::string choice;

    while (true) {
        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "           MENU BENH NHAN               \n";
        std::cout << "========================================\n";
        std::cout << "  1. Dang ky benh nhan\n";
        std::cout << "  2. Xem danh sach benh nhan\n";
        std::cout << "  3. Tim kiem benh nhan\n";
        std::cout << "  4. Cap nhat thong tin benh nhan\n";
        std::cout << "  0. Quay lai menu chinh\n";
        std::cout << "========================================\n";
        std::cout << "Nhap lua chon: ";

        if (!std::getline(std::cin, choice)) break;

        if (choice == "1") {
            manager.addPatient();
        } else if (choice == "2") {
            manager.listPatients();
        } else if (choice == "3") {
            const std::string keyword = clinicConsole::readLine("\nNhap ID, ho ten hoac so dien thoai: ");
            if (!std::cin) break;
            const Patient* patient = manager.findPatientByKeyWord(keyword);
            if (patient) {
                patient->displayInformation();
            } else {
                std::cout << "\nKhong tim thay benh nhan\n";
            }
        } else if (choice == "4") {
            const int id = clinicConsole::readNumber("\nNhap ID benh nhan can cap nhat: ");
            if (!std::cin) break;
            if (id > 0) {
                manager.updatePatient(id);
            } else {
                std::cout << "\nID khong hop le!\n";
            }
        } else if (choice == "0") {
            std::cout << "\nDang quay lai menu chinh...\n";
            break;
        } else {
            std::cout << "\nLua chon khong hop le! Vui long chon lai.\n";
        }
    }
}
