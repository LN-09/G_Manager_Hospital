#include "services/ExaminationService.h"
#include <iostream>

ExaminationService::ExaminationService(const std::string& id, const std::string& name, double basePrice, double expertFee)
    : MedicalService(id, name, basePrice), expertFee_(expertFee) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

double ExaminationService::calculateCost(int quantity) const {
    // TODO: (basePrice + expertFee) * quantity
    return 0.0;
}

std::string ExaminationService::getType() const {
    return "Examination";
}

void ExaminationService::printInfo() const {
    // TODO
}
