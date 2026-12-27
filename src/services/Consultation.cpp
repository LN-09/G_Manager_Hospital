#include "services/Consultation.h"
#include <iostream>
#include <stdexcept>

Consultation::Consultation(const std::string& id, const std::string& name, long long basePrice, long long specialtyFee)
    : MedicalService(id, name, basePrice), specialtyFee(specialtyFee) {
    if (specialtyFee < 0 || specialtyFee > MAX_MONEY)
        throw std::invalid_argument("Phu phi chuyen khoa phai tu 0 den 1000000000");
}

long long Consultation::calculateCost(int quantity) const {
    if (quantity <= 0) throw std::invalid_argument("So luong phai lon hon 0");
    return (getBasePrice() + specialtyFee) * quantity;
}

std::string Consultation::getType() const { return "Examination"; }

void Consultation::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | Phu phi chuyen khoa: " << specialtyFee << "\n";
}
