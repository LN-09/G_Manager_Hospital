#include "ui/RecordMenu.h"
#include "ui/ClinicConsole.h"
#include <iostream>

namespace {
using clinicConsole::readLine;
using clinicConsole::readNumber;
using clinicConsole::confirm;

int registerPatient(PatientManager& patients) {
    std::cout << "\n--- DANG KY BENH NHAN ---\n";
    const std::string name = readLine("Ho ten: ");
    const std::string birthDate = readLine("Ngay sinh (YYYY-MM-DD): ");
    const int genderChoice = readNumber("Gioi tinh (1. Nam, 2. Nu, 3. Khac, 0. Quay lai): ");
    if (genderChoice == 0) return 0;
    if (genderChoice < 1 || genderChoice > 3) {
        std::cout << "Gioi tinh khong hop le.\n";
        return 0;
    }
    const std::string genders[] = {"Nam", "Nu", "Khac"};
    const std::string phone = readLine("So dien thoai: ");
    const std::string address = readLine("Dia chi: ");
    if (!std::cin) return 0;
    const int id = patients.addPatient(name, birthDate, genders[genderChoice - 1], address, phone);
    if (id) std::cout << "Da dang ky benh nhan, ma: " << id << '\n';
    else std::cout << "Dang ky that bai. Kiem tra thong tin benh nhan.\n";
    return id;
}

int selectPatient(PatientManager& patients) {
    const int choice = readNumber("1. Benh nhan da co\n2. Dang ky benh nhan moi\n0. Quay lai\nChon: ");
    if (choice == 0) return 0;
    if (choice == 2) return registerPatient(patients);
    if (choice != 1) {
        std::cout << "Lua chon khong hop le.\n";
        return 0;
    }
    if (patients.getAll().empty()) {
        std::cout << "Chua co benh nhan. Hay dang ky ho so moi.\n";
        return 0;
    }
    for (const Patient& patient : patients.getAll()) {
        std::cout << patient.getId() << " | " << patient.getFullName() << " | " << patient.getPhone() << '\n';
    }
    const int id = readNumber("Ma benh nhan (0. Quay lai): ");
    if (id == 0 || patients.findById(id)) return id;
    std::cout << "Khong tim thay benh nhan.\n";
    return 0;
}

int selectDoctor(const MedicalRecordManager& records) {
    const auto doctors = records.listActiveDoctors();
    if (doctors.empty()) {
        std::cout << "Chua co bac si dang hoat dong.\n";
        return 0;
    }
    std::cout << "--- BAC SI DANG HOAT DONG ---\n";
    for (const Doctor* doctor : doctors) {
        std::cout << doctor->getId() << " | " << doctor->getName() << '\n';
    }
    const int id = readNumber("Ma bac si (0. Quay lai): ");
    if (id == 0) return 0;
    const Doctor* doctor = records.getDoctor(id);
    if (id > 0 && doctor && doctor->isActive()) return id;
    std::cout << "Bac si khong ton tai hoac da ngung hoat dong.\n";
    return 0;
}

int readServiceId() {
    const std::string code = readLine("Ma dich vu (DV01 hoac 1, 0. Quay lai): ");
    if (!std::cin) return 0;
    if (code.substr(0, 2) == "DV" || code.substr(0, 2) == "dv") {
        return clinicConsole::parseNumber(code.substr(2));
    }
    return clinicConsole::parseNumber(code);
}

void printFees(const MedicalRecord& record) {
    clinicConsole::printItems(record);
    std::cout << "Tong vien phi: " << record.calculateTotal() << " VND\n";
}

void addServices(MedicalRecordManager& records, int id) {
    const auto services = records.listAvailableServices();
    if (services.empty()) {
        std::cout << "Chua co dich vu dang cung cap.\n";
        return;
    }
    while (std::cin) {
        std::cout << "\n--- DICH VU DANG CUNG CAP ---\n";
        for (const MedicalService* service : services) {
            std::cout << service->getId() << " | " << service->getName()
                      << " | " << service->calculateCost(1) << " VND\n";
        }
        const int serviceId = readServiceId();
        if (serviceId == 0) return;
        if (serviceId < 0) {
            std::cout << "Ma dich vu khong hop le.\n";
            continue;
        }
        const int quantity = readNumber("So luong (1-1000): ");
        if (!std::cin) return;
        if (records.addServiceToRecord(id, serviceId, quantity)) {
            std::cout << "Da them dich vu. Tong vien phi: "
                      << records.getRecord(id)->calculateTotal() << " VND\n";
        } else {
            std::cout << "Khong the them. Kiem tra ma dich vu va so luong.\n";
        }
    }
}

void receivePatient(MedicalRecordManager& records, PatientManager& patients) {
    std::cout << "\n--- TIEP NHAN BENH NHAN ---\n";
    const int patientId = selectPatient(patients);
    if (!patientId) return;
    const int doctorId = selectDoctor(records);
    if (!doctorId) return;
    const std::string reason = readLine("Ly do kham: ");
    if (!std::cin) return;
    const int id = records.createRecord(patientId, doctorId, reason);
    if (!id) {
        std::cout << "Tao phieu that bai. Kiem tra thong tin tiep nhan.\n";
        return;
    }
    std::cout << "Da tao phieu kham so " << id << ".\n";
    addServices(records, id);
    printFees(*records.getRecord(id));
}

void updateReception(MedicalRecordManager& records, PatientManager& patients, const MedicalRecord& record) {
    int patientId = record.getPatientId();
    int doctorId = record.getDoctorId();
    if (confirm("Doi benh nhan?")) {
        patientId = selectPatient(patients);
        if (!patientId) return;
    }
    if (confirm("Doi bac si?")) {
        doctorId = selectDoctor(records);
        if (!doctorId) return;
    }
    std::string reason = readLine("Ly do kham moi (Enter de giu nguyen): ");
    if (!std::cin) return;
    if (reason.empty()) reason = record.getReason();
    const bool updated = records.updateReception(record.getId(), patientId, doctorId, reason);
    std::cout << (updated ? "Da cap nhat tiep nhan.\n" : "Khong the cap nhat tiep nhan.\n");
}

void printSummary(const MedicalRecord& record, const MedicalRecordManager& records) {
    std::cout << record.getId() << " | " << record.getCreatedAt()
              << " | " << records.getPatient(record.getPatientId())->getFullName()
              << " | " << records.getDoctor(record.getDoctorId())->getName()
              << " | " << clinicConsole::recordStatusText(record.getStatus())
              << " | " << record.calculateTotal() << " VND\n";
}

void listRecords(const MedicalRecordManager& records) {
    std::cout << "\n--- DANH SACH PHIEU KHAM ---\n";
    if (records.listRecords().empty()) std::cout << "Chua co phieu kham.\n";
    for (const MedicalRecord& record : records.listRecords()) printSummary(record, records);
}

void searchRecords(const MedicalRecordManager& records) {
    const std::string keyword = readLine("Ma phieu, ten benh nhan, bac si hoac ly do kham: ");
    const auto results = records.searchRecords(keyword);
    if (results.empty()) std::cout << "Khong tim thay phieu kham.\n";
    for (const MedicalRecord* record : results) printSummary(*record, records);
}

void recordDetail(MedicalRecordManager& records, BillingManager& billing, PatientManager& patients) {
    const int id = readNumber("Ma phieu kham (0. Quay lai): ");
    if (id == 0) return;
    const MedicalRecord* record = records.getRecord(id);
    if (!record) {
        std::cout << "Khong tim thay phieu kham.\n";
        return;
    }
    while (std::cin) {
        std::cout << "\n--- CHI TIET PHIEU KHAM ---\n";
        clinicConsole::printReception(*record, records);
        printFees(*record);
        const Invoice* invoice = billing.getInvoiceForRecord(id);
        if (invoice) std::cout << "Hoa don so: " << invoice->getId() << '\n';
        if (record->getStatus() == RecordStatus::COMPLETED) {
            std::cout << "Chan doan: " << record->getDiagnosis() << '\n';
        }

        const RecordStatus status = record->getStatus();
        const bool registered = status == RecordStatus::REGISTERED;
        const bool hasItems = !record->getItems().empty();
        const bool canCancel = registered || status == RecordStatus::PENDING_PAYMENT;
        if (registered) {
            std::cout << "1. Cap nhat tiep nhan\n2. Them dich vu\n";
            if (hasItems) std::cout << "3. Bo dich vu\n4. Lap hoa don\n";
        }
        if (canCancel) std::cout << "5. Huy phieu kham\n";
        if (status == RecordStatus::PAID_WAITING) std::cout << "6. Bat dau kham\n";
        if (status == RecordStatus::EXAMINING) std::cout << "7. Nhap chan doan va hoan tat kham\n";
        const int choice = readNumber("0. Quay lai\nChon: ");
        if (choice == 0) return;
        if (choice == 1 && registered) {
            updateReception(records, patients, *record);
        } else if (choice == 2 && registered) {
            addServices(records, id);
        } else if (choice == 3 && registered && hasItems) {
            const int line = readNumber("STT dong dich vu can bo (0. Quay lai): ");
            if (line != 0) {
                std::cout << (records.removeServiceFromRecord(id, line) ? "Da bo dich vu.\n" : "STT khong hop le.\n");
            }
        } else if (choice == 4 && registered && hasItems) {
            const int invoiceId = billing.createInvoice(id);
            if (invoiceId) std::cout << "Da lap hoa don so " << invoiceId << ".\n";
            else std::cout << "Khong the lap hoa don. Kiem tra thong tin tiep nhan.\n";
        } else if (choice == 5 && canCancel) {
            if (confirm(invoice ? "Huy ca phieu kham va hoa don?" : "Huy phieu kham?")) {
                std::cout << (records.cancelRecord(id, billing) ? "Da huy phieu kham.\n" : "Khong the huy phieu.\n");
            }
        } else if (choice == 6 && status == RecordStatus::PAID_WAITING) {
            std::cout << (records.startExamination(id) ? "Da bat dau kham.\n" : "Khong the bat dau kham.\n");
        } else if (choice == 7 && status == RecordStatus::EXAMINING) {
            const std::string diagnosis = readLine("Chan doan: ");
            if (confirm("Luu chan doan va hoan tat kham?")) {
                std::cout << (records.completeRecord(id, diagnosis) ? "Da hoan tat kham.\n" : "Chan doan khong hop le.\n");
            }
        } else {
            std::cout << "Lua chon khong hop le.\n";
        }
    }
}
}

void recordMenu(MedicalRecordManager& records, BillingManager& billing, PatientManager& patients) {
    while (std::cin) {
        const int choice = readNumber("\n--- QUAN LY PHIEU KHAM ---\n"
            "1. Tiep nhan benh nhan\n2. Danh sach phieu kham\n3. Tim kiem phieu kham\n"
            "4. Chi tiet phieu kham\n0. Quay lai\nChon: ");
        if (choice == 0) return;
        if (choice == 1) receivePatient(records, patients);
        else if (choice == 2) listRecords(records);
        else if (choice == 3) searchRecords(records);
        else if (choice == 4) recordDetail(records, billing, patients);
        else std::cout << "Lua chon khong hop le.\n";
    }
}
