#pragma once
#include <string>

class ServiceItem {
private:
    int serviceId;
    std::string serviceName;
    long long unitCost;
    int quantity;

public:
    ServiceItem(int serviceId, const std::string& serviceName, long long unitCost, int quantity);
    int getServiceId() const;
    const std::string& getServiceName() const;
    long long getUnitCost() const;
    int getQuantity() const;
    long long calculateSubtotal() const;
};
