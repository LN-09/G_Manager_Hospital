#include "models/MedicalRecord.h"
#include <iostream>

MedicalRecord::MedicalRecord(const std::string& id, const std::string& patientId, const std::string& doctorId, const std::string& reason)
    : id_(id), patientId_(patientId), doctorId_(doctorId), reason_(reason), status_(RecordStatus::Open) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

const std::string& MedicalRecord::getId() const {
    return id_;
}

const std::string& MedicalRecord::getPatientId() const {
    return patientId_;
}

const std::string& MedicalRecord::getDoctorId() const {
    return doctorId_;
}

RecordStatus MedicalRecord::getStatus() const {
    return status_;
}

const std::vector<ServiceUsage>& MedicalRecord::getUsages() const {
    return usages_;
}

bool MedicalRecord::setDiagnosis(const std::string& diagnosis) {
    // TODO
    return false;
}

bool MedicalRecord::addService(const MedicalService& service, int quantity) {
    // TODO
    return false;
}

bool MedicalRecord::removeService(const std::string& serviceId) {
    // TODO
    return false;
}

double MedicalRecord::calculateTotal() const {
    // TODO
    return 0.0;
}

bool MedicalRecord::complete() {
    // TODO
    return false;
}

bool MedicalRecord::cancel() {
    // TODO
    return false;
}

bool MedicalRecord::markPaid() {
    // TODO
    return false;
}

void MedicalRecord::printDetail() const {
    // TODO
}
