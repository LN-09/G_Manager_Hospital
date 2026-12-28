#pragma once
// Mở rộng: thống kê doanh thu
#include "managers/BillingManager.h"

class Statistics {
public:
    double totalRevenue(const BillingManager& invoices) const;
};
