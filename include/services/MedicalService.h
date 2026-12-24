#pragma once
// Lớp trừu tượng: dịch vụ y tế (trọng tâm đa hình)
#include <string>

class MedicalService {
private:
    std::string id_;
    std::string name_;
    double basePrice_;
    bool available_;

public:
    MedicalService(const std::string& id, const std::string& name, double basePrice);
    const std::string& getId() const;
    const std::string& getName() const;
    double getBasePrice() const;
    bool isAvailable() const;
    bool setName(const std::string& name);
    bool setBasePrice(double price);
    void discontinue();
    virtual double calculateCost(int quantity) const = 0;
    virtual std::string getType() const = 0;
    virtual void printInfo() const;
    virtual ~MedicalService() = default;
};
