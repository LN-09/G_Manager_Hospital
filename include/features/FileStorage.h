#pragma once
// Mở rộng: đọc/lưu CSV
#include <string>
#include "managers/PatientManager.h"

class FileStorage {
public:
    bool savePatients(const PatientManager& manager, const std::string& path) const;
    bool loadPatients(PatientManager& manager, const std::string& path) const;
};
