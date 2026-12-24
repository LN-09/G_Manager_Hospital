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
    ServiceCatalog catalog;
    RecordManager records(patients, doctors, catalog);
    InvoiceManager invoices(records);
    loadSampleData(patients, doctors, catalog);

    std::string choice;
    while (true) {
        std::cout << "\n=== QUAN LY BENH VIEN ===\n"
                     "1. Benh nhan\n2. Bac si\n3. Dich vu\n4. Phieu kham\n5. Hoa don\n0. Thoat\nChon: ";
        if (!std::getline(std::cin, choice) || choice == "0") break;
        if (choice == "1") patientMenu(patients);
        else if (choice == "2") doctorMenu(doctors);
        else if (choice == "3") serviceMenu(catalog);
        else if (choice == "4") recordMenu(records);
        else if (choice == "5") invoiceMenu(invoices);
        else std::cout << "Lua chon khong hop le\n";
    }
    return 0;
}
