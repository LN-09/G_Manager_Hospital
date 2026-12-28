# THIẾT KẾ TỔNG QUAN HỆ THỐNG QUẢN LÝ PHÒNG KHÁM – MVP

**Học phần:** Lập trình hướng đối tượng (C++)  
**Phạm vi:** 5 phân hệ nghiệp vụ đã thống nhất.  
**Hình thức:** UML Class Diagram theo phong cách ERD, không yêu cầu cơ sở dữ liệu.

## 1. Mục tiêu và phạm vi

Xây dựng chương trình Console quản lý hoạt động từ tiếp nhận bệnh nhân, phân công bác sĩ, chọn dịch vụ và thanh toán viện phí trước khi bắt đầu khám, đến ghi nhận kết quả và hoàn tất khám. Hệ thống ưu tiên đóng gói, quan hệ lớp, kế thừa và đa hình theo YC1–YC3 của đồ án.

| STT | Phân hệ | Các chức năng MVP |
|---:|---|---|
| 1 | Quản lý bệnh nhân | Thêm, danh sách, chi tiết, cập nhật, tìm kiếm theo mã, tên, số điện thoại. |
| 2 | Quản lý bác sĩ | Thêm, danh sách, cập nhật, tìm kiếm theo mã, tên, chuyên khoa, trạng thái hoạt động. |
| 3 | Quản lý dịch vụ y tế | Thêm, danh sách, cập nhật thông tin và giá, ngừng cung cấp, tính phí theo loại dịch vụ. |
| 4 | Tiếp nhận và phiếu khám | Tiếp nhận bệnh nhân mới hoặc cũ, tạo phiếu, chọn bác sĩ, lý do khám, thêm/bỏ dịch vụ trước khi lập hóa đơn, tổng viện phí, chi tiết, hủy khi chưa thanh toán; chỉ bắt đầu khám sau thanh toán và ghi nhận chẩn đoán khi hoàn tất. |
| 5 | Hóa đơn và thanh toán | Lập hóa đơn trước khi khám, xem chi tiết và tổng tiền, xác nhận thanh toán, mở quyền bắt đầu khám, in hóa đơn Console, tra cứu hóa đơn đã thanh toán. |

Không đưa lịch hẹn, đơn thuốc, kho thuốc, tài khoản, bảo hiểm y tế hoặc TUI vào phạm vi MVP này. Quy trình thanh toán trước áp dụng cho khám thông thường trong mô hình đồ án, không mô phỏng cấp cứu hoặc quy trình y tế thực tế.

## 2. Sơ đồ lớp nghiệp vụ tổng quan

```mermaid
classDiagram
    direction TB

    class Patient["Patient (Bệnh nhân)"]
    class Doctor["Doctor (Bác sĩ)"]
    class MedicalService["MedicalService (Dịch vụ y tế)"]
    class Consultation["Consultation (Dịch vụ khám bệnh)"]
    class LaboratoryTest["LaboratoryTest (Dịch vụ xét nghiệm)"]
    class ImagingService["ImagingService (Dịch vụ chẩn đoán hình ảnh)"]
    class MedicalRecord["MedicalRecord (Phiếu khám)"]
    class ServiceItem["ServiceItem (Chi tiết dịch vụ)"]
    class Invoice["Invoice (Hóa đơn)"]

    class Patient {
        -int id
        -string fullName
        -string birthDate
        -string gender
        -string phone
        -string address
        +updateInformation()
    }
    class Doctor {
        -int id
        -string fullName
        -string specialty
        -string phone
        -bool active
        +updateInformation()
        +setActive()
        +isActive() bool
    }
    class MedicalService {
        <<abstract>>
        -int id
        -string name
        -long long basePrice
        -bool active
        +calculateCost() long long*
        +updateInformation()
        +setActive()
        +isActive() bool
    }
    class Consultation {
        -long long specialtyFee
        +calculateCost() long long
    }
    class LaboratoryTest {
        -int testCount
        +calculateCost() long long
    }
    class ImagingService {
        -long long technicalFee
        +calculateCost() long long
    }
    class MedicalRecord {
        -int id
        -int patientId
        -int doctorId
        -string createdAt
        -string reason
        -string diagnosis
        -RecordStatus status
        -ServiceItem[] items
        +startExamination()
        +addService()
        +removeService()
        +calculateTotal() long long
        +completeExamination(diagnosis)
        +cancel()
    }
    class ServiceItem {
        -int serviceId
        -string serviceName
        -long long unitCost
        -int quantity
        +calculateSubtotal() long long
    }
    class Invoice {
        -int id
        -int medicalRecordId
        -string createdAt
        -long long totalAmount
        -string paidAt
        -InvoiceStatus status
        +isPaid() bool
    }

    MedicalService <|-- Consultation
    MedicalService <|-- LaboratoryTest
    MedicalService <|-- ImagingService

    Patient "1" -- "0..*" MedicalRecord : bệnh nhân
    Doctor "1" -- "0..*" MedicalRecord : phụ trách
    MedicalRecord "1" *-- "0..*" ServiceItem : sở hữu
    MedicalService "1" -- "0..*" ServiceItem : nguồn dịch vụ
    MedicalRecord "1" -- "0..1" Invoice : phát sinh
```

**Quy ước UML:** Dấu `-` biểu thị private, `+` biểu thị public, `#` biểu thị protected. Tam giác rỗng thể hiện kế thừa; hình thoi đặc thể hiện Composition; `1`, `0..1`, `0..*` thể hiện số lượng liên kết.

