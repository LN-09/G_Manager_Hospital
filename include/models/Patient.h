#include <string>
#include <vector>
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

        // Setter ID
        void setId(int id);

        // Getter
        int getId() const;
        std::string getFullName() const;
        std::string getBirthDate() const;
        std::string getGender() const;
        std::string getAddress() const;
        std::string getPhone() const;

        void updateInformation(string fullName, string birthDate, string gender, string address, string phone);
        // Bệnh nhân tự đăng ký
        void registerPatient();
        void displayInformation() const;
        // void ListPatient() const;
        // friend Patient* findPatientByKeyWord(const std::vector<Patient>& patients,
        // const std::string& keyword); chuyển sang patientmanager
};  