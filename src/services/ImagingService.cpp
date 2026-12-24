#include "services/ImagingService.h"
#include <iostream>

ImagingService::ImagingService(const std::string& id, const std::string& name, double basePrice, double filmFee)
    : MedicalService(id, name, basePrice), filmFee_(filmFee) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

double ImagingService::calculateCost(int quantity) const {
    // TODO: (basePrice + filmFee) * quantity
    return 0.0;
}

std::string ImagingService::getType() const {
    return "Imaging";
}

void ImagingService::printInfo() const {
    // TODO
}