Sơ đồ biểu diễn thuộc tính và phương thức chính, không liệt kê toàn bộ constructor, destructor, getter hoặc tham số chi tiết. Các phương thức đọc dữ liệu cần dùng `const` khi triển khai. Hai kiểu trạng thái là enum class, không tính vào số lớp nghiệp vụ.

## 3. Mô tả chi tiết 9 lớp nghiệp vụ

### 3.1. Patient (Bệnh nhân)

**Vai trò:** Đại diện cho một người đến khám. Một bệnh nhân có thể khám nhiều lần nhưng chỉ cần một hồ sơ thông tin cá nhân.

| Thuộc tính | Kiểu dự kiến | Ý nghĩa |
|---|---|---|
| `id` | int | ID bệnh nhân duy nhất, số nguyên dương tự tăng, ví dụ 1, 2, 3. |
| `fullName` | string | Họ và tên. |
| `birthDate` | string | Ngày sinh, thống nhất YYYY-MM-DD. |
| `gender` | string | Giới tính theo danh mục lựa chọn. |
| `phone` | string | Số điện thoại, giữ số 0 đầu. |
| `address` | string | Địa chỉ liên hệ. |

Phương thức: constructor hợp lệ, các getter chỉ đọc, `updateInformation(...)` cập nhật dữ liệu sau khi kiểm tra.

Quy tắc: ID là số nguyên dương do PatientManager tự cấp, không trùng; tên không rỗng; ngày sinh hợp lệ, không ở tương lai; số điện thoại đúng định dạng đã thống nhất. Mã không được đổi sau khi tạo. Không xóa hồ sơ có lịch sử khám; chức năng xóa không thuộc MVP.

**Quan hệ:** một Patient (Bệnh nhân) liên kết 0 hoặc nhiều MedicalRecord (Phiếu khám). Không cần lưu danh sách phiếu khám trùng lặp trong Patient; có thể truy vấn theo patientId từ lớp quản lý phiếu khám.

### 3.2. Doctor (Bác sĩ)

**Vai trò:** Đại diện bác sĩ có thể được phân công phụ trách phiếu khám.

| Thuộc tính | Kiểu dự kiến | Ý nghĩa |
|---|---|---|
| `id` | int | ID bác sĩ duy nhất, số nguyên dương tự tăng. |
| `fullName` | string | Họ và tên. |
| `specialty` | string | Chuyên khoa, ví dụ Nội tổng quát. |
| `phone` | string | Số điện thoại. |
| `active` | bool | Đang hoạt động hoặc đã ngừng hoạt động. |

Phương thức: constructor, getter, `updateInformation(...)`, `setActive(bool)`, `isActive() const`.

Quy tắc: ID là số nguyên dương duy nhất do DoctorManager tự cấp; tên và chuyên khoa hợp lệ; bác sĩ ngừng hoạt động không được chọn cho lượt khám mới, nhưng vẫn xuất hiện trong lịch sử. Không xóa bác sĩ có phiếu khám liên quan.

**Quan hệ:** một Doctor (Bác sĩ) phụ trách 0 hoặc nhiều MedicalRecord (Phiếu khám). MVP không quản lý lịch làm việc hoặc kiểm tra trùng lịch.

### 3.3. MedicalService (Dịch vụ y tế – lớp trừu tượng)

**Vai trò:** Lớp cha định nghĩa dữ liệu chung và hợp đồng tính chi phí cho mọi loại dịch vụ.

| Thuộc tính | Kiểu dự kiến | Ý nghĩa |
|---|---|---|
| `id` | int | ID dịch vụ duy nhất, số nguyên dương tự tăng (dùng chung cho cả ba loại dịch vụ). |
| `name` | string | Tên dịch vụ cụ thể. |
| `basePrice` | long long | Giá cơ bản hoặc đơn giá mỗi chỉ số (tùy lớp con), tính bằng đồng. |
| `active` | bool | Cho phép chọn dịch vụ mới hay không. |

Phương thức chính:

- `calculateCost() const`: hàm thuần ảo tính giá một lần sử dụng dịch vụ.
- Các getter chỉ đọc và phương thức cập nhật có kiểm tra điều kiện.
- `setActive(bool)`, `isActive() const`.
- Virtual destructor để hủy đối tượng qua con trỏ lớp cha an toàn.

**Abstract Class (lớp trừu tượng)** là lớp có ít nhất một hàm thuần ảo chưa được ghi đè đầy đủ. Không thể khởi tạo trực tiếp đối tượng của lớp đó. Trong C++, không cần từ khóa abstract; dùng cú pháp virtual và = 0.

Ví dụ minh họa:

```cpp
class MedicalService {
public:
    virtual long long calculateCost() const = 0;
    virtual ~MedicalService() = default;
};
```

`MedicalService service;` sẽ lỗi biên dịch. Tuy nhiên, `MedicalService* service = nullptr;` hợp lệ; con trỏ có thể trỏ tới đối tượng thuộc lớp con. Đoạn khai báo trên chỉ minh họa cơ chế abstract, chưa phải toàn bộ mã nguồn class.

### 3.4. Consultation (Dịch vụ khám bệnh)

**Vai trò:** Là một MedicalService (Dịch vụ y tế), đại diện cho dịch vụ bác sĩ thăm khám.

Thuộc tính kế thừa: id, name, basePrice, active (truy cập qua các phương thức của lớp cha). Thuộc tính riêng:

