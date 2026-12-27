#include "models/ServiceItem.h"
#include <iostream>

ServiceItem::ServiceItem(const std::string& serviceId, const std::string& serviceName, int quantity, double cost)
    : serviceId(serviceId), serviceName(serviceName), quantity(quantity), unitCost(cost) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

const std::string& ServiceItem::getServiceId() const {
    return serviceId;
}

const std::string& ServiceItem::getServiceName() const {
    return serviceName;
}

int ServiceItem::getQuantity() const {
    return quantity;
}

double ServiceItem::getCost() const {
    return unitCost;
}
