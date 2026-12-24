#pragma once
// Hóa đơn lập từ phiếu khám đã hoàn tất
#include <string>
#include <vector>
#include "models/ServiceUsage.h"

class Invoice {
private:
    std::string id_;
    std::string recordId_;
    std::vector<ServiceUsage> lines_;
    bool paid_;

public:
    Invoice(const std::string& id, const std::string& recordId, const std::vector<ServiceUsage>& lines);
    const std::string& getId() const;
    const std::string& getRecordId() const;
    bool isPaid() const;
    double getTotal() const;
    bool confirmPayment();
    void print() const;
};
