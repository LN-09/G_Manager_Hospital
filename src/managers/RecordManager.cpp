#include "managers/RecordManager.h"
#include <iostream>

RecordManager::RecordManager(PatientManager& patients, DoctorManager& doctors, ServiceCatalog& services)
    : patients_(patients), doctors_(doctors), services_(services) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

bool RecordManager::create(const std::string& id, const std::string& patientId, const std::string& doctorId, const std::string& reason) {
    // TODO
    return false;
}

MedicalRecord* RecordManager::findById(const std::string& id) {
    // TODO
    return nullptr;
}

bool RecordManager::addService(const std::string& recordId, const std::string& serviceId, int quantity) {
    // TODO
    return false;
}

const std::vector<MedicalRecord>& RecordManager::getAll() const {
    return records_;
}
