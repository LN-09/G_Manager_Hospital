#include "services/LaboratoryTest.h"
#include <iostream>
#include <stdexcept>

LaboratoryTest::LaboratoryTest(int id, const std::string& name, long long basePrice, int testCount)
    : MedicalService(id, name, basePrice), testCount(testCount) {
    if (!isValidExtra(testCount)) throw std::invalid_argument("So chi so khong hop le");
}

bool LaboratoryTest::isValidExtra(long long value) const { return value > 0 && value <= 100; }
void LaboratoryTest::setExtra(long long value) { this->testCount = static_cast<int>(value); }
long long LaboratoryTest::calculateCost() const { return getBasePrice() * testCount; }
std::string LaboratoryTest::getType() const { return "LaboratoryTest"; }

void LaboratoryTest::printInfo() const {
    MedicalService::printInfo();
    std::cout << " | So chi so: " << testCount << "\n";
}
