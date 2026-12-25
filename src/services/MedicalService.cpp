#include "services/MedicalService.h"
#include <iostream>
#include <stdexcept>

MedicalService::MedicalService(const std::string& id, const std::string& name, long long basePrice)
    : id_(id), name_(name), basePrice_(basePrice), active_(true) {
    if (id.find_first_not_of(" \t") == std::string::npos)
        throw std::invalid_argument("Ma dich vu khong duoc rong");
    if (!setName(name)) throw std::invalid_argument("Ten dich vu khong duoc rong");
    if (!setBasePrice(basePrice)) throw std::invalid_argument("Don gia phai tu 1 den 1000000000");
}

const std::string& MedicalService::getId() const { return id_; }
const std::string& MedicalService::getName() const { return name_; }
long long MedicalService::getBasePrice() const { return basePrice_; }
bool MedicalService::isAvailable() const { return active_; }

bool MedicalService::setName(const std::string& name) {
    if (name.find_first_not_of(" \t") == std::string::npos) return false;
    name_ = name;
    return true;
}

bool MedicalService::setBasePrice(long long price) {
    if (price <= 0 || price > MAX_MONEY) return false;
    basePrice_ = price;
    return true;
}

void MedicalService::discontinue() { active_ = false; }

void MedicalService::printInfo() const {
    std::cout << id_ << " | " << name_ << " | " << getType() << " | Don gia: "
              << basePrice_ << " | "
              << (active_ ? "Dang cung cap" : "Ngung cung cap");
}
