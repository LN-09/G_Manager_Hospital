#pragma once
// Dữ liệu mẫu 5-10 đối tượng, đủ 4 loại dịch vụ
#include "managers/PatientManager.h"
#include "managers/DoctorManager.h"
#include "managers/ServiceCatalog.h"

void loadSampleData(PatientManager& patients, DoctorManager& doctors, ServiceCatalog& catalog);
