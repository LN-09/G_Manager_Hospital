#include "ui/PatientMenu.h"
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

        if (!std::getline(std::cin, choice)){
            break;
        }
        if(choice == "1"){
            //đăng ký bệnh nhânn
            manager.addPatient();
        }
        if(choice == "2"){
            //hiện danh sách bệnh nhân
            manager.listPatients();
        }
        if(choice == "3"){
            //tìm kiếm bệnh nhân
            std::string keyword;

            std::cout<< "\nNhap ID, ho ten hoac so dien thoai: ";
            std::getline(std::cin, keyword);

            Patient* patient = manager.findPatientByKeyWord(keyword);

            if(patient != nullptr){
                patient ->displayInformation();
            }
            else{
                std::cout << "\nKhong tim thay benh nhan\n";
            }
        }
        else if (choice == "4")
        {
            /* code */
            // Cập nhật thông tin bệnh nhân
            std::string idInput;

            std::cout << "\nNhap ID benh nhan can cap nhat: ";
            std::getline(std::cin, idInput);

            try {
                int id = std::stoi(idInput);
                manager.updatePatient(id);
            }
            catch (...) {
                std::cout << "\nID khong hop le!\n";
            }
            
        }
        else if (choice == "0") {
            std::cout << "\nDang quay lai menu chinh...\n";
            break;
        }
        else {
            std::cout << "\nLua chon khong hop le! Vui long chon lai.\n";
        }
    }
        
    

}
