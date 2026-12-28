
#include "models/Patient.h"
#include <cctype>
#include <stdexcept>

// Constructor: Khởi tạo thông tin bệnh nhân
Patient::Patient(
    std::string fullName,
    std::string birthDate,
    std::string gender,
    std::string address,
    std::string phone
) {
    // Kiểm tra các thông tin có bị bỏ trống hay không
    if (fullName.empty() || birthDate.empty() ||
        gender.empty() || address.empty() || phone.empty()) {

        throw std::invalid_argument(
            "Thong tin benh nhan khong duoc de trong"
        );
    }
    //kiểm tra ngày sinh
    if (!isValidBirthDate(birthDate)) {
        throw std::invalid_argument(
            "Ngay sinh khong hop le. Dinh dang: dd/MM/yyyy"
        );
    }
    // kiểm tra giối tính
    if (!isValidGender(gender)) {
        throw std::invalid_argument(
            "Gioi tinh phai la Nam, Nu hoac Khac"
        );
    }
    // Kiểm tra số điện thoại trước khi tạo bệnh nhân
    if (!isValidPhone(phone)) {
        throw std::invalid_argument(
            "So dien thoai khong hop le"
        );
    }

    // ID ban đầu bằng 0, PatientManager sẽ cấp ID sau
    this->id = 0;
    // Gán thông tin cho bệnh nhân
    this->fullName = fullName;
    this->birthDate = birthDate;
    this->gender = gender;
    this->address = address;
    this->phone = phone;
}

// Destructor: Hủy đối tượng bệnh nhân
Patient::~Patient() {
}

// Setter: Gán ID cho bệnh nhân
void Patient::setId(int id) {
    this->id = id;
}

// Getter: Lấy ID bệnh nhân
int Patient::getId() const {
    return id;
}
// Getter: Lấy họ tên bệnh nhân
std::string Patient::getFullName() const {
    return fullName;
}
// Getter: Lấy ngày sinh bệnh nhân
std::string Patient::getBirthDate() const {
    return birthDate;
}
// Getter: Lấy giới tính bệnh nhân
std::string Patient::getGender() const {
    return gender;
}
// Getter: Lấy địa chỉ bệnh nhân
std::string Patient::getAddress() const {
    return address;
}
// Getter: Lấy số điện thoại bệnh nhân
std::string Patient::getPhone() const {
    return phone;
}

// Cập nhật thông tin bệnh nhân
// Trả về false nếu dữ liệu không hợp lệ
// Trả về true nếu cập nhật thành công
bool Patient::updateInformation(
    std::string fullName,
    std::string birthDate,
    std::string gender,
    std::string address,
    std::string phone
) {

    // Kiểm tra các thông tin có bị bỏ trống hay không
    if (fullName.empty() || birthDate.empty() ||
        gender.empty() || address.empty() || phone.empty()) {

        return false;
    }
    //kiểm tra ngày sinh
    if (!isValidBirthDate(birthDate)) {
        return false;
    }
    //kiểm tra giưới tính
    if (!isValidGender(gender)) {
        return false;
    }
    // Kiểm tra số điện thoại
    if (!isValidPhone(phone)) {
        return false;
    }

    // Chỉ cập nhật sau khi toàn bộ dữ liệu hợp lệ
    this->fullName = fullName;
    this->birthDate = birthDate;
    this->gender = gender;
    this->address = address;
    this->phone = phone;

    return true;
}






// Kiểm tra số điện thoại
// Điều kiện: Có đúng 10 chữ số và chữ số đầu tiên là 0
bool Patient::isValidPhone(const std::string& phone) const {

    // Kiểm tra độ dài và ký tự đầu tiên
    if (phone.length() != 10 || phone[0] != '0') {
        return false;
    }

    // Kiểm tra từng ký tự có phải chữ số hay không
    for (char c : phone) {
        if (c < '0' || c > '9') {
            return false;
        }
    }

    return true;
}

// Kiểm tra ngày sinh theo định dạng dd/MM/yyyy
// Kiểm tra ngày sinh theo định dạng dd/MM/yyyy
bool Patient::isValidBirthDate(const std::string& birthDate) const {

    // Kiểm tra định dạng dd/MM/yyyy
    if (birthDate.length() != 10 ||
        birthDate[2] != '/' ||
        birthDate[5] != '/') {
        return false;
    }

    // Lấy ngày, tháng, năm
    int day = std::stoi(birthDate.substr(0, 2));
    int month = std::stoi(birthDate.substr(3, 2));
    int year = std::stoi(birthDate.substr(6, 4));

    // Kiểm tra năm và tháng
    if (year <= 0 || month < 1 || month > 12) {
        return false;
    }

    // Xác định số ngày trong tháng
    int maxDay;

    if (month == 2) {
        maxDay = 29;
    }
    else if (month == 4 || month == 6 ||
             month == 9 || month == 11) {
        maxDay = 30;
    }
    else {
        maxDay = 31;
    }

    // Kiểm tra ngày
    if (day < 1 || day > maxDay) {
        return false;
    }

    return true;
}

// Chỉ chấp nhận Nam, Nữ hoặc Khác
bool Patient::isValidGender(const std::string& gender) const {
    return gender == "Nam" ||
           gender == "Nữ" ||
           gender == "Khác";
}