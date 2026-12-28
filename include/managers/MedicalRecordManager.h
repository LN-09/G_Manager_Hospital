#pragma once
#include "managers/DoctorManager.h"
#include "managers/PatientManager.h"
#include "managers/ServiceManager.h"
#include "models/MedicalRecord.h"

class BillingManager;

class MedicalRecordManager {
private:
    PatientManager& patients;
    DoctorManager& doctors;
    ServiceManager& services;
    std::vector<MedicalRecord> records;
    int nextId = 1;

    friend class BillingManager;
    MedicalRecord* findRecord(int id);
    bool validReception(int patientId, int doctorId, const std::string& reason) const;

public:
    MedicalRecordManager(PatientManager& patients, DoctorManager& doctors, ServiceManager& services);
    int createRecord(int patientId, int doctorId, const std::string& reason);
    const MedicalRecord* getRecord(int id) const;
    const std::vector<MedicalRecord>& listRecords() const;
    std::vector<const MedicalRecord*> searchRecords(const std::string& keyword) const;

    const Patient* getPatient(int id) const;
    const Doctor* getDoctor(int id) const;
    std::vector<const Doctor*> listActiveDoctors() const;
    std::vector<const MedicalService*> listAvailableServices() const;

    bool updateReception(int id, int patientId, int doctorId, const std::string& reason);
    bool addServiceToRecord(int id, int serviceId, int quantity);
    bool removeServiceFromRecord(int id, int lineNumber);
    bool startExamination(int id);
    bool completeRecord(int id, const std::string& diagnosis);
    bool cancelRecord(int id, BillingManager& billing);
};
