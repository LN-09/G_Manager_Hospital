#include "managers/ClinicTime.h"
#include <ctime>

std::string currentDateTime() {
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);
    if (!local) return {};

    char text[20];
    if (!std::strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", local)) return {};
    return text;
}
