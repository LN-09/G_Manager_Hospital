#pragma once
#include <string>
#include "Person.h"

class Doctor : public Person{
    private:
        std::string specialty_; // chuyên khoa
        bool active_;

    public:
        Doctor(const std::string &id,
            const std::string &name,
            const std::string &specialty,
            const std::string &phone,
            bool active = 1);
        const std::string &getSpecialty() const;
        bool isActive() const;

        bool setSpecialty(const std::string &specialty);
        void setActive(bool active);

        bool updateInformation(const std::string &name,
                            const std::string &phone,
                            const std::string &specialty);
        void printInfo() const override;
};