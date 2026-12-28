#include "models/MedicalRecord.h"
#include "services/MedicalService.h"
#include <limits>
#include <stdexcept>

namespace {
bool isBlank(const std::string& text) {
    return text.find_first_not_of(" \t\r\n") == std::string::npos;
}
}

MedicalRecord::MedicalRecord(int id, int patientId, int doctorId, const std::string& createdAt,
                             const std::string& reason)
    : id(id), patientId(patientId), doctorId(doctorId), createdAt(createdAt), reason(reason) {
    if (id <= 0 || patientId <= 0 || doctorId <= 0 || isBlank(createdAt) || isBlank(reason)) {
        throw std::invalid_argument("Thong tin phieu kham khong hop le");
    }
}

int MedicalRecord::getId() const { return id; }
int MedicalRecord::getPatientId() const { return patientId; }
int MedicalRecord::getDoctorId() const { return doctorId; }
const std::string& MedicalRecord::getCreatedAt() const { return createdAt; }
const std::string& MedicalRecord::getReason() const { return reason; }
const std::string& MedicalRecord::getDiagnosis() const { return diagnosis; }
RecordStatus MedicalRecord::getStatus() const { return status; }
const std::vector<ServiceItem>& MedicalRecord::getItems() const { return items; }

bool MedicalRecord::updateReception(int patientId, int doctorId, const std::string& reason) {
    if (status != RecordStatus::REGISTERED || patientId <= 0 || doctorId <= 0 || isBlank(reason)) {
        return false;
    }
    this->reason = reason;
    this->patientId = patientId;
    this->doctorId = doctorId;
    return true;
}

bool MedicalRecord::addService(int serviceId, const MedicalService& service, int quantity) {
    if (status != RecordStatus::REGISTERED || !service.isAvailable()) return false;

    // Danh m?c hi?n nh?n s? l??ng. L?y gi? m?t l?n r?i ch?t v?o d?ng d?ch v?.
    try {
        ServiceItem item(serviceId, service.getName(), service.calculateCost(1), quantity);
        if (item.calculateSubtotal() > std::numeric_limits<long long>::max() - calculateTotal()) {
            return false;
        }
        items.push_back(item);
        return true;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

bool MedicalRecord::removeService(int lineNumber) {
    if (status != RecordStatus::REGISTERED || lineNumber <= 0 ||
        static_cast<std::size_t>(lineNumber) > items.size()) {
        return false;
    }
    items.erase(items.begin() + (lineNumber - 1));
    return true;
}

long long MedicalRecord::calculateTotal() const {
    long long total = 0;
    for (const ServiceItem& item : items) total += item.calculateSubtotal();
    return total;
}

void MedicalRecord::markPendingPayment() { status = RecordStatus::PENDING_PAYMENT; }
void MedicalRecord::markPaid() { status = RecordStatus::PAID_WAITING; }
void MedicalRecord::cancelPendingPayment() { status = RecordStatus::CANCELLED; }

bool MedicalRecord::startExamination() {
    if (status != RecordStatus::PAID_WAITING) return false;
    status = RecordStatus::EXAMINING;
    return true;
}

bool MedicalRecord::completeExamination(const std::string& diagnosis) {
    if (status != RecordStatus::EXAMINING || items.empty() || isBlank(diagnosis)) return false;
    this->diagnosis = diagnosis;
    status = RecordStatus::COMPLETED;
    return true;
}

bool MedicalRecord::cancel() {
    if (status != RecordStatus::REGISTERED) return false;
    status = RecordStatus::CANCELLED;
    return true;
}
