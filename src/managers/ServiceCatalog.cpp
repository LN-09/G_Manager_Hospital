#include "managers/ServiceCatalog.h"
#include <iostream>

bool ServiceCatalog::add(std::unique_ptr<MedicalService> service) {
    // TODO
    return false;
}

MedicalService* ServiceCatalog::findById(const std::string& id) {
    // TODO
    return nullptr;
}

bool ServiceCatalog::updatePrice(const std::string& id, double price) {
    // TODO
    return false;
}

bool ServiceCatalog::discontinue(const std::string& id) {
    // TODO
    return false;
}

void ServiceCatalog::printAll() const {
    // TODO
}
