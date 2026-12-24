#pragma once
// Mở rộng: sắp xếp bệnh nhân theo tên
#include <vector>
#include "models/Patient.h"

class Sorter {
public:
    std::vector<Patient> byName(std::vector<Patient> patients) const;
};
