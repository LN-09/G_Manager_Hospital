#pragma once
// Chẩn đoán hình ảnh: đơn giá x số lần + phí phim mỗi lần
#include "services/MedicalService.h"

class ImagingService : public MedicalService {
private:
    double filmFee_;

public:
    ImagingService(const std::string& id, const std::string& name, double basePrice, double filmFee);
    double calculateCost(int quantity) const override;
    std::string getType() const override;
    void printInfo() const override;
};
