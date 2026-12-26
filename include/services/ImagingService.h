#pragma once
// Chẩn đoán hình ảnh: đơn giá x số lần + phụ phí kỹ thuật
#include "services/MedicalService.h"

class ImagingService : public MedicalService {
private:
    long long technicalFee_;

public:
    ImagingService(const std::string& id, const std::string& name, long long basePrice, long long technicalFee);
    long long calculateCost(int quantity) const override;
    std::string getType() const override;
    void printInfo() const override;
};
