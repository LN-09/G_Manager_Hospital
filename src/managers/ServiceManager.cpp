#include "managers/ServiceManager.h"
#include <algorithm>
#include <iostream>
#include <string>

std::string ServiceManager::nextId() const {
    int maxNum = 0;
    for (const auto& s : services_) {
        const std::string& id = s->getId();
        if (id.size() > 2 && id.size() <= 11 && id.compare(0, 2, "DV") == 0 &&
            id.find_first_not_of("0123456789", 2) == std::string::npos) {
            maxNum = std::max(maxNum, std::stoi(id.substr(2)));
        }
    }
    const int next = maxNum + 1;
    return (next < 10 ? "DV0" : "DV") + std::to_string(next);
}

std::vector<const MedicalService*> ServiceManager::listServices() const {
    std::vector<const MedicalService*> result;
    for (const auto& service : services_) result.push_back(service.get());
    return result;
}

bool ServiceManager::add(std::unique_ptr<MedicalService> service) {
    if (!service || findById(service->getId())) return false;
    services_.push_back(std::move(service));
    return true;
}

MedicalService* ServiceManager::findById(const std::string& id) {
    for (const auto& s : services_)
        if (s->getId() == id) return s.get();
    return nullptr;
}

bool ServiceManager::updatePrice(const std::string& id, long long price) {
    MedicalService* s = findById(id);
    return s && s->setBasePrice(price);
}

bool ServiceManager::discontinue(const std::string& id) {
    MedicalService* s = findById(id);
    if (!s || !s->isAvailable()) return false;
    s->discontinue();
    return true;
}

void ServiceManager::printAll() const {
    if (services_.empty()) std::cout << "Chua co dich vu nao\n";
    for (const auto& s : services_) s->printInfo();  // da hinh
}
