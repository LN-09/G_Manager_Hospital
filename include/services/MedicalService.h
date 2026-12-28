#pragma once
#include <string>

// Lop cha truu tuong cua moi dich vu y te
class MedicalService {
private:
    int id;
    std::string name;
    long long basePrice;
    bool active;

protected:
    virtual bool isValidExtra(long long value) const = 0;
    virtual void setExtra(long long value) = 0;

public:
    static constexpr long long MAX_MONEY = 1000000000LL;

    MedicalService(int id, const std::string& name, long long basePrice);
    virtual ~MedicalService() = default;

    int getId() const;
    const std::string& getName() const;
    long long getBasePrice() const;
    bool isActive() const;
    void setActive(bool active);
    bool updateInformation(const std::string& name, long long basePrice, long long extra);

    virtual long long calculateCost() const = 0;
    virtual std::string getType() const = 0;
    virtual void printInfo() const;
};