| Thuộc tính | Kiểu | Ý nghĩa |
|---|---|---|
| `specialtyFee` | long long | Phụ phí chuyên khoa, từ 0 đồng trở lên. |

Ghi đè `calculateCost() const override`.

**Công thức giả định:** giá một lượt khám = basePrice + specialtyFee.

| Mã | Dịch vụ | Giá cơ bản | Phụ phí | Tổng (đồng) |
|---|---|---:|---:|---:|
| 1 | Khám tổng quát | 150.000 | 0 | 150.000 |
| 2 | Khám tim mạch | 150.000 | 100.000 | 250.000 |
| 3 | Khám da liễu | 150.000 | 50.000 | 200.000 |

Chuyên khoa của bác sĩ và phụ phí của dịch vụ là hai dữ liệu khác nhau. Trong MVP, phụ phí cấu hình theo từng dịch vụ, không tự suy ra từ bác sĩ.

### 3.5. LaboratoryTest (Dịch vụ xét nghiệm)

**Vai trò:** Là một MedicalService (Dịch vụ y tế), đại diện cho dịch vụ xét nghiệm đơn lẻ hoặc gói nhiều chỉ số.

| Thuộc tính riêng | Kiểu | Ý nghĩa |
|---|---|---|
| `testCount` | int | Số chỉ số trong một gói, phải lớn hơn 0. |

Ghi đè `calculateCost() const override`.

**Công thức giả định:** giá một gói = basePrice × testCount. Ở lớp này, basePrice là đơn giá một chỉ số.

| Mã | Dịch vụ | Đơn giá | Số chỉ số | Tổng (đồng) |
|---|---|---:|---:|---:|
| 4 | Gói xét nghiệm máu | 30.000 | 5 | 150.000 |
| 5 | Gói chức năng gan | 50.000 | 3 | 150.000 |
| 6 | Gói chức năng thận | 40.000 | 4 | 160.000 |

Số chỉ số xét nghiệm khác số lần sử dụng dịch vụ trong phiếu khám. Ví dụ một gói 5 chỉ số có giá 150.000 đồng; nếu ghi nhận hai gói, thành tiền là 300.000 đồng.

### 3.6. ImagingService (Dịch vụ chẩn đoán hình ảnh)

**Vai trò:** Là một MedicalService (Dịch vụ y tế), đại diện cho dịch vụ sử dụng thiết bị chẩn đoán hình ảnh.

| Thuộc tính riêng | Kiểu | Ý nghĩa |
|---|---|---|
| `technicalFee` | long long | Phụ phí kỹ thuật, từ 0 đồng trở lên. |

Ghi đè `calculateCost() const override`.

**Công thức giả định:** giá một lượt = basePrice + technicalFee.

| Mã | Dịch vụ | Giá cơ bản | Phụ phí | Tổng (đồng) |
|---|---|---:|---:|---:|
| 7 | Siêu âm | 200.000 | 50.000 | 250.000 |
| 8 | Chụp X-quang | 250.000 | 50.000 | 300.000 |
| 9 | Chụp CT | 800.000 | 200.000 | 1.000.000 |

Consultation và ImagingService đều dùng phép cộng, nhưng phụ phí có ý nghĩa nghiệp vụ khác nhau. LaboratoryTest sử dụng phép nhân, thể hiện rõ việc gọi những cách tính khác nhau qua cùng giao diện lớp cha.

**Lưu ý:** Các công thức, danh mục và giá trên chỉ là dữ liệu giả định học tập, không phải quy định hay biểu giá y tế thực tế. Giá phải dương, phụ phí không âm và số lượng phải trong giới hạn hợp lý để tránh tràn số. Khi cập nhật, mọi dữ liệu phải tiếp tục hợp lệ.

### 3.7. MedicalRecord (Phiếu khám)

**Vai trò:** Đối tượng trung tâm kết nối bệnh nhân, bác sĩ và dịch vụ được sử dụng trong một lượt khám.

| Thuộc tính | Kiểu dự kiến | Ý nghĩa |
|---|---|---|
| `id` | int | ID phiếu khám duy nhất, số nguyên dương tự tăng. |
| `patientId` | int | ID bệnh nhân đã tồn tại (tham chiếu Patient.id). |
| `doctorId` | int | ID bác sĩ được phân công (tham chiếu Doctor.id). |
| `createdAt` | string | Thời điểm tiếp nhận. |
| `reason` | string | Lý do khám do người dùng ghi nhận. |
| `diagnosis` | string | Kết quả chẩn đoán, ban đầu rỗng; ghi nhận một lần khi hoàn tất khám. |
| `status` | RecordStatus | Trạng thái của lượt khám. |
| `items` | vector<ServiceItem> | Danh sách dịch vụ đã ghi nhận. |

Phương thức nghiệp vụ:

| Phương thức | Trách nhiệm |
|---|---|
| `startExamination()` | Chỉ chuyển từ đã thanh toán/chờ khám sang đang khám khi hóa đơn hợp lệ đã thanh toán. |
| `addService(...)` | Thêm dịch vụ hợp lệ khi phiếu mới tiếp nhận, chưa lập hóa đơn; chốt đơn giá trong chi tiết. |
| `removeService(...)` | Bỏ chi tiết khi phiếu chưa lập hóa đơn. |
| `calculateTotal() const` | Tính tổng thành tiền của các chi tiết. |
| `completeExamination(diagnosis)` | Ghi nhận chẩn đoán lần đầu và chuyển từ đang khám sang hoàn tất; chỉ khi đã thanh toán, kết quả không rỗng và có ít nhất một dịch vụ. |
| `cancel()` | Hủy phiếu chưa thanh toán theo quy trình quản lý. |

