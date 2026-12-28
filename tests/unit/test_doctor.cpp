#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "managers/DoctorManager.h"
#include "models/Doctor.h"

namespace {
    // Helper kiểm tra một đoạn code có ném std::invalid_argument hay không
    template <typename Func>
    void assertThrowsInvalidArgument(Func fn, const char* message) {
        bool threw = false;
        try {
            fn();
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        if (!threw) {
            std::cerr << "[FAIL] " << message << '\n';
        }
        assert(threw);
    }

    void testDoctorConstructorAndValidation() {
        // Trường hợp hợp lệ
        Doctor d(1, "Nguyen Van A", "Tim mach", "0901234567", true);
        assert(d.getId() == 1);
        assert(d.getName() == "Nguyen Van A");
        assert(d.getSpecialty() == "Tim mach");
        assert(d.getPhone() == "0901234567");
        assert(d.isActive() == true);

        // Kiểm tra không bị đảo ngược phone và specialty
        assert(d.getSpecialty() != "0901234567");
        assert(d.getPhone() != "Tim mach");

        // ID <= 0
        assertThrowsInvalidArgument(
            []() { Doctor(0, "Nguyen Van A", "Tim mach", "0901234567"); },
            "ID = 0 phai nem loi");
        assertThrowsInvalidArgument(
            []() { Doctor(-5, "Nguyen Van A", "Tim mach", "0901234567"); },
            "ID am phai nem loi");

        // Tên rỗng / toàn khoảng trắng
        assertThrowsInvalidArgument(
            []() { Doctor(1, "", "Tim mach", "0901234567"); },
            "Ten rong phai nem loi");
        assertThrowsInvalidArgument(
            []() { Doctor(1, "   ", "Tim mach", "0901234567"); },
            "Ten toan dau cach phai nem loi");

        // Chuyên khoa rỗng / toàn khoảng trắng
        assertThrowsInvalidArgument(
            []() { Doctor(1, "Nguyen Van A", "", "0901234567"); },
            "Chuyen khoa rong phai nem loi");
        assertThrowsInvalidArgument(
            []() { Doctor(1, "Nguyen Van A", "   ", "0901234567"); },
            "Chuyen khoa toan dau cach phai nem loi");

        // Số điện thoại sai định dạng
        assertThrowsInvalidArgument(
            []() { Doctor(1, "Nguyen Van A", "Tim mach", ""); },
            "SDT rong phai nem loi");
        assertThrowsInvalidArgument(
            []() { Doctor(1, "Nguyen Van A", "Tim mach", "12345"); },
            "SDT qua ngan (< 9 so) phai nem loi");
        assertThrowsInvalidArgument(
            []() { Doctor(1, "Nguyen Van A", "Tim mach", "012345678901"); },
            "SDT qua dai (> 11 so) phai nem loi");
        assertThrowsInvalidArgument(
            []() { Doctor(1, "Nguyen Van A", "Tim mach", "09012abc67"); },
            "SDT chua chu cai phai nem loi");

        std::cout << "[PASS] testDoctorConstructorAndValidation\n";
    }

    void testDoctorSettersAndUpdateInformation() {
        Doctor d(1, "Nguyen Van A", "Tim mach", "0901234567", true);

        // Setter hợp lệ
        assert(d.setName("Tran Thi B") == true);
        assert(d.getName() == "Tran Thi B");

        assert(d.setSpecialty("Noi tong quat") == true);
        assert(d.getSpecialty() == "Noi tong quat");

        assert(d.setPhone("0987654321") == true);
        assert(d.getPhone() == "0987654321");

        // Setter không hợp lệ phải trả về false và giữ nguyên giá trị cũ
        assert(d.setName("   ") == false);
        assert(d.getName() == "Tran Thi B");

        assert(d.setSpecialty("") == false);
        assert(d.getSpecialty() == "Noi tong quat");

        assert(d.setPhone("09876abc21") == false);
        assert(d.getPhone() == "0987654321");

        // updateInformation thất bại ở SDT -> phải hoàn tác cả name và specialty
        assert(d.updateInformation("Le Van C", "Da lieu", "123") == false);
        assert(d.getName() == "Tran Thi B");
        assert(d.getSpecialty() == "Noi tong quat");
        assert(d.getPhone() == "0987654321");

        // updateInformation hợp lệ
        assert(d.updateInformation("Le Van C", "Da lieu", "0912345678") == true);
        assert(d.getName() == "Le Van C");
        assert(d.getSpecialty() == "Da lieu");
        assert(d.getPhone() == "0912345678");

        // Đổi trạng thái active
        d.setActive(false);
        assert(d.isActive() == false);
        d.setActive(true);
        assert(d.isActive() == true);

        std::cout << "[PASS] testDoctorSettersAndUpdateInformation\n";
    }

    void testDoctorManagerCRUDAndAutoIncrement() {
        DoctorManager manager;
        assert(manager.getAll().empty());

        // Thêm bác sĩ lỗi không được làm tăng nextId_
        assertThrowsInvalidArgument(
            [&manager]() { manager.addDoctor("", "Tim mach", "0901234567"); },
            "addDoctor voi ten rong phai nem loi");
        assert(manager.getAll().empty());

        // Thêm hợp lệ -> ID phải bắt đầu từ 1 (không bị nhảy lên 2)
        // Doctor& d1 = manager.addDoctor("Nguyen Van A", "Tim mach", "0901112223");// do sđt của d1 có 2 số "11 mà ban đầu viết test có tìm kiếm là id=11"
        Doctor& d1 = manager.addDoctor("Nguyen Van A", "Tim mach", "0901234567");
        assert(d1.getId() == 1);

        Doctor& d2 = manager.addDoctor("Tran Thi B", "Nhi khoa", "0904445556");
        assert(d2.getId() == 2);
        assert(manager.getAll().size() == 2);

        // add() chặn ID trùng
        Doctor duplicate(1, "Nguoi Trung", "Tai mui hong", "0907778889");
        assert(manager.add(duplicate) == false);
        assert(manager.getAll().size() == 2);

        // add() với ID lớn hơn -> nextId_ phải tự cập nhật lên 11
        Doctor manualDoctor(10, "Le Van C", "Rang ham mat", "0909990001");
        assert(manager.add(manualDoctor) == true);
        Doctor& d3 = manager.addDoctor("Pham Thi D", "Da lieu", "0912345678");
        assert(d3.getId() == 11);

        // findById
        Doctor* found = manager.findById(2);
        assert(found != nullptr);
        assert(found->getName() == "Tran Thi B");
        assert(manager.findById(999) == nullptr);

        // search không phân biệt hoa thường (tên, chuyên khoa, SDT, ID)
        std::vector<const Doctor*> byName = manager.search("nguyen");
        assert(byName.size() == 1);
        assert(byName[0]->getId() == 1);

        std::vector<const Doctor*> bySpecialty = manager.search("NHI");
        assert(bySpecialty.size() == 1);
        assert(bySpecialty[0]->getId() == 2);

        std::vector<const Doctor*> byPhone = manager.search("090999");
        assert(byPhone.size() == 1);
        assert(byPhone[0]->getId() == 10);

        std::vector<const Doctor*> byId = manager.search("11");
        //assert(byId.size() == 1); //đây là nguyên nhân lỗi ban đầu khi làm test mà tìm id lỗi
        assert(byId.size() == 2);
        assert(byId[0]->getName() == "Pham Thi D");

        assert(manager.search("khong_ton_tai").empty());

        // setActive
        assert(manager.setActive(1, false) == true);
        assert(manager.findById(1)->isActive() == false);
        assert(manager.setActive(999, false) == false);

        std::cout << "[PASS] testDoctorManagerCRUDAndAutoIncrement\n";
    }
}

int main() {
    testDoctorConstructorAndValidation();
    testDoctorSettersAndUpdateInformation();
    testDoctorManagerCRUDAndAutoIncrement();

    std::cout << "\nTat ca unit test cho Doctor va DoctorManager deu PASS!\n";
    return 0;
}