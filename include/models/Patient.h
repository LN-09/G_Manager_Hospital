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
        void updateInformation(string fullName, string birthDate, string gender, string address, string phone);
        void displayInformation() const;
        void ListPatient() const;
        friend Patient* findPatientByKeyWord(const string& keyword);
};  