#include "services/Consultation.h"
#include <iostream>
#include <stdexcept>

Consultation::Consultation(int id, const std::string& name, long long basePrice, long long specialtyFee)
    : MedicalService(id, name, basePrice), specialtyFee(specialtyFee) {
    if (!isValidExtra(specialtyFee)) throw std::invalid_argument("Phu phi chuyen khoa khong hop le");
}

bool Consultation::isValidExtra(long long value) const { return value >= 0 && value <= MAX_MONEY; }
void Consultation::setExtra(long long value) { this->specialtyFee = value; }
long long Consultation::calculateCost() const { return getBasePrice() + specialtyFee; }
std::string Consultation::getType() const { return "Consultation"; }

void Consultation::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | Phu phi chuyen khoa: " << specialtyFee << "\n";
}
