#include "ui/ClinicConsole.h"
#include <charconv>
#include <iostream>

namespace clinicConsole {
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

int parseNumber(const std::string& text) {
    int number;
    const char* end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, number);
    if (result.ec != std::errc{} || result.ptr != end || number < 0) return -1;
    return number;
}

int readNumber(const std::string& prompt) {
    const std::string text = readLine(prompt);
    return std::cin ? parseNumber(text) : 0;
}

bool confirm(const std::string& prompt) {
    const std::string answer = readLine(prompt + " (y/n): ");
    return answer == "y" || answer == "Y";
}

const char* recordStatusText(RecordStatus status) {
    switch (status) {
    case RecordStatus::REGISTERED: return "Da tiep nhan";
    case RecordStatus::PENDING_PAYMENT: return "Cho thanh toan";
    case RecordStatus::PAID_WAITING: return "Da thanh toan, cho kham";
    case RecordStatus::EXAMINING: return "Dang kham";
    case RecordStatus::COMPLETED: return "Hoan tat";
    case RecordStatus::CANCELLED: return "Da huy";
    }
    return "";
}

void printReception(const MedicalRecord& record, const MedicalRecordManager& records) {
    const Patient* patient = records.getPatient(record.getPatientId());
    const Doctor* doctor = records.getDoctor(record.getDoctorId());
    std::cout << "Phieu kham: " << record.getId() << " | Tiep nhan: " << record.getCreatedAt()
              << " | " << recordStatusText(record.getStatus()) << '\n'
              << "Benh nhan [" << record.getPatientId() << "]: " << patient->getFullName()
              << " | SDT: " << patient->getPhone() << '\n'
              << "Bac si [" << record.getDoctorId() << "]: " << doctor->getName() << '\n'
              << "Ly do kham: " << record.getReason() << '\n';
}

void printItems(const MedicalRecord& record) {
    std::cout << "STT | Ma DV | Ten dich vu | Don gia | So luong | Thanh tien\n";
    int line = 1;
    for (const ServiceItem& item : record.getItems()) {
        std::cout << line++ << " | " << item.getServiceId() << " | " << item.getServiceName()
                  << " | " << item.getUnitCost() << " | " << item.getQuantity()
                  << " | " << item.calculateSubtotal() << '\n';
    }
    if (record.getItems().empty()) std::cout << "Chua co dich vu.\n";
}
}
