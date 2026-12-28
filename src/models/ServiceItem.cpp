#include "models/ServiceItem.h"
#include <limits>
#include <stdexcept>

ServiceItem::ServiceItem(int serviceId, const std::string& serviceName, long long unitCost, int quantity)
    : serviceId(serviceId), serviceName(serviceName), unitCost(unitCost), quantity(quantity) {
    if (serviceId <= 0 || serviceName.find_first_not_of(" \t\r\n") == std::string::npos ||
        unitCost <= 0 || quantity <= 0 || quantity > 1000 ||
        unitCost > std::numeric_limits<long long>::max() / quantity) {
        throw std::invalid_argument("Chi tiet dich vu khong hop le");
    }
}

int ServiceItem::getServiceId() const { return serviceId; }
const std::string& ServiceItem::getServiceName() const { return serviceName; }
long long ServiceItem::getUnitCost() const { return unitCost; }
int ServiceItem::getQuantity() const { return quantity; }

long long ServiceItem::calculateSubtotal() const {
    return unitCost * quantity;
}
