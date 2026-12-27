#include "services/LaboratoryTest.h"
#include <iostream>
#include <stdexcept>

LaboratoryTest::LaboratoryTest(const std::string& id, const std::string& name, long long basePrice, int testCount)
    : MedicalService(id, name, basePrice), testCount(testCount) {
    if (testCount <= 0 || testCount > 1000)
        throw std::invalid_argument("So chi so phai tu 1 den 1000");
}

long long LaboratoryTest::calculateCost(int quantity) const {
    if (quantity <= 0) throw std::invalid_argument("So luong phai lon hon 0");
    return getBasePrice() * testCount * quantity;
}

std::string LaboratoryTest::getType() const { return "LabTest"; }

void LaboratoryTest::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | So chi so: " << testCount << "\n";
}
