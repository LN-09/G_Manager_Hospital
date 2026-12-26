#pragma once
// Lớp trừu tượng: dịch vụ y tế (trọng tâm đa hình)
#include <string>

class MedicalService {
private:
    std::string id_;
    std::string name_;
    long long basePrice_;
    bool active_;

public:
    static constexpr long long MAX_MONEY = 1000000000LL;

    MedicalService(const std::string& id, const std::string& name, long long basePrice);
    const std::string& getId() const;
    const std::string& getName() const;
    long long getBasePrice() const;
    bool isAvailable() const;
    bool setName(const std::string& name);
    bool setBasePrice(long long price);
    void discontinue();
    virtual long long calculateCost(int quantity) const = 0;
    virtual std::string getType() const = 0;
    virtual void printInfo() const;
    virtual ~MedicalService() = default;
};
