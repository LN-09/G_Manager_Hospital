
#pragma once

#include <string>

class Patient {
private:
    // Thông tin cơ bản của bệnh nhân
    int id;
    std::string fullName;
    std::string birthDate;
    std::string gender;
    std::string address;
    std::string phone;

public:
    // Constructor: Khởi tạo thông tin bệnh nhân
    Patient(
        std::string fullName,
        std::string birthDate,
        std::string gender,
        std::string address,
        std::string phone
    );

    // Destructor: Hủy đối tượng bệnh nhân
    ~Patient();

    // Setter: Gán mã ID cho bệnh nhân
    void setId(int id);

    // Getter: Lấy mã ID của bệnh nhân
    int getId() const;

    // Getter: Lấy họ tên bệnh nhân
    std::string getFullName() const;
    // Getter: Lấy ngày sinh bệnh nhân
    std::string getBirthDate() const;
    // Getter: Lấy giới tính bệnh nhân
    std::string getGender() const;
    // Getter: Lấy địa chỉ bệnh nhân
    std::string getAddress() const;
    // Getter: Lấy số điện thoại bệnh nhân
    std::string getPhone() const;

    // Kiểm tra ngày sinh hợp lệ
    bool isValidBirthDate(const std::string& birthDate) const;
    // Kiểm tra giới tính hợp lệ
    bool isValidGender(const std::string& gender) const;
    // Kiểm tra số điện thoại có hợp lệ hay không
    bool isValidPhone(const std::string& phone) const;

    // Cập nhật thông tin bệnh nhân
    // Trả về true nếu cập nhật thành công, false nếu dữ liệu không hợp lệ
    bool updateInformation(
        std::string fullName,
        std::string birthDate,
        std::string gender,
        std::string address,
        std::string phone
    );
};
