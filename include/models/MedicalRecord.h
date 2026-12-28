#pragma once
#include <string>
#include <vector>
#include "models/ServiceItem.h"

class MedicalService;

enum class RecordStatus {
    REGISTERED,
    PENDING_PAYMENT,
    PAID_WAITING,
    EXAMINING,
    COMPLETED,
    CANCELLED
};

class MedicalRecord {
private:
    int id;
    int patientId;
    int doctorId;
    std::string createdAt;
    std::string reason;
    std::string diagnosis;
    RecordStatus status = RecordStatus::REGISTERED;
    std::vector<ServiceItem> items;

    // Ch? BillingManager ???c chuy?n tr?ng th?i khi h?a ??n thay ??i.
    friend class BillingManager;
    void markPendingPayment();
    void markPaid();
    void cancelPendingPayment();

public:
    MedicalRecord(int id, int patientId, int doctorId, const std::string& createdAt,
                  const std::string& reason);
    int getId() const;
    int getPatientId() const;
    int getDoctorId() const;
    const std::string& getCreatedAt() const;
    const std::string& getReason() const;
    const std::string& getDiagnosis() const;
    RecordStatus getStatus() const;
    const std::vector<ServiceItem>& getItems() const;

    bool updateReception(int patientId, int doctorId, const std::string& reason);
    bool addService(int serviceId, const MedicalService& service, int quantity);
    bool removeService(int lineNumber);
    long long calculateTotal() const;
    bool startExamination();
    bool completeExamination(const std::string& diagnosis);
    bool cancel();
};
