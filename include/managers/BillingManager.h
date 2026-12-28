#pragma once
#include "managers/MedicalRecordManager.h"
#include "models/Invoice.h"

class BillingManager {
private:
    MedicalRecordManager& records;
    std::vector<Invoice> invoices;
    int nextId = 1;

    Invoice* findInvoice(int id);

public:
    explicit BillingManager(MedicalRecordManager& records);
    int createInvoice(int recordId);
    bool payInvoice(int id);
    bool cancelInvoiceAndRecord(int id);

    const Invoice* getInvoice(int id) const;
    const Invoice* getInvoiceForRecord(int recordId) const;
    const MedicalRecord* getRecord(int recordId) const;
    const std::vector<Invoice>& listInvoices() const;
    std::vector<const Invoice*> listPaidInvoices() const;
    std::vector<const Invoice*> searchInvoices(const std::string& keyword) const;
};
