#include "managers/ServiceManager.h"
#include <iostream>

MedicalService* ServiceManager::findMutable(int id) {
    for (const auto& s : services)
        if (s->getId() == id) return s.get();
    return nullptr;
}

const MedicalService* ServiceManager::findById(int id) const {
    for (const auto& s : services)
        if (s->getId() == id) return s.get();
    return nullptr;
}

void ServiceManager::listServices() const {
    if (services.empty()) std::cout << "Chua co dich vu nao\n";
    for (const auto& s : services) s->printInfo();  // da hinh
}

bool ServiceManager::updateService(int id, const std::string& name, long long basePrice,
                                   long long extra) {
    MedicalService* s = findMutable(id);
    return s && s->updateInformation(name, basePrice, extra);
}

bool ServiceManager::deactivateService(int id) {
    MedicalService* s = findMutable(id);
    if (!s || !s->isActive()) return false;
    s->setActive(false);
    return true;
}
