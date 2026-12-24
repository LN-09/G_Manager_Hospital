#include <string>
#include <iostream>

using namespace std;

class Doctor{
    private:
        int id;
        string fullName;
        string specialty; //chuyên khoa
        string phone;
        bool active = 1;
    public:
        Doctor (string fullName, string specialty, string phone);
        ~Doctor();

        bool isActive() const;
        Doctor updateInformation(string fullName, string specialty, string phone);
        void setActive(bool active);
};