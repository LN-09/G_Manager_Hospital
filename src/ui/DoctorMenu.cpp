#include "ui/DoctorMenu.h"

#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace{
    std::string readLine(const std::string &prompt){
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        return line;
    }

    bool parseDoctorId(const std::string &text, int &id){
        const char *end = text.data() + text.size();
        auto result = std::from_chars(text.data(), end, id);
        return result.ec == std::errc{} && result.ptr == end;
    }

    int readMenuChoice(){
        std::string input = readLine("Chon chuc nang: ");
        try{
            return std::stoi(input);
        }
        catch (...){
            return -1;
        }
    }

    void printAllDoctors(const DoctorManager &manager){
        const std::vector<Doctor> &doctors = manager.getAll();
        if (doctors.empty()){
            std::cout << "Danh sach bac si hien dang trong.\n";
            return;
        }
        std::cout << "\n--- DANH SACH BAC SI (" << doctors.size() << ") ---\n";
        for (const Doctor &doctor : doctors){
            doctor.printInfo();
        }
    }

    void handleAddDoctor(DoctorManager &manager){
        std::string idText = readLine("Nhap ma bac si: ");
        std::string name = readLine("Nhap ho ten: ");
        std::string phone = readLine("Nhap so dien thoai: ");
        std::string specialty = readLine("Nhap chuyen khoa: ");

        try{
            int id;
            if (!parseDoctorId(idText, id)){
                throw std::invalid_argument("Ma bac si");
            }
            Doctor doctor(id, name, phone, specialty, true);
            if (manager.add(doctor)){
                std::cout << "Them bac si thanh cong!\n";
            }else{
                std::cout << "Loi: Ma bac si da ton tai.\n";
            }
        }catch (const std::invalid_argument &e){
            std::cout << "Du lieu khong hop le: " << e.what() << "\n";
        }
    }

    void handleUpdateDoctor(DoctorManager &manager){
        std::string idText = readLine("Nhap ma bac si can sua: ");
        int id;
        Doctor *doctor = parseDoctorId(idText, id) ? manager.findById(id) : nullptr;
        if (doctor == nullptr){
            std::cout << "Khong tim thay bac si co ma: " << idText << "\n";
            return;
        }

        std::cout << "Thong tin hien tai:\n";
        doctor->printInfo();
        std::cout << "(Nhan Enter de giu nguyen gia tri cu)\n";

        std::string newName = readLine("Ten moi: ");
        std::string newPhone = readLine("So dien thoai moi: ");
        std::string newSpecialty = readLine("Chuyen khoa moi: ");

        try{
            if (!newName.empty())
                doctor->setName(newName);
            if (!newPhone.empty())
                doctor->setPhone(newPhone);
            if (!newSpecialty.empty())
                doctor->setSpecialty(newSpecialty);
            std::cout << "Cap nhat thong tin thanh cong!\n";
        }catch (const std::invalid_argument &e){
            std::cout << "Cap nhat that bai: " << e.what() << "\n";
        }
    }

    void handleSearchDoctor(const DoctorManager &manager){
        std::string keyword = readLine("Nhap tu khoa (ma, ten, SDT, chuyen khoa): ");
        std::vector<const Doctor *> results = manager.search(keyword);

        if (results.empty()){
            std::cout << "Khong tim thay bac si nao phu hop.\n";
            return;
        }
        std::cout << "\n--- KET QUA TIM KIEM (" << results.size() << ") ---\n";
        for (const Doctor *doctor : results){
            doctor->printInfo();
        }
    }

    void handleToggleActive(DoctorManager &manager){
        std::string idText = readLine("Nhap ma bac si can doi trang thai: ");
        int id;
        Doctor *doctor = parseDoctorId(idText, id) ? manager.findById(id) : nullptr;
        if (doctor == nullptr){
            std::cout << "Khong tim thay bac si co ma: " << idText << "\n";
            return;
        }

        bool newState = !doctor->isActive();
        if (manager.setActive(id, newState)){
            std::cout << "Da chuyen trang thai bac si sang: "
                      << (newState ? "Dang hoat dong" : "Ngung hoat dong") << "\n";
        }
    }
}

void doctorMenu(DoctorManager &manager){
    while (true){
        std::cout << "\n========== QUAN LY BAC SI ==========\n"
                  << "1. Xem danh sach bac si\n"
                  << "2. Them bac si moi\n"
                  << "3. Sua thong tin bac si\n"
                  << "4. Tim kiem bac si\n"
                  << "5. Bat/Tat trang thai hoat dong\n"
                  << "0. Quay lai\n"
                  << "====================================\n";

        int choice = readMenuChoice();
        switch (choice){
        case 1:
            printAllDoctors(manager);
            break;
        case 2:
            handleAddDoctor(manager);
            break;
        case 3:
            handleUpdateDoctor(manager);
            break;
        case 4:
            handleSearchDoctor(manager);
            break;
        case 5:
            handleToggleActive(manager);
            break;
        case 0:
            return;
        default:
            std::cout << "Lua chon khong hop le. Vui long nhap lai.\n";
            break;
        }
    }
}
