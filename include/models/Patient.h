#include <string>
#include <iostream>
using namespace std;

class Patient{
    private:
        int id;
        string fullName;
        string birthDate;
        string gender;
        string address;
        string phone;
    public:
        Patient(string fullName, string birthDate, string gender, string address, string phone);
        ~Patient();

        // Getter
        std::string getId() const;
        std::string getFullName() const;
        std::string getBirthDate() const;
        std::string getGender() const;
        std::string getAddress() const;
        std::string getPhone() const;

        void updateInformation(string fullName, string birthDate, string gender, string address, string phone);
        void displayInformation() const;
        void ListPatient() const;
        friend Patient* findPatientByKeyWord(const string& keyword);
};  