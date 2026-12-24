#include "models/Invoice.h"
#include <iostream>

Invoice::Invoice(const std::string& id, const std::string& recordId, const std::vector<ServiceUsage>& lines)
    : id_(id), recordId_(recordId), lines_(lines), paid_(false) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

const std::string& Invoice::getId() const {
    return id_;
}

const std::string& Invoice::getRecordId() const {
    return recordId_;
}

bool Invoice::isPaid() const {
    return paid_;
}

double Invoice::getTotal() const {
    // TODO
    return 0.0;
}

bool Invoice::confirmPayment() {
    // TODO
    return false;
}

void Invoice::print() const {
    // TODO
}
