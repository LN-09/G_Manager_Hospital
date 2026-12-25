#include "services/ExaminationService.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

ExaminationService::ExaminationService(const std::string& id, const std::string& name, double basePrice, double expertFee)
    : MedicalService(id, name, basePrice), expertFee_(expertFee) {
    if (!std::isfinite(expertFee) || expertFee < 0)
        throw std::invalid_argument("Phu phi chuyen gia phai tu 0 tro len");
}

double ExaminationService::calculateCost(int quantity) const {
    if (quantity <= 0) throw std::invalid_argument("So luong phai lon hon 0");
    return (getBasePrice() + expertFee_) * quantity;
}

std::string ExaminationService::getType() const { return "Examination"; }

void ExaminationService::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | Phu phi chuyen gia: " << expertFee_ << "\n";
}
