#include "models/ServiceUsage.h"
#include <iostream>

ServiceUsage::ServiceUsage(const std::string& serviceId, const std::string& serviceName, int quantity, double cost)
    : serviceId_(serviceId), serviceName_(serviceName), quantity_(quantity), cost_(cost) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

const std::string& ServiceUsage::getServiceId() const {
    return serviceId_;
}

const std::string& ServiceUsage::getServiceName() const {
    return serviceName_;
}

int ServiceUsage::getQuantity() const {
    return quantity_;
}

double ServiceUsage::getCost() const {
    return cost_;
}
