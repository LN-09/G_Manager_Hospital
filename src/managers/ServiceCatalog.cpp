#include "managers/ServiceCatalog.h"
#include <iostream>

bool ServiceCatalog::add(std::unique_ptr<MedicalService> service) {
    if (!service || findById(service->getId())) return false;
    services_.push_back(std::move(service));
    return true;
}

MedicalService* ServiceCatalog::findById(const std::string& id) {
    for (const auto& s : services_)
        if (s->getId() == id) return s.get();
    return nullptr;
}

bool ServiceCatalog::updatePrice(const std::string& id, long long price) {
    MedicalService* s = findById(id);
    return s && s->setBasePrice(price);
}

bool ServiceCatalog::discontinue(const std::string& id) {
    MedicalService* s = findById(id);
    if (!s || !s->isAvailable()) return false;
    s->discontinue();
    return true;
}

void ServiceCatalog::printAll() const {
    if (services_.empty()) std::cout << "Chua co dich vu nao\n";
    for (const auto& s : services_) s->printInfo();  // da hinh
}
