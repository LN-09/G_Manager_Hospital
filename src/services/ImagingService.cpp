#include "services/ImagingService.h"
#include <iostream>
#include <stdexcept>

ImagingService::ImagingService(int id, const std::string& name, long long basePrice, long long technicalFee)
    : MedicalService(id, name, basePrice), technicalFee(technicalFee) {
    if (!isValidExtra(technicalFee)) throw std::invalid_argument("Phu phi ky thuat khong hop le");
}

bool ImagingService::isValidExtra(long long value) const { return value >= 0 && value <= MAX_MONEY; }
void ImagingService::setExtra(long long value) { this->technicalFee = value; }
long long ImagingService::calculateCost() const { return getBasePrice() + technicalFee; }
std::string ImagingService::getType() const { return "ImagingService"; }

void ImagingService::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | Phu phi ky thuat: " << technicalFee << "\n";
}
