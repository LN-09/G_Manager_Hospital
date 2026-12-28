// Unit test phan he Dich vu y te (khong can thu vien ngoai)
#include <iostream>
#include <stdexcept>
#include "managers/ServiceManager.h"
#include "services/Consultation.h"
#include "services/ImagingService.h"
#include "services/LaboratoryTest.h"

static int failed = 0;
static int total = 0;

#define CHECK(cond)                                                   \
    do {                                                              \
        ++total;                                                      \
        if (!(cond)) {                                                \
            ++failed;                                                 \
            std::cout << "FAIL dong " << __LINE__ << ": " #cond "\n"; \
        }                                                             \
    } while (0)

template <class F>
bool throwsInvalid(F f) {
    try {
        f();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

void testAutoId() {
    ServiceManager m;
    CHECK(m.addService<Consultation>("Kham", 150000, 0) == 1);
    CHECK(m.addService<LaboratoryTest>("Mau", 30000, 5) == 2);
    CHECK(m.addService<ImagingService>("Sieu am", 200000, 50000) == 3);
    CHECK(m.findById(2) != nullptr && m.findById(2)->getId() == 2);
    CHECK(m.findById(0) == nullptr);
    CHECK(m.findById(99) == nullptr);
}

void testFailedAddKeepsNextId() {
    ServiceManager m;
    CHECK(throwsInvalid([&] { m.addService<Consultation>("", 150000, 0); }));
    CHECK(throwsInvalid([&] { m.addService<Consultation>("Kham", -1, 0); }));
    CHECK(throwsInvalid([&] { m.addService<Consultation>("Kham", 150000, -1); }));
    CHECK(throwsInvalid([&] { m.addService<LaboratoryTest>("Mau", 30000, 0); }));
    CHECK(throwsInvalid([&] { m.addService<ImagingService>("X-quang", 0, 0); }));
    CHECK(m.addService<Consultation>("Kham", 150000, 0) == 1);
}

void testPolymorphicCost() {
    ServiceManager m;
    m.addService<Consultation>("Kham da lieu", 150000, 50000);
    m.addService<LaboratoryTest>("Mau", 30000, 5);
    m.addService<ImagingService>("Sieu am", 200000, 50000);
    CHECK(m.findById(1)->calculateCost() == 200000);
    CHECK(m.findById(2)->calculateCost() == 150000);
    CHECK(m.findById(3)->calculateCost() == 250000);
}

void testUpdate() {
    ServiceManager m;
    const int id = m.addService<LaboratoryTest>("Mau", 30000, 5);
    CHECK(m.updateService(id, "Mau moi", 40000, 6));
    CHECK(m.findById(id)->getName() == "Mau moi");
    CHECK(m.findById(id)->calculateCost() == 240000);
    CHECK(!m.updateService(id, "Sai", 50000, 0));
    CHECK(m.findById(id)->getName() == "Mau moi");  // du lieu cu giu nguyen
    CHECK(m.findById(id)->getBasePrice() == 40000);
    CHECK(!m.updateService(99, "A", 1000, 1));
}

void testDeactivate() {
    ServiceManager m;
    const int id = m.addService<Consultation>("Kham", 150000, 0);
    CHECK(m.findById(id)->isActive());
    CHECK(m.deactivateService(id));
    CHECK(m.findById(id) != nullptr);  // khong xoa lich su
    CHECK(!m.findById(id)->isActive());
    CHECK(!m.deactivateService(id));
    CHECK(!m.deactivateService(99));
    CHECK(m.addService<Consultation>("Kham 2", 150000, 0) == 2);  // khong cap lai ID
}

int main() {
    testAutoId();
    testFailedAddKeepsNextId();
    testPolymorphicCost();
    testUpdate();
    testDeactivate();
    std::cout << (total - failed) << "/" << total << " kiem tra dat\n";
    return failed == 0 ? 0 : 1;
}
