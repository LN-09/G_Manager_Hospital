#pragma once
// Khám bệnh: đơn giá x số lượng + phụ phí chuyên khoa
#include "services/MedicalService.h"

class ExaminationService : public MedicalService {
private:
    long long specialtyFee_;

public:
    ExaminationService(const std::string& id, const std::string& name, long long basePrice, long long specialtyFee);
    long long calculateCost(int quantity) const override;
    std::string getType() const override;
    void printInfo() const override;
};
