#pragma once
#include "managers/MedicalRecordManager.h"

namespace clinicConsole {
std::string readLine(const std::string& prompt);
int parseNumber(const std::string& text);
int readNumber(const std::string& prompt);
bool confirm(const std::string& prompt);
const char* recordStatusText(RecordStatus status);
void printReception(const MedicalRecord& record, const MedicalRecordManager& records);
void printItems(const MedicalRecord& record);
}
