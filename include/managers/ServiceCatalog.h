#pragma once
// Danh mục dịch vụ, giữ con trỏ lớp cha (đa hình)
#include <memory>
#include <vector>
#include "services/MedicalService.h"

class ServiceCatalog {
private:
    std::vector<std::unique_ptr<MedicalService>> services_;

public:
    bool add(std::unique_ptr<MedicalService> service);
    MedicalService* findById(const std::string& id);
    bool updatePrice(const std::string& id, double price);
    bool discontinue(const std::string& id);
    void printAll() const;
};
