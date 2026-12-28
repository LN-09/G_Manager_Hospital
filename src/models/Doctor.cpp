#include "models/Doctor.h"
#include <cctype>
#include <iostream>
#include <stdexcept>

namespace{
    bool isNotBlank(const std::string &value){
        for (unsigned char ch : value){
            if (!std::isspace(ch)){
                return true;
            }
        }
        return false;
    }
}

Doctor::Doctor(int id,
               const std::string &name,
               const std::string &specialty,
               const std::string &phone,
               bool active)
    : id(id), fullName(name), specialty(specialty), phone(phone), active(active){
    if (!isNotBlank(specialty)){
        throw std::invalid_argument("Chuyen khoa khong duoc rong!");
    }
}

int Doctor::getId() const{
    return id;
}

const std::string &Doctor::getName() const{
    return fullName;
}

const std::string &Doctor::getSpecialty() const{
    return specialty;
}

const std::string &Doctor::getPhone() const{
    return phone;
}

bool Doctor::isActive() const{
    return active;
}

bool Doctor::setName(const std::string &name){
    if(!isNotBlank(name)){
        return false;
    }
    fullName = name;
    return true;
}

bool Doctor::setSpecialty(const std::string &specialty){
    if(!isNotBlank(specialty)){
        return false;
    }
    this->specialty = specialty;
    return true;
}

bool Doctor::setPhone(const std::string &phone) {
    if (!isNotBlank(phone)) {
        return false;
    }
    this->phone = phone;
    return true;
}

void Doctor::setActive(bool active){
    this->active = active;
}

bool Doctor::updateInformation(const std::string &name,
                               const std::string &specialty,
                               const std::string &phone){
    // Lưu lại giá trị cũ để hoàn tác nếu một trong các trường bị lỗi
    const std::string oldName = getName();
    const std::string oldPhone = getPhone();

    if (!isNotBlank(specialty)){
        return false;
    }
    if (!setName(name)){
        return false;
    }
    if (!setPhone(phone)){
        setName(oldName); // Hoàn tác tên cũ nếu SĐT nhập không hợp lệ
        return false;
    }

    this->specialty = specialty;
    return true;
}

void Doctor::printInfo() const{
    std::cout << "[" << getId() << "] "
              << getName()
              << " | Chuyen khoa: " << specialty
              << " | SDT: " << getPhone()
              << " | Trang thai: " << (active ? "Dang hoat dong" : "Ngung hoat dong")
              << '\n';
}
