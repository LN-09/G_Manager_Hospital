#pragma once
// Lập hóa đơn, thanh toán, tra cứu
#include <vector>
#include "managers/RecordManager.h"
#include "models/Invoice.h"

class InvoiceManager {
private:
    RecordManager& records_;
    std::vector<Invoice> invoices_;

public:
    explicit InvoiceManager(RecordManager& records);
    Invoice* createFromRecord(const std::string& invoiceId, const std::string& recordId);
    bool pay(const std::string& invoiceId);
    Invoice* findById(const std::string& id);
    std::vector<const Invoice*> getPaidInvoices() const;
};