**Quy tắc thiết kế đề xuất:** chỉ chọn và chỉnh sửa dịch vụ, bệnh nhân, bác sĩ, lý do khám khi phiếu mới tiếp nhận và chưa lập hóa đơn (mã bệnh nhân/phiếu vẫn bất biến). Khi lập hóa đơn, chốt nội dung tiếp nhận và chi phí; sau thanh toán chỉ cho phép tiến trình khám và ghi nhận kết quả lâm sàng mới, không sửa nội dung đã chốt. Chẩn đoán được nhập khi khám (có thể sửa bản nháp trên giao diện) và lưu đúng một lần khi hoàn tất khám; không sửa kết quả đã lưu. Đây là cách phân biệt dữ liệu thanh toán bất biến với dữ liệu chuyên môn chưa phát sinh tại thời điểm thanh toán. Không sửa trạng thái bằng setter công khai. BillingManager (Quản lý thanh toán) phối hợp cập nhật trạng thái để giữ dữ liệu nhất quán.

### 3.8. ServiceItem (Chi tiết dịch vụ)

**Vai trò:** Một dòng dịch vụ trong phiếu khám. Đây không phải là dịch vụ mới trong danh mục.

| Thuộc tính | Kiểu dự kiến | Ý nghĩa |
|---|---|---|
| `serviceId` | int | ID dịch vụ gốc (tham chiếu MedicalService.id). |
| `serviceName` | string | Tên tại thời điểm ghi nhận. |
| `unitCost` | long long | Giá một lần sử dụng đã tính bằng hàm ảo. |
| `quantity` | int | Số lần sử dụng dịch vụ. |

Phương thức: `calculateSubtotal() const`, trả về unitCost × quantity.

Khi ghi nhận dịch vụ, chương trình gọi calculateCost() của dịch vụ gốc và lưu kết quả vào unitCost. Ví dụ lúc khám giá siêu âm là 250.000 đồng, sau đó danh mục tăng lên 300.000 đồng, chi tiết cũ vẫn ghi nhận 250.000 đồng.

**Composition (hợp thành):** mỗi MedicalRecord (Phiếu khám) sở hữu danh sách ServiceItem (Chi tiết dịch vụ). Chi tiết không tồn tại độc lập ngoài phiếu khám. UI chỉ nhận dữ liệu đọc; không cung cấp tham chiếu có thể sửa chi tiết khi phiếu đã khóa.

### 3.9. Invoice (Hóa đơn)

**Vai trò:** Ghi nhận nghĩa vụ thanh toán của một phiếu khám đã tiếp nhận và chốt danh sách dịch vụ, trước khi khám.

| Thuộc tính | Kiểu dự kiến | Ý nghĩa |
|---|---|---|
| `id` | int | ID hóa đơn duy nhất, số nguyên dương tự tăng. |
| `medicalRecordId` | int | ID phiếu khám được thanh toán (tham chiếu MedicalRecord.id). |
| `createdAt` | string | Thời điểm lập hóa đơn. |
| `totalAmount` | long long | Tổng tiền đã chốt. |
| `paidAt` | string | Thời điểm thanh toán, ban đầu rỗng. |
| `status` | InvoiceStatus | Chờ thanh toán, đã thanh toán hoặc đã hủy. |

Phương thức: constructor kiểm tra tổng tiền, getter, `isPaid() const`; thao tác xác nhận thanh toán hoặc hủy được kiểm soát trong nghiệp vụ BillingManager (Quản lý thanh toán).

Hóa đơn liên kết với phiếu khám; khi in, đọc danh sách ServiceItem đã chốt từ phiếu khám. Không cần nhân bản danh sách dịch vụ trong Invoice đối với MVP. Mỗi phiếu khám có tối đa một hóa đơn, kể cả hóa đơn đã hủy.

Không thanh toán hai lần, không thanh toán hóa đơn đã hủy, không chỉnh sửa hóa đơn hoặc dữ liệu tiếp nhận/dịch vụ/chi phí đã chốt của phiếu đã thanh toán. Phiếu vẫn được chuyển sang đang khám và hoàn tất theo quy trình; chỉ ghi bổ sung kết quả chẩn đoán chưa có, không thay đổi nội dung đã lưu. Nếu muốn in chính xác tên bệnh nhân/bác sĩ tại thời điểm thanh toán dù hồ sơ cá nhân thay đổi sau này, có thể lưu thêm bản chụp tên khi lập hóa đơn; đây là lựa chọn thiết kế cần thống nhất trước khi cài đặt.

## 4. Sơ đồ kế thừa và đa hình

```mermaid
classDiagram
    direction TB
    class MedicalService["MedicalService (Dịch vụ y tế)"]
    class Consultation["Consultation (Dịch vụ khám bệnh)"]
    class LaboratoryTest["LaboratoryTest (Dịch vụ xét nghiệm)"]
    class ImagingService["ImagingService (Dịch vụ chẩn đoán hình ảnh)"]
    class MedicalService {
        <<abstract>>
        +calculateCost() long long*
    }
    class Consultation {
        -specialtyFee
        +calculateCost() long long
    }
    class LaboratoryTest {
        -testCount
        +calculateCost() long long
    }
    class ImagingService {
        -technicalFee
        +calculateCost() long long
    }
    MedicalService <|-- Consultation
    MedicalService <|-- LaboratoryTest
    MedicalService <|-- ImagingService
```

