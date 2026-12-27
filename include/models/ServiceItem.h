#pragma once
// Một dòng dịch vụ đã dùng; chốt giá tại thời điểm ghi nhận
#include <string>

class ServiceItem {
private:
    std::string serviceId;
    std::string serviceName;
    int quantity;
    double unitCost;

public:
    ServiceItem(const std::string& serviceId, const std::string& serviceName, int quantity, double cost);
    const std::string& getServiceId() const;
    const std::string& getServiceName() const;
    int getQuantity() const;
    double getCost() const;
};
