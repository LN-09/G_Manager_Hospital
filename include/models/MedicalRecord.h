#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <ctime>


enum class RecordStatus {
    REGISTERED,
    PENDING_PAYMENT,
    PAID_WAITING,
    EXAMINING,
    COMPLETED,
    CANCELLED
};


class MedicalRecord {
    private:
        const int id;
        int patientId;
        int doctorId;
        const std::tm createdAt;
        std::string reason;
        std::string diagnosis; //Kết quả chuẩn đoán
        RecordStatus status;
        // vector<ServiceItem> items;
    public:
        MedicalRecord();
        void startExamination();
        void addService();
        void removeService();
        long long calculateTotal() const;
        void completeExamination(std::string diagnosis);
        void cancel();
};
