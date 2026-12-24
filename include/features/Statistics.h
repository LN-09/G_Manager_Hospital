#pragma once
// Mở rộng: thống kê doanh thu
#include "managers/InvoiceManager.h"

class Statistics {
public:
    double totalRevenue(const InvoiceManager& invoices) const;
};
