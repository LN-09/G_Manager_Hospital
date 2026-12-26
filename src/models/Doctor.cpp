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

Doctor::Doctor(const std::string &id,
               const std::string &name,
               const std::string &specialty,
               const std::string &phone,
               bool active)
    : Person(id, name, phone), specialty_(specialty), active_(active){
    if (!isNotBlank(specialty_)){
        throw std::invalid_argument("Chuyen khoa khong duoc rong!");
    }
}

const std::string &Doctor::getSpecialty() const{
    return specialty_;
}

bool Doctor::isActive() const{
    return active_;
}

bool Doctor::setSpecialty(const std::string &specialty){
    if (!isNotBlank(specialty)){
        return false;
    }
    specialty_ = specialty;
    return true;
}

void Doctor::setActive(bool active){
    active_ = active;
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

    specialty_ = specialty;
    return true;
}

void Doctor::printInfo() const{
    std::cout << "[" << getId() << "] "
              << getName()
              << " | Chuyen khoa: " << specialty_
              << " | SDT: " << getPhone()
              << " | Trang thai: " << (active_ ? "Dang hoat dong" : "Ngung hoat dong")
              << '\n';
}