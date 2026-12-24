#pragma once
// Bác sĩ (là một Person), có chuyên khoa và trạng thái
#include "models/Person.h"

class Doctor : public Person {
private:
    std::string specialty_;
    bool active_;

public:
    Doctor(const std::string& id, const std::string& name, const std::string& phone, const std::string& specialty);
    const std::string& getSpecialty() const;
    bool isActive() const;
    bool setSpecialty(const std::string& specialty);
    void setActive(bool active);
    void printInfo() const override;
};
