// #include "services/ProcedureService.h"
// #include <cmath>
// #include <iomanip>
// #include <iostream>
// #include <stdexcept>

// ProcedureService::ProcedureService(const std::string& id, const std::string& name, long long basePrice, double complexity)
//     : MedicalService(id, name, basePrice), complexity_(complexity) {
//     if (!std::isfinite(complexity) || complexity < 1 || complexity > 10)
//         throw std::invalid_argument("He so phuc tap phai tu 1 den 10");
// }

// long long ProcedureService::calculateCost(int quantity) const {
//     if (quantity <= 0) throw std::invalid_argument("So luong phai lon hon 0");
//     return std::llround(getBasePrice() * quantity * complexity_);
// }

// std::string ProcedureService::getType() const { return "Procedure"; }

// void ProcedureService::printInfo() const {
//     MedicalService::printInfo();
//     std::cout << " | He so phuc tap: " << std::fixed << std::setprecision(2) << complexity_ << "\n";
// }