- **Inheritance (Kế thừa):** ba lớp con thực sự là các loại dịch vụ y tế (is-a), kế thừa thông tin chung.
- **Abstraction (Trừu tượng):** MedicalService (Dịch vụ y tế) chỉ định mọi dịch vụ phải có cách tính phí.
- **Polymorphism (Đa hình):** ServiceManager (Quản lý dịch vụ) quản lý các đối tượng bằng con trỏ kiểu MedicalService và gọi cùng một hàm calculateCost().
- **Encapsulation (Đóng gói):** giữ thuộc tính private, kiểm tra dữ liệu trong constructor và phương thức cập nhật; lớp con dùng getter phù hợp thay vì sửa trực tiếp dữ liệu cha.

Ví dụ minh họa khi danh sách đã được khởi tạo:

```cpp
// services là danh sách con trỏ tới các dịch vụ hợp lệ.
for (const MedicalService* service : services) {
    std::cout << service->calculateCost() << '\n';
}
```

Nếu danh sách gồm khám da liễu, gói xét nghiệm máu và siêu âm như dữ liệu mẫu, kết quả lần lượt là 200.000, 150.000 và 250.000 đồng. Không cần if/switch để phân loại khi tính tiền. Menu có thể dùng switch để lựa chọn khởi tạo lớp con tương ứng, nhưng không dùng nó để thay thế đa hình.

## 5. Sơ đồ lớp quản lý (Manager)

```mermaid
classDiagram
    direction TB
    class PatientManager["PatientManager (Quản lý bệnh nhân)"]
    class DoctorManager["DoctorManager (Quản lý bác sĩ)"]
    class ServiceManager["ServiceManager (Quản lý dịch vụ)"]
    class MedicalRecordManager["MedicalRecordManager (Quản lý phiếu khám)"]
    class BillingManager["BillingManager (Quản lý thanh toán)"]
    class Patient["Patient (Bệnh nhân)"]
    class Doctor["Doctor (Bác sĩ)"]
    class MedicalService["MedicalService (Dịch vụ y tế)"]
    class MedicalRecord["MedicalRecord (Phiếu khám)"]
    class Invoice["Invoice (Hóa đơn)"]
    class PatientManager {
        -int nextId
    }
    class DoctorManager {
        -int nextId
    }
    class ServiceManager {
        -int nextId
    }
    class MedicalRecordManager {
        -int nextId
    }
    class BillingManager {
        -int nextId
    }
    PatientManager "1" *-- "0..*" Patient
    DoctorManager "1" *-- "0..*" Doctor
    ServiceManager "1" *-- "0..*" MedicalService
    MedicalRecordManager "1" *-- "0..*" MedicalRecord
    BillingManager "1" *-- "0..*" Invoice
    MedicalRecordManager ..> PatientManager : kiểm tra tồn tại
    MedicalRecordManager ..> DoctorManager : kiểm tra hoạt động
    MedicalRecordManager ..> ServiceManager : ghi nhận dịch vụ
    BillingManager ..> MedicalRecordManager : lập và thanh toán hóa đơn
```

Trong thiết kế này, các Manager sở hữu tập đối tượng do mình quản lý trong RAM. Vì vậy quan hệ được mô tả bằng Composition; liên kết giữa các phân hệ dùng ID hoặc tham chiếu tạm an toàn. Nếu thiết kế lưu trữ thay đổi sang đối tượng được sở hữu bởi nơi khác, cần cập nhật ký hiệu Aggregation tương ứng.

### Quy tắc thống nhất về ID tự tăng

- Tất cả ID định danh (`Patient.id`, `Doctor.id`, `MedicalService.id`, `MedicalRecord.id`, `Invoice.id`) sử dụng kiểu `int`, bắt đầu từ 1. Các trường liên kết `patientId`, `doctorId`, `serviceId`, `medicalRecordId` cũng dùng `int`, nhận ID đã tồn tại của đối tượng tương ứng.
- Mỗi Manager sở hữu bộ đếm private `int nextId = 1;` riêng cho nhóm đối tượng của mình; riêng ServiceManager dùng chung một bộ đếm cho cả ba loại dịch vụ. ID chỉ cần duy nhất trong từng nhóm, không cần duy nhất toàn hệ thống.
- Khi thêm mới, Manager kiểm tra dữ liệu, cấp ID tiếp theo và truyền ID vào constructor của đối tượng. Tăng bộ đếm sau khi thêm thành công; không cấp lại ID của đối tượng đã ngừng hoạt động hoặc bị hủy, không dùng vị trí trong vector làm ID.
- ID không được nhập thủ công từ giao diện, không có setter công khai. ID định danh của đối tượng không thay đổi sau khi tạo; các trường liên kết chỉ được thay đổi theo quy tắc nghiệp vụ của phiếu khám. Getter ID và phương thức tìm chính xác theo ID dùng kiểu `int`.
- Kiểm tra giới hạn `int` trước khi tăng bộ đếm; từ chối tạo mới khi không còn ID hợp lệ. Nếu triển khai lưu file sau này, phải lưu và khôi phục bộ đếm theo mục 8.

### 5.1. PatientManager (Quản lý bệnh nhân)

