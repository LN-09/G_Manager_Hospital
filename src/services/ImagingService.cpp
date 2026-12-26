#include "services/ImagingService.h"
#include <iostream>
#include <stdexcept>

ImagingService::ImagingService(const std::string& id, const std::string& name, long long basePrice, long long technicalFee)
    : MedicalService(id, name, basePrice), technicalFee_(technicalFee) {
    if (technicalFee < 0 || technicalFee > MAX_MONEY)
        throw std::invalid_argument("Phu phi ky thuat phai tu 0 den 1000000000");
}

long long ImagingService::calculateCost(int quantity) const {
    if (quantity <= 0) throw std::invalid_argument("So luong phai lon hon 0");
    return (getBasePrice() + technicalFee_) * quantity;
}

std::string ImagingService::getType() const { return "Imaging"; }

void ImagingService::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | Phu phi ky thuat: " << technicalFee_ << "\n";
}
