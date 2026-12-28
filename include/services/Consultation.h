#pragma once
#include "services/MedicalService.h"

class Consultation : public MedicalService {
private:
    long long specialtyFee;

protected:
    bool isValidExtra(long long value) const;
    void setExtra(long long value);

public:
    Consultation(int id, const std::string& name, long long basePrice, long long specialtyFee);
    long long calculateCost() const;
    std::string getType() const override;
    void printInfo() const override;
};
