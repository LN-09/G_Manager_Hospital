#include "models/Invoice.h"
#include <stdexcept>

Invoice::Invoice(int id, int medicalRecordId, const std::string& createdAt, long long totalAmount)
    : id(id), medicalRecordId(medicalRecordId), createdAt(createdAt), totalAmount(totalAmount) {
    if (id <= 0 || medicalRecordId <= 0 || createdAt.find_first_not_of(" \t\r\n") == std::string::npos ||
        totalAmount <= 0) {
        throw std::invalid_argument("Thong tin hoa don khong hop le");
    }
}

int Invoice::getId() const { return id; }
int Invoice::getMedicalRecordId() const { return medicalRecordId; }
const std::string& Invoice::getCreatedAt() const { return createdAt; }
long long Invoice::getTotalAmount() const { return totalAmount; }
const std::string& Invoice::getPaidAt() const { return paidAt; }
InvoiceStatus Invoice::getStatus() const { return status; }
bool Invoice::isPaid() const { return status == InvoiceStatus::PAID; }

void Invoice::markPaid(const std::string& time) {
    paidAt = time;
    status = InvoiceStatus::PAID;
}

void Invoice::cancel() {
    status = InvoiceStatus::CANCELLED;
}
