// #pragma once
// #include <memory>
// #include <string>
// #include <vector>
// #include "services/MedicalService.h"

// class ServiceManager {
// private:
//     std::vector<std::unique_ptr<MedicalService>> services_;

// public:
//     bool add(std::unique_ptr<MedicalService> service);
//     MedicalService* findById(const std::string& id);
//     bool updatePrice(const std::string& id, long long price);
//     bool discontinue(const std::string& id);
//     void printAll() const;
// };
#pragma once
#include <memory>
#include <string>
#include <vector>
#include "services/MedicalService.h"

class ServiceManager {
private:
    std::vector<std::unique_ptr<MedicalService>> services_;

public:
    std::string nextId() const;
    std::vector<const MedicalService*> listServices() const;
    bool add(std::unique_ptr<MedicalService> service);
    MedicalService* findById(const std::string& id);
    bool updatePrice(const std::string& id, long long price);
    bool discontinue(const std::string& id);
    void printAll() const;
};
