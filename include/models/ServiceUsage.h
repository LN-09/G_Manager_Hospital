#pragma once
// Một dòng dịch vụ đã dùng; chốt giá tại thời điểm ghi nhận
#include <string>

class ServiceUsage {
private:
    std::string serviceId_;
    std::string serviceName_;
    int quantity_;
    double cost_;

public:
    ServiceUsage(const std::string& serviceId, const std::string& serviceName, int quantity, double cost);
    const std::string& getServiceId() const;
    const std::string& getServiceName() const;
    int getQuantity() const;
    double getCost() const;
};
