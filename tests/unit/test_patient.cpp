
#include <iostream>
#include <string>
#include <vector>

#include "models/Patient.h"
#include "managers/PatientManager.h"

static int failed = 0;
static int total = 0;

// Macro kiem tra ket qua
#define CHECK(cond)                                                   \
    do {                                                              \
        ++total;                                                      \
        if (!(cond)) {                                                \
            ++failed;                                                 \
            std::cout << "FAIL dong " << __LINE__                     \
                      << ": " #cond "\n";                             \
        }                                                             \
    } while (0)

// TEST 1: Kiem tra ID tu dong
void testAutoId() {
    PatientManager manager;

    manager.addPatient(
        "Nguyen Van A",
        "15/08/2005",
        "Nam",
        "TP HCM",
        "0901234567"
    );

    manager.addPatient(
        "Tran Van B",
        "20/10/2004",
        "Nam",
        "Dong Nai",
        "0912345678"
    );

    CHECK(manager.getPatients().size() == 2);
    CHECK(manager.getPatients()[0].getId() == 1);
    CHECK(manager.getPatients()[1].getId() == 2);
}

// TEST 2: Tim kiem benh nhan
void testFindPatient() {
    PatientManager manager;

    manager.addPatient(
        "Nguyen Van A",
        "15/08/2005",
        "Nam",
        "TP HCM",
        "0901234567"
    );

    manager.addPatient(
        "Tran Van B",
        "20/10/2004",
        "Nam",
        "Dong Nai",
        "0912345678"
    );

    std::vector<Patient*> result =
        manager.findPatientsByKeyWord("Nguyen Van A");

    CHECK(result.size() == 1);
    CHECK(result.size() == 1 && result[0]->getId() == 1);

    result = manager.findPatientsByKeyWord("KhongTonTai");

    CHECK(result.empty());
}

// TEST 3: Cap nhat benh nhan
void testUpdatePatient() {
    PatientManager manager;

    manager.addPatient(
        "Nguyen Van A",
        "15/08/2005",
        "Nam",
        "TP HCM",
        "0901234567"
    );

    const int id = manager.getPatients()[0].getId();

    CHECK(manager.updatePatient(
        id,
        "Nguyen Van A Moi",
        "15/08/2005",
        "Nam",
        "Ha Noi",
        "0987654321"
    ));

    CHECK(manager.getPatients()[0].getFullName() == "Nguyen Van A Moi");
    CHECK(manager.getPatients()[0].getAddress() == "Ha Noi");
    CHECK(manager.getPatients()[0].getPhone() == "0987654321");
}

// TEST 4: Khong cap nhat benh nhan khong ton tai
void testUpdateNotFound() {
    PatientManager manager;

    manager.addPatient(
        "Nguyen Van A",
        "15/08/2005",
        "Nam",
        "TP HCM",
        "0901234567"
    );

    CHECK(!manager.updatePatient(
        999,
        "Tran Van B",
        "20/10/2004",
        "Nam",
        "Dong Nai",
        "0912345678"
    ));

    // Du lieu benh nhan cu phai duoc giu nguyen
    CHECK(manager.getPatients()[0].getFullName() == "Nguyen Van A");
    CHECK(manager.getPatients()[0].getId() == 1);
}

// TEST 5: ID khong thay doi sau khi cap nhat
void testIdAfterUpdate() {
    PatientManager manager;

    manager.addPatient(
        "Nguyen Van A",
        "15/08/2005",
        "Nam",
        "TP HCM",
        "0901234567"
    );

    const int oldId = manager.getPatients()[0].getId();

    manager.updatePatient(
        oldId,
        "Nguyen Van A Moi",
        "15/08/2005",
        "Nam",
        "Ha Noi",
        "0987654321"
    );

    CHECK(manager.getPatients()[0].getId() == oldId);
}

// MAIN
int main() {
    std::cout << "\n===== PATIENT MODULE TEST =====\n\n";

    testAutoId();
    testFindPatient();
    testUpdatePatient();
    testUpdateNotFound();
    testIdAfterUpdate();

    std::cout << "\n===== TEST RESULT =====\n";
    std::cout << (total - failed) << "/" << total
              << " kiem tra dat\n";

    std::cout << "Passed: " << total - failed << "\n";
    std::cout << "Failed: " << failed << "\n";

    if (failed == 0) {
        std::cout << "\nALL TESTS PASSED!\n";
    } else {
        std::cout << "\nSOME TESTS FAILED!\n";
    }

    return failed == 0 ? 0 : 1;
}
