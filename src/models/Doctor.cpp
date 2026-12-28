#include "models/Doctor.h"

#include <cctype>
#include <stdexcept>

namespace{
    bool isNotBlank(const std::string& value){
        for(unsigned char ch : value){
            if(!std::isspace(ch)){
                return true;
            }
        }
        return false;
    }

    bool isValidPhone(const std::string& phone){
        if(phone.length() < 9 || phone.length() > 11){
            return false;
        }
        for(unsigned char ch : phone){
            if(!std::isdigit(ch)){
                return false;
            }
        }
        return true;
    }
}

Doctor::Doctor(int id,
               const std::string& name,
               const std::string& specialty,
               const std::string& phone,
               bool active): id(id), active(active){
    if(id <= 0){
        throw std::invalid_argument("Ma bac si phai lon hon 0!");
    }
    if(!setName(name)){
        throw std::invalid_argument("Ten bac si khong duoc rong!");
    }
    if(!setSpecialty(specialty)){
        throw std::invalid_argument("Chuyen khoa khong duoc rong!");
    }
    if(!setPhone(phone)){
        throw std::invalid_argument("So dien thoai khong hop le (chi gom 9-11 chu so)!");
    }
}

int Doctor::getId() const{
    return id;
}
const std::string& Doctor::getName() const{
    return fullName;
}
const std::string& Doctor::getSpecialty() const{
    return specialty;
}
const std::string& Doctor::getPhone() const{
    return phone;
}
bool Doctor::isActive() const{
    return active;
}

bool Doctor::setName(const std::string& name){
    if(!isNotBlank(name)){
        return false;
    }
    fullName = name;
    return true;
}

bool Doctor::setSpecialty(const std::string& specialty){
    if(!isNotBlank(specialty)){
        return false;
    }
    this->specialty = specialty;
    return true;
}

bool Doctor::setPhone(const std::string& phone){
    if(!isValidPhone(phone)){
        return false;
    }
    this->phone = phone;
    return true;
}

void Doctor::setActive(bool active){
    this->active = active;
}

bool Doctor::updateInformation(const std::string& name,
                               const std::string& specialty,
                               const std::string& phone) {
    const std::string oldName = fullName;
    const std::string oldSpecialty = this->specialty;

    if(!setName(name)){
        return false;
    }
    if(!setSpecialty(specialty)){
        fullName = oldName;
        return false;
    }
    if(!setPhone(phone)){
        fullName = oldName;
        this->specialty = oldSpecialty;
        return false;
    }
    return true;
}