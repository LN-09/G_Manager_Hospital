#pragma once
// Xét nghiệm: đơn giá x số mẫu + phí vật tư một lần
#include "services/MedicalService.h"

class LabTestService : public MedicalService {
private:
    double materialFee_;

public:
    LabTestService(const std::string& id, const std::string& name, double basePrice, double materialFee);
    double calculateCost(int quantity) const override;
    std::string getType() const override;
    void printInfo() const override;
};