- Chứa danh sách Patient (Bệnh nhân), dự kiến vector<Patient>.
- `addPatient(...)`: kiểm tra dữ liệu, tự cấp ID và thêm mới.
- `listPatients() const`: lấy danh sách đọc.
- `findById(int id) const`, `searchPatients(...) const`: tìm theo mã, tên, số điện thoại.
- `updatePatient(...)`: cập nhật thông tin hợp lệ.

### 5.2. DoctorManager (Quản lý bác sĩ)

- Chứa danh sách Doctor (Bác sĩ).
- `addDoctor(...)`, `listDoctors() const`, `findById(int id) const`.
- `searchDoctors(...) const`: theo mã, tên, chuyên khoa.
- `updateDoctor(...)`, `setDoctorActive(...)`.
- Chỉ cung cấp bác sĩ đang hoạt động để phân công lượt khám mới.

### 5.3. ServiceManager (Quản lý dịch vụ)

- Sở hữu tập dịch vụ thuộc các lớp con thông qua kiểu lớp cha.
- Có thể dùng vector<unique_ptr<MedicalService>> nếu nhóm đã hiểu RAII; nếu dùng con trỏ thô sở hữu, phải quản lý vòng đời và giải phóng an toàn.
- `addService(...)`, `listServices() const`, `findById(int id) const`.
- `updateService(...)`: cập nhật giá và thuộc tính đúng lớp con, không thay đổi loại đối tượng một cách tùy tiện.
- `deactivateService(...)`: ngừng cung cấp, không xóa lịch sử.
- Khi xem giá hoặc ghi nhận dịch vụ, gọi calculateCost() qua lớp cha.

### 5.4. MedicalRecordManager (Quản lý phiếu khám)

- Chứa danh sách MedicalRecord (Phiếu khám).
- `createRecord(...)`: kiểm tra bệnh nhân tồn tại, bác sĩ hợp lệ, tự cấp ID phiếu duy nhất.
- `getRecord(int id) const`, `listRecords() const`.
- `startExamination(...)`: chỉ bắt đầu khi phiếu ở trạng thái PAID_WAITING (đã thanh toán, chờ khám).
- `addServiceToRecord(...)`: chỉ khi chưa lập hóa đơn, lấy dịch vụ đang hoạt động, gọi hàm ảo tính giá, tạo ServiceItem.
- `removeServiceFromRecord(...)`: chỉ trước khi lập hóa đơn; `completeRecord(..., diagnosis)`: ghi kết quả một lần và hoàn tất lượt khám đã thanh toán.
- `cancelRecord(...)`: chỉ hủy theo trạng thái cho phép; nếu có hóa đơn, phải phối hợp BillingManager để hủy đồng bộ.

### 5.5. BillingManager (Quản lý thanh toán)

- Chứa danh sách Invoice (Hóa đơn).
- `createInvoice(...)`: tự cấp ID hóa đơn và chỉ lập khi phiếu đã tiếp nhận, có ít nhất một dịch vụ hợp lệ, thông tin tiếp nhận đầy đủ và chưa có hóa đơn. Lập hóa đơn chốt danh sách dịch vụ và chuyển phiếu sang chờ thanh toán.
- `getInvoice(int id) const`, `listPaidInvoices() const`.
- `payInvoice(...)`: xác minh trạng thái cả hai đối tượng, ghi thời gian thanh toán, chuyển hóa đơn sang PAID và phiếu sang PAID_WAITING (đã thanh toán, chờ khám).
- `cancelInvoiceAndRecord(...)`: chỉ hủy trước thanh toán, đảm bảo trạng thái nhất quán.
- Cung cấp nội dung hóa đơn để Console hiển thị; không tự xử lý giao diện nhập liệu.

## 6. Bảng quan hệ giữa các class

| Class A | Class B | Quan hệ | Ý nghĩa |
|---|---|---|---|
| Patient (Bệnh nhân) | MedicalRecord (Phiếu khám) | Association 1 – 0..* | Một bệnh nhân có nhiều lượt khám. |
| Doctor (Bác sĩ) | MedicalRecord (Phiếu khám) | Association 1 – 0..* | Một bác sĩ có nhiều phiếu được phân công. |
| MedicalRecord (Phiếu khám) | ServiceItem (Chi tiết dịch vụ) | Composition 1 – 0..* | Phiếu khám sở hữu các dòng dịch vụ. |
| MedicalService (Dịch vụ y tế) | ServiceItem (Chi tiết dịch vụ) | Association 1 – 0..* | Nhiều dòng dịch vụ cùng tham chiếu một mã dịch vụ danh mục. |
| MedicalRecord (Phiếu khám) | Invoice (Hóa đơn) | Association 1 – 0..1 | Mỗi phiếu phát sinh tối đa một hóa đơn. |
| MedicalService (Dịch vụ y tế) | Consultation (Dịch vụ khám bệnh) | Inheritance | Kế thừa và ghi đè tính phí. |
| MedicalService (Dịch vụ y tế) | LaboratoryTest (Dịch vụ xét nghiệm) | Inheritance | Kế thừa và ghi đè tính phí. |
| MedicalService (Dịch vụ y tế) | ImagingService (Dịch vụ chẩn đoán hình ảnh) | Inheritance | Kế thừa và ghi đè tính phí. |
| Các Manager | Đối tượng quản lý tương ứng | Composition 1 – 0..* | Manager sở hữu danh sách trong phiên chạy. |

## 7. Trạng thái và luồng nghiệp vụ

### 7.1. RecordStatus (Trạng thái phiếu khám)

