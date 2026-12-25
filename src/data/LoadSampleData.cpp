#include "data/LoadSampleData.h"
#include "services/ExaminationService.h"
#include "services/ImagingService.h"
#include "services/LabTestService.h"
#include "services/ProcedureService.h"

void loadSampleData(PatientManager& patients, DoctorManager& doctors, ServiceCatalog& catalog) {
    (void)patients;
    (void)doctors;
    catalog.add(std::make_unique<ExaminationService>("DV01", "Kham tong quat", 150000, 50000));
    catalog.add(std::make_unique<LabTestService>("DV02", "Xet nghiem mau", 80000, 20000));
    catalog.add(std::make_unique<ImagingService>("DV03", "X-quang phoi", 120000, 30000));
    catalog.add(std::make_unique<ProcedureService>("DV04", "Khau vet thuong", 200000, 1.5));
    catalog.add(std::make_unique<LabTestService>("DV05", "Xet nghiem nuoc tieu", 60000, 10000));
}
