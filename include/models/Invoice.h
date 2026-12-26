#pragma once
#include <ctime>

enum class InvoiceStatus {
    PENDING, PAID, CANCELED
};

class Invoice {
private:
    const int id;
    int medicalRecordId;
    std::tm createdAt{};
    long long totalAmout;
    std::tm paidAt{};
    InvoiceStatus status =InvoiceStatus::PENDING;

public:
    bool isPaid() const;
  
};
