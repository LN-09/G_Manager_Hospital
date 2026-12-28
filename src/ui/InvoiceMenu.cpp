#include "ui/InvoiceMenu.h"
#include "ui/ClinicConsole.h"
#include <iostream>

namespace {
using clinicConsole::readLine;
using clinicConsole::readNumber;
using clinicConsole::confirm;

const char* statusText(InvoiceStatus status) {
    switch (status) {
    case InvoiceStatus::PENDING: return "Cho thanh toan";
    case InvoiceStatus::PAID: return "Da thanh toan";
    case InvoiceStatus::CANCELLED: return "Da huy";
    }
    return "";
}

void printSummary(const Invoice& invoice, const BillingManager& billing, const MedicalRecordManager& records) {
    const MedicalRecord* record = billing.getRecord(invoice.getMedicalRecordId());
    const Patient* patient = records.getPatient(record->getPatientId());
    std::cout << "HD " << invoice.getId() << " | Phieu " << record->getId()
              << " | " << patient->getFullName() << " | " << invoice.getTotalAmount() << " VND"
              << " | " << statusText(invoice.getStatus());
    if (invoice.isPaid()) std::cout << " | " << invoice.getPaidAt();
    std::cout << '\n';
}

void listInvoices(const BillingManager& billing, const MedicalRecordManager& records) {
    std::cout << "\n--- DANH SACH HOA DON ---\n";
    if (billing.listInvoices().empty()) std::cout << "Chua co hoa don.\n";
    for (const Invoice& invoice : billing.listInvoices()) printSummary(invoice, billing, records);
}

void searchInvoices(const BillingManager& billing, const MedicalRecordManager& records) {
    const std::string keyword = readLine("Ma hoa don, ma phieu hoac ten benh nhan: ");
    const auto results = billing.searchInvoices(keyword);
    if (results.empty()) std::cout << "Khong tim thay hoa don.\n";
    for (const Invoice* invoice : results) printSummary(*invoice, billing, records);
}

void paymentHistory(const BillingManager& billing, const MedicalRecordManager& records) {
    std::cout << "\n--- LICH SU THANH TOAN ---\n";
    const auto paid = billing.listPaidInvoices();
    if (paid.empty()) std::cout << "Chua co hoa don da thanh toan.\n";
    for (const Invoice* invoice : paid) printSummary(*invoice, billing, records);
}

void printInvoice(const Invoice& invoice, const MedicalRecordManager& records) {
    const MedicalRecord* record = records.getRecord(invoice.getMedicalRecordId());
    std::cout << "Hoa don so: " << invoice.getId() << " | Ngay lap: " << invoice.getCreatedAt()
              << " | " << statusText(invoice.getStatus()) << '\n';
    clinicConsole::printReception(*record, records);
    clinicConsole::printItems(*record);
    std::cout << "Tong vien phi: " << invoice.getTotalAmount() << " VND\n";
    if (invoice.isPaid()) std::cout << "Thoi gian thanh toan: " << invoice.getPaidAt() << '\n';
}

void invoiceDetail(BillingManager& billing, const MedicalRecordManager& records) {
    const int id = readNumber("Ma hoa don (0. Quay lai): ");
    if (id == 0) return;
    const Invoice* invoice = billing.getInvoice(id);
    if (!invoice) {
        std::cout << "Khong tim thay hoa don.\n";
        return;
    }
    while (std::cin) {
        std::cout << "\n--- CHI TIET HOA DON ---\n";
        printInvoice(*invoice, records);
        const bool pending = invoice->getStatus() == InvoiceStatus::PENDING;
        if (pending) std::cout << "1. Xac nhan thanh toan\n2. Huy hoa don va phieu kham\n";
        const int choice = readNumber("3. In hoa don\n0. Quay lai\nChon: ");
        if (choice == 0) return;
        if (choice == 1 && pending) {
            if (confirm("Da thu du " + std::to_string(invoice->getTotalAmount()) + " VND?")) {
                std::cout << (billing.payInvoice(id) ? "Thanh toan thanh cong.\n" : "Thanh toan that bai.\n");
            }
        } else if (choice == 2 && pending) {
            if (confirm("Huy hoa don va phieu kham?")) {
                std::cout << (billing.cancelInvoiceAndRecord(id) ? "Da huy hoa don va phieu kham.\n"
                                                                 : "Khong the huy hoa don.\n");
            }
        } else if (choice == 3) {
            std::cout << "\n========== HOA DON VIEN PHI ==========\n";
            printInvoice(*invoice, records);
            std::cout << "=======================================\n";
        } else {
            std::cout << "Lua chon khong hop le.\n";
        }
    }
}
}

void invoiceMenu(BillingManager& billing, const MedicalRecordManager& records) {
    while (std::cin) {
        const int choice = readNumber("\n--- QUAN LY HOA DON ---\n"
            "1. Danh sach hoa don\n2. Tim kiem hoa don\n3. Chi tiet hoa don\n"
            "4. Lich su thanh toan\n0. Quay lai\nChon: ");
        if (choice == 0) return;
        if (choice == 1) listInvoices(billing, records);
        else if (choice == 2) searchInvoices(billing, records);
        else if (choice == 3) invoiceDetail(billing, records);
        else if (choice == 4) paymentHistory(billing, records);
        else std::cout << "Lua chon khong hop le.\n";
    }
}
