#include <iostream>
#include <string>
#include "data/LoadSampleData.h"
#include "ui/PatientMenu.h"
#include "ui/DoctorMenu.h"
#include "ui/ServiceMenu.h"
#include "ui/RecordMenu.h"
#include "ui/InvoiceMenu.h"

int main() {
    PatientManager patients;
    DoctorManager doctors;
    ServiceManager catalog;
    MedicalRecordManager records(patients, doctors, catalog);
    BillingManager billing(records);
    loadSampleData(patients, doctors, catalog);

    std::string choice;
    while (true) {
        std::cout << "\n=== QUAN LY BENH VIEN ===\n"
                     "1. Benh nhan\n2. Bac si\n3. Dich vu\n4. Phieu kham\n5. Hoa don\n0. Thoat\nChon: ";
        if (!std::getline(std::cin, choice) || choice == "0") break;
        if (choice == "1") patientMenu(patients);
        else if (choice == "2") doctorMenu(doctors);
        else if (choice == "3") serviceMenu(catalog);
        else if (choice == "4") recordMenu(records, billing, patients);
        else if (choice == "5") invoiceMenu(billing, records);
        else std::cout << "Lua chon khong hop le\n";
    }
    return 0;
}
