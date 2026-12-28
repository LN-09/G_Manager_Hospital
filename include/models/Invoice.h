#pragma once
#include <string>

enum class InvoiceStatus {
    PENDING,
    PAID,
    CANCELLED
};

class Invoice {
private:
    int id;
    int medicalRecordId;
    std::string createdAt;
    long long totalAmount;
    std::string paidAt;
    InvoiceStatus status = InvoiceStatus::PENDING;

    friend class BillingManager;
    void markPaid(const std::string& time);
    void cancel();

public:
    Invoice(int id, int medicalRecordId, const std::string& createdAt, long long totalAmount);
    int getId() const;
    int getMedicalRecordId() const;
    const std::string& getCreatedAt() const;
    long long getTotalAmount() const;
    const std::string& getPaidAt() const;
    InvoiceStatus getStatus() const;
    bool isPaid() const;
};
