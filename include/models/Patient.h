#pragma once
// Bệnh nhân (là một Person)
#include "models/Person.h"

class Patient : public Person {
private:
    int birthYear_;
    std::string address_;

public:
    Patient(const std::string& id, const std::string& name, const std::string& phone, int birthYear, const std::string& address);
    int getBirthYear() const;
    const std::string& getAddress() const;
    bool setAddress(const std::string& address);
    void printInfo() const override;
};
