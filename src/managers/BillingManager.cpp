#include "managers/BillingManager.h"
#include "managers/ClinicTime.h"
#include <limits>

BillingManager::BillingManager(MedicalRecordManager& records) : records(records) {}

int BillingManager::createInvoice(int recordId) {
    MedicalRecord* record = records.findRecord(recordId);
    if (!record || record->getStatus() != RecordStatus::REGISTERED || record->getItems().empty() ||
        getInvoiceForRecord(recordId) || nextId == std::numeric_limits<int>::max() ||
        !records.validReception(record->getPatientId(), record->getDoctorId(), record->getReason())) {
        return 0;
    }

    const std::string createdAt = currentDateTime();
    if (createdAt.empty()) return 0;
    invoices.emplace_back(nextId, recordId, createdAt, record->calculateTotal());
    record->markPendingPayment();
    return nextId++;
}

Invoice* BillingManager::findInvoice(int id) {
    for (Invoice& invoice : invoices) {
        if (invoice.getId() == id) return &invoice;
    }
    return nullptr;
}

const Invoice* BillingManager::getInvoice(int id) const {
    for (const Invoice& invoice : invoices) {
        if (invoice.getId() == id) return &invoice;
    }
    return nullptr;
}

const Invoice* BillingManager::getInvoiceForRecord(int recordId) const {
    for (const Invoice& invoice : invoices) {
        if (invoice.getMedicalRecordId() == recordId) return &invoice;
    }
    return nullptr;
}

const MedicalRecord* BillingManager::getRecord(int recordId) const {
    return records.getRecord(recordId);
}

bool BillingManager::payInvoice(int id) {
    Invoice* invoice = findInvoice(id);
    if (!invoice || invoice->getStatus() != InvoiceStatus::PENDING) return false;
    MedicalRecord* record = records.findRecord(invoice->getMedicalRecordId());
    if (!record || record->getStatus() != RecordStatus::PENDING_PAYMENT ||
        record->calculateTotal() != invoice->getTotalAmount()) {
        return false;
    }

    const std::string paidAt = currentDateTime();
    if (paidAt.empty()) return false;
    invoice->markPaid(paidAt);
    record->markPaid();
    return true;
}

bool BillingManager::cancelInvoiceAndRecord(int id) {
    Invoice* invoice = findInvoice(id);
    if (!invoice || invoice->getStatus() != InvoiceStatus::PENDING) return false;
    MedicalRecord* record = records.findRecord(invoice->getMedicalRecordId());
    if (!record || record->getStatus() != RecordStatus::PENDING_PAYMENT) return false;

    invoice->cancel();
    record->cancelPendingPayment();
    return true;
}

const std::vector<Invoice>& BillingManager::listInvoices() const {
    return invoices;
}

std::vector<const Invoice*> BillingManager::listPaidInvoices() const {
    std::vector<const Invoice*> paid;
    for (const Invoice& invoice : invoices) {
        if (invoice.isPaid()) paid.push_back(&invoice);
    }
    return paid;
}

std::vector<const Invoice*> BillingManager::searchInvoices(const std::string& keyword) const {
    std::vector<const Invoice*> result;
    if (keyword.empty()) return result;
    for (const Invoice& invoice : invoices) {
        const MedicalRecord* record = getRecord(invoice.getMedicalRecordId());
        const Patient* patient = records.getPatient(record->getPatientId());
        if (std::to_string(invoice.getId()) == keyword ||
            std::to_string(invoice.getMedicalRecordId()) == keyword ||
            (patient && patient->getFullName().find(keyword) != std::string::npos)) {
            result.push_back(&invoice);
        }
    }
    return result;
}
