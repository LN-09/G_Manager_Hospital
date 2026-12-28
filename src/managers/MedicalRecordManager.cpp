#include "managers/MedicalRecordManager.h"
#include "managers/BillingManager.h"
#include "managers/ClinicTime.h"
#include <limits>

MedicalRecordManager::MedicalRecordManager(PatientManager& patients, DoctorManager& doctors,
                                           ServiceManager& services)
    : patients(patients), doctors(doctors), services(services) {}

const Patient* MedicalRecordManager::getPatient(int id) const {
    return patients.findById(id);
}

const Doctor* MedicalRecordManager::getDoctor(int id) const {
    return doctors.findById(id);
}

std::vector<const Doctor*> MedicalRecordManager::listActiveDoctors() const {
    std::vector<const Doctor*> result;
    for (const Doctor& doctor : doctors.getAll()) {
        if (doctor.getId() > 0 && doctor.isActive()) result.push_back(&doctor);
    }
    return result;
}

std::vector<const MedicalService*> MedicalRecordManager::listAvailableServices() const {
    std::vector<const MedicalService*> result;
    for (const MedicalService* service : services.listServices()) {
        if (service->isAvailable()) result.push_back(service);
    }
    return result;
}

bool MedicalRecordManager::validReception(int patientId, int doctorId, const std::string& reason) const {
    const Doctor* doctor = getDoctor(doctorId);
    return patientId > 0 && getPatient(patientId) && doctorId > 0 && doctor && doctor->isActive() &&
           reason.find_first_not_of(" \t\r\n") != std::string::npos;
}

int MedicalRecordManager::createRecord(int patientId, int doctorId, const std::string& reason) {
    if (nextId == std::numeric_limits<int>::max() || !validReception(patientId, doctorId, reason)) {
        return 0;
    }
    const std::string createdAt = currentDateTime();
    if (createdAt.empty()) return 0;
    records.emplace_back(nextId, patientId, doctorId, createdAt, reason);
    return nextId++;
}

MedicalRecord* MedicalRecordManager::findRecord(int id) {
    for (MedicalRecord& record : records) {
        if (record.getId() == id) return &record;
    }
    return nullptr;
}

const MedicalRecord* MedicalRecordManager::getRecord(int id) const {
    for (const MedicalRecord& record : records) {
        if (record.getId() == id) return &record;
    }
    return nullptr;
}

const std::vector<MedicalRecord>& MedicalRecordManager::listRecords() const {
    return records;
}

std::vector<const MedicalRecord*> MedicalRecordManager::searchRecords(const std::string& keyword) const {
    std::vector<const MedicalRecord*> result;
    if (keyword.empty()) return result;
    for (const MedicalRecord& record : records) {
        const Patient* patient = getPatient(record.getPatientId());
        const Doctor* doctor = getDoctor(record.getDoctorId());
        if (std::to_string(record.getId()) == keyword ||
            (patient && patient->getFullName().find(keyword) != std::string::npos) ||
            (doctor && doctor->getName().find(keyword) != std::string::npos) ||
            record.getReason().find(keyword) != std::string::npos) {
            result.push_back(&record);
        }
    }
    return result;
}

bool MedicalRecordManager::updateReception(int id, int patientId, int doctorId, const std::string& reason) {
    MedicalRecord* record = findRecord(id);
    return record && validReception(patientId, doctorId, reason) &&
           record->updateReception(patientId, doctorId, reason);
}

bool MedicalRecordManager::addServiceToRecord(int id, int serviceId, int quantity) {
    MedicalRecord* record = findRecord(id);
    if (!record || serviceId <= 0) return false;

    // D?ng m? s? trong phi?u, gi? quy ??c DV01, DV02... c?a danh m?c.
    const std::string code = (serviceId < 10 ? "DV0" : "DV") + std::to_string(serviceId);
    const MedicalService* service = services.findById(code);
    return service && record->addService(serviceId, *service, quantity);
}

bool MedicalRecordManager::removeServiceFromRecord(int id, int lineNumber) {
    MedicalRecord* record = findRecord(id);
    return record && record->removeService(lineNumber);
}

bool MedicalRecordManager::startExamination(int id) {
    MedicalRecord* record = findRecord(id);
    return record && record->startExamination();
}

bool MedicalRecordManager::completeRecord(int id, const std::string& diagnosis) {
    MedicalRecord* record = findRecord(id);
    return record && record->completeExamination(diagnosis);
}

bool MedicalRecordManager::cancelRecord(int id, BillingManager& billing) {
    MedicalRecord* record = findRecord(id);
    if (!record || billing.getRecord(id) != record) return false;
    if (record->getStatus() == RecordStatus::REGISTERED) return record->cancel();

    const Invoice* invoice = billing.getInvoiceForRecord(id);
    return invoice && billing.cancelInvoiceAndRecord(invoice->getId());
}
