#include "models/Person.h"
#include <iostream>

Person::Person(const std::string& id, const std::string& name, const std::string& phone)
    : id_(id), name_(name), phone_(phone) {
    // TODO: kiểm tra dữ liệu (YC1), sai thì throw std::invalid_argument
}

const std::string& Person::getId() const {
    return id_;
}

const std::string& Person::getName() const {
    return name_;
}

const std::string& Person::getPhone() const {
    return phone_;
}

bool Person::setName(const std::string& name) {
    // TODO
    return false;
}

bool Person::setPhone(const std::string& phone) {
    // TODO
    return false;
}
