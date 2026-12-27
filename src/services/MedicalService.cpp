#include "services/MedicalService.h"
#include <iostream>
#include <stdexcept>

MedicalService::MedicalService(const std::string& id, const std::string& name, long long basePrice)
    : id(id), name(name), basePrice(basePrice), active(true) {
    if (id.find_first_not_of(" \t") == std::string::npos)
        throw std::invalid_argument("Ma dich vu khong duoc rong");
    if (!setName(name)) throw std::invalid_argument("Ten dich vu khong duoc rong");
    if (!setBasePrice(basePrice)) throw std::invalid_argument("Don gia phai tu 1 den 1000000000");
}

const std::string& MedicalService::getId() const { return id; }
const std::string& MedicalService::getName() const { return name; }
long long MedicalService::getBasePrice() const { return basePrice; }
bool MedicalService::isAvailable() const { return active; }

bool MedicalService::setName(const std::string& name) {
    if (name.find_first_not_of(" \t") == std::string::npos) return false;
    this->name = name;
    return true;
}

bool MedicalService::setBasePrice(long long price) {
    if (price <= 0 || price > MAX_MONEY) return false;
    basePrice = price;
    return true;
}

void MedicalService::discontinue() { active = false; }

void MedicalService::printInfo() const {
    std::cout << id << " | " << name << " | " << getType() << " | Don gia: "
              << basePrice << " | "
              << (active ? "Dang cung cap" : "Ngung cung cap");
}
