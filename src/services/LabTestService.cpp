#include "services/LabTestService.h"
#include <iostream>
#include <stdexcept>

LabTestService::LabTestService(const std::string& id, const std::string& name, long long basePrice, int testCount)
    : MedicalService(id, name, basePrice), testCount_(testCount) {
    if (testCount <= 0 || testCount > 1000)
        throw std::invalid_argument("So chi so phai tu 1 den 1000");
}

long long LabTestService::calculateCost(int quantity) const {
    if (quantity <= 0) throw std::invalid_argument("So luong phai lon hon 0");
    return getBasePrice() * testCount_ * quantity;
}

std::string LabTestService::getType() const { return "LabTest"; }

void LabTestService::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | So chi so: " << testCount_ << "\n";
}
