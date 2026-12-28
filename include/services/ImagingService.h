#pragma once
#include "services/MedicalService.h"

class ImagingService : public MedicalService {
private:
    long long technicalFee;

protected:
    bool isValidExtra(long long value) const ;
    void setExtra(long long value) ;

public:
    ImagingService(int id, const std::string& name, long long basePrice, long long technicalFee);
    long long calculateCost() const ;
    std::string getType() const override;
    void printInfo() const override;
};
