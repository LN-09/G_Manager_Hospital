#include "managers/InvoiceManager.h"
#include <iostream>

InvoiceManager::InvoiceManager(RecordManager& records)
    : records_(records) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

Invoice* InvoiceManager::createFromRecord(const std::string& invoiceId, const std::string& recordId) {
    // TODO
    return nullptr;
}

bool InvoiceManager::pay(const std::string& invoiceId) {
    // TODO
    return false;
}

Invoice* InvoiceManager::findById(const std::string& id) {
    // TODO
    return nullptr;
}

std::vector<const Invoice*> InvoiceManager::getPaidInvoices() const {
    // TODO
    return {};
}
