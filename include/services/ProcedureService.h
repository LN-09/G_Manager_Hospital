#pragma once
// Thủ thuật: đơn giá x số lần x hệ số độ phức tạp
#include "services/MedicalService.h"

class ProcedureService : public MedicalService {
private:
    double complexity_;

public:
    ProcedureService(const int id, const std::string& name, long long basePrice, double complexity);
    long long calculateCost(int quantity) const ;
    std::string getType() const override;
    void printInfo() const override;
};
