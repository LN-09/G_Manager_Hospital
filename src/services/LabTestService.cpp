#include "services/LabTestService.h"
#include <iostream>

LabTestService::LabTestService(const std::string& id, const std::string& name, double basePrice, double materialFee)
    : MedicalService(id, name, basePrice), materialFee_(materialFee) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

double LabTestService::calculateCost(int quantity) const {
    // TODO: basePrice * quantity + materialFee
    return 0.0;
}

std::string LabTestService::getType() const {
    return "LabTest";
}

void LabTestService::printInfo() const {
    // TODO
}
