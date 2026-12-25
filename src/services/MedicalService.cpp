#include "services/MedicalService.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

MedicalService::MedicalService(const std::string& id, const std::string& name, double basePrice)
    : id_(id), name_(name), basePrice_(basePrice), available_(true) {
    if (id.find_first_not_of(" \t") == std::string::npos)
        throw std::invalid_argument("Ma dich vu khong duoc rong");
    if (!setName(name)) throw std::invalid_argument("Ten dich vu khong duoc rong");
    if (!setBasePrice(basePrice)) throw std::invalid_argument("Don gia phai lon hon 0");
}

const std::string& MedicalService::getId() const { return id_; }
const std::string& MedicalService::getName() const { return name_; }
double MedicalService::getBasePrice() const { return basePrice_; }
bool MedicalService::isAvailable() const { return available_; }

bool MedicalService::setName(const std::string& name) {
    if (name.find_first_not_of(" \t") == std::string::npos) return false;
    name_ = name;
    return true;
}

bool MedicalService::setBasePrice(double price) {
    if (!std::isfinite(price) || price <= 0) return false;
    basePrice_ = price;
    return true;
}

void MedicalService::discontinue() { available_ = false; }

void MedicalService::printInfo() const {
    std::cout << id_ << " | " << name_ << " | " << getType() << " | Don gia: "
              << std::fixed << std::setprecision(0) << basePrice_ << " | "
              << (available_ ? "Dang cung cap" : "Ngung cung cap");
}
