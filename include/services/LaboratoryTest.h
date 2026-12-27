#pragma once
// Xét nghiệm: đơn giá x số chỉ số x số lượng
#include "services/MedicalService.h"

class LaboratoryTest : public MedicalService {
private:
    int testCount;

public:
    LaboratoryTest(const std::string& id, const std::string& name, long long basePrice, int testCount);
    long long calculateCost(int quantity) const override;
    std::string getType() const override;
    void printInfo() const override;
};
