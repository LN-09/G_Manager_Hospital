#include "ui/ServiceMenu.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include "services/Consultation.h"
#include "services/ImagingService.h"
#include "services/LaboratoryTest.h"

namespace {

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

// Tra ve -1 neu khong phai so nguyen khong am
long long readNumber(const std::string& prompt) {
    const std::string line = readLine(prompt);
    if (line.empty() || line.size() > 10 ||
        line.find_first_not_of("0123456789") != std::string::npos)
        return -1;
    return std::stoll(line);
}

void addService(ServiceManager& manager) {
    const std::string type = readLine("Loai (1.Kham 2.Xet nghiem 3.Chan doan hinh anh): ");
    if (type != "1" && type != "2" && type != "3") {
        std::cout << "Loai khong hop le\n";
        return;
    }
    const std::string name = readLine("Ten dich vu: ");
    const long long price = readNumber("Gia co ban: ");
    const long long extra = readNumber(type == "2" ? "So chi so (1-100): " : "Phu phi (>= 0): ");

    try {
        int id = 0;
        if (type == "1") {
            id = manager.addService<Consultation>(name, price, extra);
        } else if (type == "2") {
            // Kiem tra truoc khi ep sang int
            const int count = extra > 100 ? -1 : static_cast<int>(extra);
            id = manager.addService<LaboratoryTest>(name, price, count);
        } else {
            id = manager.addService<ImagingService>(name, price, extra);
        }
        if (id == 0) std::cout << "Het ID\n";
        else std::cout << "Da them, ID = " << id << "\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "Loi: " << e.what() << "\n";
    }
}

// Tra ve 0 neu nhap sai (khong co dich vu nao mang ID 0)
int readId() {
    const long long id = readNumber("ID dich vu: ");
    return (id > 0 && id <= std::numeric_limits<int>::max()) ? static_cast<int>(id) : 0;
}

void updateService(ServiceManager& manager) {
    const int id = readId();
    const MedicalService* s = manager.findById(id);
    if (!s) {
        std::cout << "Khong tim thay\n";
        return;
    }
    s->printInfo();
    const std::string name = readLine("Ten moi: ");
    const long long price = readNumber("Gia co ban moi: ");
    const long long extra = readNumber("Phu phi moi (xet nghiem: so chi so): ");
    std::cout << (manager.updateService(id, name, price, extra) ? "Da cap nhat\n"
                                                                : "Du lieu khong hop le\n");
}

void showCost(ServiceManager& manager) {
    const MedicalService* s = manager.findById(readId());
    if (!s || !s->isActive()) {
        std::cout << "Khong tim thay hoac da ngung cung cap\n";
        return;
    }
    std::cout << "Chi phi: " << s->calculateCost() << " VND\n";
}

}

void serviceMenu(ServiceManager& manager) {
    while (std::cin) {
        const std::string c = readLine(
            "\n--- DICH VU Y TE ---\n1. Them\n2. Xem danh sach\n3. Cap nhat\n"
            "4. Ngung cung cap\n5. Tinh chi phi\n0. Quay lai\nChon: ");
        if (c == "0" || !std::cin) return;
        if (c == "1") addService(manager);
        else if (c == "2") manager.listServices();
        else if (c == "3") updateService(manager);
        else if (c == "4")
            std::cout << (manager.deactivateService(readId())
                              ? "Da ngung cung cap\n"
                              : "Khong tim thay hoac da ngung truoc do\n");
        else if (c == "5") showCost(manager);
        else std::cout << "Lua chon khong hop le\n";
    }
}
