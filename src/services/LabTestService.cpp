#include "services/LabTestService.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

LabTestService::LabTestService(const std::string& id, const std::string& name, double basePrice, double materialFee)
    : MedicalService(id, name, basePrice), materialFee_(materialFee) {
    if (!std::isfinite(materialFee) || materialFee < 0)
        throw std::invalid_argument("Phi vat tu phai tu 0 tro len");
}

double LabTestService::calculateCost(int quantity) const {
    if (quantity <= 0) throw std::invalid_argument("So luong phai lon hon 0");
    return getBasePrice() * quantity + materialFee_;
}

std::string LabTestService::getType() const { return "LabTest"; }

void LabTestService::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | Phi vat tu: " << materialFee_ << "\n";
}
