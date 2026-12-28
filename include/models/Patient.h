#pragma once
#include <string>

class Patient{
    private:
        int id;
        std::string fullName;
        std::string birthDate;
        std::string gender;
        std::string address;
        std::string phone;
    public:
        Patient(std::string fullName, std::string birthDate, std::string gender,
                std::string address, std::string phone);
        Patient(int id, const std::string& fullName, const std::string& birthDate,
                const std::string& gender, const std::string& address, const std::string& phone);
        int getId() const;
        const std::string& getFullName() const;
        const std::string& getBirthDate() const;
        const std::string& getGender() const;
        const std::string& getAddress() const;
        const std::string& getPhone() const;
        ~Patient();
        void updateInformation(std::string fullName, std::string birthDate, std::string gender,
                               std::string address, std::string phone);
        void registerPatient();
        void displayInformation() const;
};
