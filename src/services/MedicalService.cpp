#include "services/MedicalService.h"
#include <iostream>
#include <stdexcept>

namespace {
bool isBlank(const std::string& s) { return s.find_first_not_of(" \t") == std::string::npos; }
bool isValidPrice(long long p) { return p > 0 && p <= MedicalService::MAX_MONEY; }
}

MedicalService::MedicalService(int id, const std::string& name, long long basePrice)
    : id(id), name(name), basePrice(basePrice), active(true) {
    if (id <= 0) throw std::invalid_argument("ID phai la so nguyen duong");
    if (isBlank(name)) throw std::invalid_argument("Ten dich vu khong duoc rong");
    if (!isValidPrice(basePrice)) throw std::invalid_argument("Don gia khong hop le");
}

int MedicalService::getId() const { return id; }
const std::string& MedicalService::getName() const { return name; }
long long MedicalService::getBasePrice() const { return basePrice; }
bool MedicalService::isActive() const { return active; }
void MedicalService::setActive(bool active) { this->active = active; }

bool MedicalService::updateInformation(const std::string& name, long long basePrice, long long extra) {
    // Kiem tra het roi moi gan, tranh cap nhat do dang
    if (isBlank(name) || !isValidPrice(basePrice) || !isValidExtra(extra)) return false;
    this->name = name;
    this->basePrice = basePrice;
    setExtra(extra);
    return true;
}

void MedicalService::printInfo() const {
    std::cout << id << " | " << name << " | " << getType() << " | Gia co ban: " << basePrice
              << " | Thanh tien: " << calculateCost() << " | "
              << (active ? "Dang cung cap" : "Ngung cung cap");
}