```mermaid
stateDiagram-v2
    [*] --> Registered
    Registered --> PendingPayment: Chốt dịch vụ và lập hóa đơn
    PendingPayment --> PaidWaiting: Thanh toán
    PaidWaiting --> Examining: Bắt đầu khám
    Examining --> Completed: Ghi chẩn đoán và hoàn tất
    Registered --> Cancelled: Hủy phiếu
    PendingPayment --> Cancelled: Hủy cả hóa đơn
    Completed --> [*]
    Cancelled --> [*]
```

| Trạng thái | Ý nghĩa |
|---|---|
| REGISTERED | Đã tiếp nhận, chọn và chỉnh sửa dịch vụ trước khi lập hóa đơn. |
| PENDING_PAYMENT | Đã lập hóa đơn, chờ thanh toán; khóa dịch vụ và tổng tiền, chưa được khám. |
| PAID_WAITING | Đã thanh toán, chờ khám; khóa dữ liệu đã chốt. |
| EXAMINING | Đang khám sau thanh toán; chỉ ghi nhận kết quả chuyên môn mới, không đổi dịch vụ và phí. |
| COMPLETED | Hoàn tất khám, chẩn đoán đã ghi nhận và toàn bộ phiếu bất biến. |
| CANCELLED | Đã hủy trước thanh toán, không khám, thanh toán hoặc sửa. |

### 7.2. InvoiceStatus (Trạng thái hóa đơn)

- PENDING: chờ thanh toán.
- PAID: đã thanh toán, không được sửa hoặc hủy.
- CANCELLED: đã hủy, không được thanh toán lại.

Chuyển trạng thái hóa đơn phải nhất quán với phiếu khám. Hóa đơn PENDING tương ứng phiếu PENDING_PAYMENT; hóa đơn PAID tương ứng phiếu PAID_WAITING, EXAMINING hoặc COMPLETED; hóa đơn CANCELLED tương ứng phiếu CANCELLED. Thanh toán là điều kiện bắt buộc để bắt đầu khám. MVP không hỗ trợ hoàn tiền hoặc bổ sung dịch vụ sau thanh toán; nếu phát sinh dịch vụ ngoài kế hoạch, không thay đổi hóa đơn cũ.

### 7.3. Luồng hoạt động tổng quan

```mermaid
flowchart TD
    A["Tiếp nhận bệnh nhân"] --> B{"Đã có hồ sơ?"}
    B -->|Không| C["Tạo Patient (Bệnh nhân)"]
    B -->|Có| D["Chọn bệnh nhân từ danh sách"]
    C --> E["Chọn bác sĩ đang hoạt động"]
    D --> E
    E --> F["Tạo MedicalRecord (Phiếu khám)"]
    F --> H["Chọn dịch vụ đang hoạt động trước khám"]
    H --> I["Gọi calculateCost() qua lớp cha"]
    I --> J["Tạo ServiceItem (Chi tiết dịch vụ), chốt đơn giá"]
    J --> K{"Thêm dịch vụ?"}
    K -->|Có| H
    K -->|Không| L["Chốt danh sách dịch vụ và tính tổng"]
    L --> M["Lập Invoice (Hóa đơn)"]
    M --> N{"Thanh toán thành công?"}
    N -->|Không| P["Chờ thanh toán - chưa được khám"]
    P --> N
    N -->|Có| O["Khóa nội dung tiếp nhận, dịch vụ, viện phí"]
    O --> Q["Chuyển sang chờ khám"]
    Q --> R["Bắt đầu khám"]
    R --> S["Ghi nhận chẩn đoán và hoàn tất khám"]
```

Ví dụ phiếu khám có ID 1 có một lượt khám da liễu 200.000 đồng, một gói xét nghiệm máu 150.000 đồng và một lượt siêu âm 250.000 đồng. Tổng viện phí = 600.000 đồng. Bệnh nhân thanh toán đủ 600.000 đồng trước khi được bắt đầu khám. Sau thanh toán, sửa giá siêu âm trong danh mục không ảnh hưởng hóa đơn này; bác sĩ ghi nhận kết quả chẩn đoán khi khám xong.

## 8. Lưu trữ dữ liệu không dùng Database

- Trong phiên chạy, các Manager giữ danh sách đối tượng trong RAM bằng vector.
- Liên kết sử dụng ID kiểu `int` ổn định, không lưu địa chỉ con trỏ vào file. Tìm kiếm và truy cập thông qua Manager.
- Không cần tạo bảng SQL, API hoặc Controller.
- Nếu triển khai lưu trữ TXT/CSV theo chức năng mở rộng tự chọn, phải lưu loại dịch vụ và thuộc tính lớp con để khôi phục đúng đối tượng đa hình; lưu đơn giá đã chốt của ServiceItem, không tính lại bằng giá hiện hành.
- Khi đọc dữ liệu, kiểm tra ID nguyên dương, không trùng trong từng nhóm đối tượng, liên kết tồn tại, trạng thái và tổng tiền nhất quán trước khi đưa dữ liệu vào phiên chạy. Lưu cả bộ đếm ID tiếp theo của từng Manager để không cấp lại ID đã sử dụng; nếu dữ liệu cũ không có bộ đếm, khôi phục bằng ID lớn nhất đã lưu cộng 1 và kiểm tra giới hạn kiểu int.

