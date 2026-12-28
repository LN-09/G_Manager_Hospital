#pragma once
#include "services/MedicalService.h"

class LaboratoryTest : public MedicalService {
private:
    int testCount;

protected:
    bool isValidExtra(long long value) const;
    void setExtra(long long value) ;

public:
    LaboratoryTest(int id, const std::string& name, long long basePrice, int testCount);
    long long calculateCost() const;
    std::string getType() const override;
    void printInfo() const override;
};
