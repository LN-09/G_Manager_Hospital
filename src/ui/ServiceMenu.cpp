#include "ui/ServiceMenu.h"
#include <iostream>
#include <stdexcept>
#include "services/ExaminationService.h"
#include "services/ImagingService.h"
#include "services/LabTestService.h"
#include "services/ProcedureService.h"

namespace {

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

// Tra ve -1 neu nhap khong phai la so
long long readInteger(const std::string& prompt) {
    const std::string line = readLine(prompt);
    try {
        std::size_t used = 0;
        const long long value = std::stoll(line, &used);
        return used == line.size() ? value : -1;
    } catch (const std::exception&) {
        return -1;
    }
}

double readDecimal(const std::string& prompt) {
    const std::string line = readLine(prompt);
    try {
        std::size_t used = 0;
        const double value = std::stod(line, &used);
        return used == line.size() ? value : -1;
    } catch (const std::exception&) {
        return -1;
    }
}

void addService(ServiceCatalog& catalog) {
    const std::string type =
        readLine("Loai (1.Kham 2.Xet nghiem 3.Chan doan hinh anh 4.Thu thuat): ");
    if (type != "1" && type != "2" && type != "3" && type != "4") {
        std::cout << "Loai khong hop le\n";
        return;
    }
    const std::string id = catalog.nextId();
    const std::string name = readLine("Ten dich vu: ");
    const long long price = readInteger("Don gia: ");

    long long fee = 0;
    int testCount = 0;
    double complexity = 0;
    if (type == "1") fee = readInteger("Phu phi chuyen khoa (>= 0): ");
    else if (type == "2") {
        const long long n = readInteger("So chi so (1-1000): ");
        if (n >= 1 && n <= 1000) testCount = static_cast<int>(n);
    } else if (type == "3") fee = readInteger("Phu phi ky thuat (>= 0): ");
    else complexity = readDecimal("He so phuc tap (1-10): ");

    // Chi can biet loai luc tao doi tuong; tinh tien thi dung da hinh
    try {
        std::unique_ptr<MedicalService> s;
        if (type == "1") s = std::make_unique<ExaminationService>(id, name, price, fee);
        else if (type == "2") s = std::make_unique<LabTestService>(id, name, price, testCount);
        else if (type == "3") s = std::make_unique<ImagingService>(id, name, price, fee);
        else s = std::make_unique<ProcedureService>(id, name, price, complexity);
        if (catalog.add(std::move(s))) std::cout << "Da them, ma: " << id << "\n";
        else std::cout << "Trung ma dich vu\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "Loi: " << e.what() << "\n";
    }
}

void updateService(ServiceCatalog& catalog) {
    MedicalService* s = catalog.findById(readLine("Ma dich vu: "));
    if (!s) {
        std::cout << "Khong tim thay\n";
        return;
    }
    const std::string name = readLine("Ten moi (Enter de giu nguyen): ");
    if (!name.empty() && !s->setName(name)) std::cout << "Ten khong hop le\n";
    if (!readLine("Doi don gia? (y/n): ").compare("y")) {
        if (!s->setBasePrice(readInteger("Don gia moi: "))) std::cout << "Don gia khong hop le\n";
    }
    s->printInfo();
}

void calculate(ServiceCatalog& catalog) {
    const MedicalService* s = catalog.findById(readLine("Ma dich vu: "));
    if (!s || !s->isAvailable()) {
        std::cout << "Khong tim thay hoac da ngung cung cap\n";
        return;
    }
    const long long q = readInteger("So luong: ");
    if (q < 1 || q > 1000) {
        std::cout << "So luong phai la so nguyen tu 1 den 1000\n";
        return;
    }
    std::cout << "Chi phi: " << s->calculateCost(static_cast<int>(q)) << " VND\n";
}

}  // namespace

void serviceMenu(ServiceCatalog& catalog) {
    while (std::cin) {
        const std::string c = readLine(
            "\n--- DICH VU Y TE ---\n1. Them\n2. Xem danh sach\n3. Cap nhat\n"
            "4. Ngung cung cap\n5. Tinh chi phi\n0. Quay lai\nChon: ");
        if (c == "0" || !std::cin) return;
        if (c == "1") addService(catalog);
        else if (c == "2") catalog.printAll();
        else if (c == "3") updateService(catalog);
        else if (c == "4")
            std::cout << (catalog.discontinue(readLine("Ma dich vu: "))
                              ? "Da ngung cung cap\n"
                              : "Khong tim thay hoac da ngung truoc do\n");
        else if (c == "5") calculate(catalog);
        else std::cout << "Lua chon khong hop le\n";
    }
}