```mermaid
flowchart LR
    A["Console cơ bản / TUI về sau"] --> B["Managers (Lớp quản lý)"]
    B --> C["Các lớp nghiệp vụ C++"]
    B <-.-> D["TXT/CSV - nếu chọn lưu trữ file"]
```

## 9. Đối chiếu yêu cầu OOP và kiểm thử

| Tiêu chí | Áp dụng trong thiết kế |
|---|---|
| YC1 – Đóng gói | Thuộc tính private, constructor hợp lệ, chặn mã trùng, dữ liệu giá/số lượng không hợp lệ và thao tác sai trạng thái. |
| YC2 – Quan hệ lớp | MedicalRecord chứa ServiceItem; Manager sở hữu danh sách; giao diện chỉ gọi phương thức nghiệp vụ. |
| YC3 – Kế thừa, đa hình | MedicalService là lớp trừu tượng, ba lớp con dùng override, virtual destructor, tính giá qua kiểu lớp cha. |
| Chất lượng mã nguồn | Tách .h/.cpp, const đúng chỗ, include guard, quản lý vòng đời đối tượng an toàn. |

Các ca kiểm thử đề xuất (chưa chạy, kết quả mong đợi):

| Mã | Tình huống | Kết quả mong đợi |
|---|---|---|
| TC01 | Thêm bệnh nhân hợp lệ | Thêm thành công. |
| TC02 | Thêm bệnh nhân tên trống hoặc nạp dữ liệu có ID trùng | Từ chối, dữ liệu cũ giữ nguyên. |
| TC02a | Tạo liên tiếp 2 bệnh nhân hợp lệ từ danh sách rỗng | Manager tự cấp ID 1 và 2, không trùng, không cần nhập mã. |
| TC02b | Tạo dịch vụ thuộc 2 lớp con khác nhau | ServiceManager tự cấp ID khác nhau từ cùng bộ đếm. |
| TC03 | Tạo phiếu với bác sĩ ngừng hoạt động | Từ chối. |
| TC04 | Dịch vụ có giá âm hoặc số chỉ số bằng 0 | Từ chối. |
| TC05 | Tính phí Consultation qua con trỏ MedicalService | Ra đúng giá cơ bản + phụ phí chuyên khoa. |
| TC06 | Tính phí LaboratoryTest qua con trỏ MedicalService | Ra đúng đơn giá × số chỉ số. |
| TC07 | Tính phí ImagingService qua con trỏ MedicalService | Ra đúng giá cơ bản + phụ phí kỹ thuật. |
| TC08 | Ghi nhận dịch vụ, sau đó đổi giá danh mục | Đơn giá chi tiết cũ không đổi. |
| TC09 | Lập hóa đơn cho phiếu đã tiếp nhận có dịch vụ hợp lệ, chưa khám | Thành công; phiếu chuyển sang chờ thanh toán. |
| TC10 | Thanh toán hóa đơn, thử thanh toán lần hai | Lần đầu thành công; lần hai bị từ chối. |
| TC11 | Thêm/bỏ dịch vụ hoặc đổi giá trong phiếu sau thanh toán | Từ chối; tổng tiền không đổi. |
| TC12 | Hủy phiếu có hóa đơn chờ thanh toán | Cả hai được hủy nhất quán; không thanh toán được. |
| TC13 | Bắt đầu khám khi chưa thanh toán | Từ chối; phiếu vẫn chờ thanh toán. |
| TC14 | Thanh toán thành công rồi bắt đầu khám | Phiếu chuyển PAID_WAITING → EXAMINING. |
| TC15 | Ghi chẩn đoán khi đang khám, sau đó thử sửa kết quả đã hoàn tất | Lần ghi đầu thành công và chuyển COMPLETED; sửa lại bị từ chối. |
| TC16 | Hủy phiếu đã thanh toán | Từ chối; hóa đơn và phiếu giữ nguyên. |

## 10. Tổng kết

- **9 lớp nghiệp vụ:** Patient (Bệnh nhân), Doctor (Bác sĩ), MedicalService (Dịch vụ y tế), Consultation (Dịch vụ khám bệnh), LaboratoryTest (Dịch vụ xét nghiệm), ImagingService (Dịch vụ chẩn đoán hình ảnh), MedicalRecord (Phiếu khám), ServiceItem (Chi tiết dịch vụ), Invoice (Hóa đơn).
- **5 lớp quản lý:** PatientManager (Quản lý bệnh nhân), DoctorManager (Quản lý bác sĩ), ServiceManager (Quản lý dịch vụ), MedicalRecordManager (Quản lý phiếu khám), BillingManager (Quản lý thanh toán).
- **2 enum class:** RecordStatus (Trạng thái phiếu khám), InvoiceStatus (Trạng thái hóa đơn).
- Tổng cộng **14 lớp dự kiến** và 2 kiểu trạng thái, chưa tính tầng lưu trữ hoặc giao diện.

Đây là tài liệu phân tích thiết kế, chưa phải mã nguồn triển khai hoàn chỉnh. Tên phương thức và kiểu dữ liệu được đề xuất để nhóm thống nhất; Class Diagram cần cập nhật khớp mã nguồn khi cài đặt. Ngoài năm phân hệ MVP, nhóm vẫn cần hoàn thành 2–3 nhóm chức năng mở rộng theo đề bài (có thể chọn tìm kiếm/lọc, thống kê và lưu/đọc file), phân công từng thành viên, tài liệu D1–D4 và bài bảo vệ D5. TUI chỉ thực hiện sau khi nghiệp vụ và kiểm thử đã ổn định.
