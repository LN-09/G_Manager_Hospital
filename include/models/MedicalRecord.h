#pragma once
// Phiếu khám: chứa danh sách ServiceUsage (Composition)
#include <string>
#include <vector>
#include "models/ServiceUsage.h"
#include "services/MedicalService.h"

// Open -> Completed -> Paid; chỉ hủy được khi chưa thanh toán
enum class RecordStatus { Open, Completed, Paid, Cancelled };

class MedicalRecord {
private:
    std::string id_;
    std::string patientId_;
    std::string doctorId_;
    std::string reason_;
    std::string diagnosis_;
    std::vector<ServiceUsage> usages_;
    RecordStatus status_;

public:
    MedicalRecord(const std::string& id, const std::string& patientId, const std::string& doctorId, const std::string& reason);
    const std::string& getId() const;
    const std::string& getPatientId() const;
    const std::string& getDoctorId() const;
    RecordStatus getStatus() const;
    const std::vector<ServiceUsage>& getUsages() const;
    bool setDiagnosis(const std::string& diagnosis);
    bool addService(const MedicalService& service, int quantity);
    bool removeService(const std::string& serviceId);
    double calculateTotal() const;
    bool complete();
    bool cancel();
    bool markPaid();
    void printDetail() const;
};
