#pragma once
// Tiếp nhận và quản lý phiếu khám
#include <vector>
#include "managers/PatientManager.h"
#include "managers/DoctorManager.h"
#include "managers/ServiceCatalog.h"
#include "models/MedicalRecord.h"

class RecordManager {
private:
    PatientManager& patients_;
    DoctorManager& doctors_;
    ServiceCatalog& services_;
    std::vector<MedicalRecord> records_;

public:
    RecordManager(PatientManager& patients, DoctorManager& doctors, ServiceCatalog& services);
    bool create(const std::string& id, const std::string& patientId, const std::string& doctorId, const std::string& reason);
    MedicalRecord* findById(const std::string& id);
    bool addService(const std::string& recordId, const std::string& serviceId, int quantity);
    const std::vector<MedicalRecord>& getAll() const;
};
