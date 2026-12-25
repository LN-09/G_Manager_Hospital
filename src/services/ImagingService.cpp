#include "services/ImagingService.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

ImagingService::ImagingService(const std::string& id, const std::string& name, double basePrice, double filmFee)
    : MedicalService(id, name, basePrice), filmFee_(filmFee) {
    if (!std::isfinite(filmFee) || filmFee < 0)
        throw std::invalid_argument("Phi phim moi lan phai tu 0 tro len");
}

double ImagingService::calculateCost(int quantity) const {
    if (quantity <= 0) throw std::invalid_argument("So luong phai lon hon 0");
    return (getBasePrice() + filmFee_) * quantity;
}

std::string ImagingService::getType() const { return "Imaging"; }

void ImagingService::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | Phi phim moi lan: " << filmFee_ << "\n";
}
