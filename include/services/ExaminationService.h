#pragma once
// Khám bệnh: đơn giá x số lượng + phụ phí chuyên gia
#include "services/MedicalService.h"

class ExaminationService : public MedicalService {
private:
    double expertFee_;

public:
    ExaminationService(const std::string& id, const std::string& name, double basePrice, double expertFee);
    double calculateCost(int quantity) const override;
    std::string getType() const override;
    void printInfo() const override;
};
