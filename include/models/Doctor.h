#pragma once
#include <string>

class Doctor{
    private:
        int id;
        std::string fullName;
        std::string specialty; // chuyên khoa
        std::string phone;
        bool active;

    public:
        Doctor(int id,
            const std::string &name,
            const std::string &specialty,
            const std::string &phone,
            bool active = 1);
        int getId() const;
        const std::string &getName() const;
        const std::string &getSpecialty() const;
        const std::string &getPhone() const;
        bool isActive() const;

        bool setName(const std::string &name);
        bool setSpecialty(const std::string &specialty);
        bool setPhone(const std::string &phone);
        void setActive(bool active);

        bool updateInformation(const std::string &name,
                               const std::string &specialty,
                               const std::string &phone);
        void printInfo() const;
};
