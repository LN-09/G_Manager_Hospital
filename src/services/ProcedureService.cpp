#include "services/ProcedureService.h"
#include <iostream>

ProcedureService::ProcedureService(const std::string& id, const std::string& name, double basePrice, double complexity)
    : MedicalService(id, name, basePrice), complexity_(complexity) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

double ProcedureService::calculateCost(int quantity) const {
    // TODO: basePrice * quantity * complexity
    return 0.0;
}

std::string ProcedureService::getType() const {
    return "Procedure";
}

void ProcedureService::printInfo() const {
    // TODO
}
