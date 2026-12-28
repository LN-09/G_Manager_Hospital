#pragma once
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "services/MedicalService.h"

class ServiceManager {
private:
    std::vector<std::unique_ptr<MedicalService>> services;
    int nextId = 1;

    MedicalService* findMutable(int id);

public:
    // Tu cap ID. Tra ve ID moi, hoac 0 neu het ID.
    // Du lieu sai thi constructor nem exception va nextId khong tang.
    template <class T, class Extra>
    int addService(const std::string& name, long long basePrice, Extra extra) {
        if (nextId == std::numeric_limits<int>::max()) return 0;
        services.push_back(std::make_unique<T>(nextId, name, basePrice, extra));
        return nextId++;
    }

    void listServices() const;
    const MedicalService* findById(int id) const;
    bool updateService(int id, const std::string& name, long long basePrice, long long extra);
    bool deactivateService(int id);
};
