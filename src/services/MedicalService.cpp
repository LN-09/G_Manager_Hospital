#include "services/MedicalService.h"
#include <iostream>

MedicalService::MedicalService(const std::string& id, const std::string& name, double basePrice)
    : id_(id), name_(name), basePrice_(basePrice), available_(true) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

const std::string& MedicalService::getId() const {
    return id_;
}

const std::string& MedicalService::getName() const {
    return name_;
}

double MedicalService::getBasePrice() const {
    return basePrice_;
}

bool MedicalService::isAvailable() const {
    return available_;
}

bool MedicalService::setName(const std::string& name) {
    // TODO
    return false;
}

bool MedicalService::setBasePrice(double price) {
    // TODO
    return false;
}

void MedicalService::discontinue() {
    available_ = false;
}

void MedicalService::printInfo() const {
    // TODO
}
