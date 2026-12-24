# G_Manager_Hospital: Quản lý bệnh viện (C++ OOP, Console)

**Trạng thái: khung thiết kế.** Đã có khai báo lớp, getter và menu chính. Kiểm tra dữ liệu, nghiệp vụ, menu con và dữ liệu mẫu còn đánh dấu `TODO`.

## Biên dịch và chạy

```
make
./hospital
```

## Thông tin file

- `src/main.cpp`: menu chính, khởi tạo các manager.
- `Makefile`: lệnh biên dịch.
- `docs/CLASS_DIAGRAM.md`: sơ đồ lớp.
- `docs/TEST_CASES.md`: kịch bản kiểm thử và nhật ký AI.

### `models/`

| File (.h trong `include/models`, .cpp trong `src/models`) | Nội dung | Phụ trách |
|---|---|---|
| `Person` | Lớp trừu tượng: thông tin chung của một người | TV1 |
| `Patient` | Bệnh nhân (là một Person) | TV1 |
| `Doctor` | Bác sĩ (là một Person), có chuyên khoa và trạng thái | TV2 |
| `ServiceUsage` | Một dòng dịch vụ đã dùng; chốt giá tại thời điểm ghi nhận | TV4 |
| `MedicalRecord` | Phiếu khám: chứa danh sách ServiceUsage (Composition) | TV4 |
| `Invoice` | Hóa đơn lập từ phiếu khám đã hoàn tất | TV5 |

### `services/`

| File (.h trong `include/services`, .cpp trong `src/services`) | Nội dung | Phụ trách |
|---|---|---|
| `MedicalService` | Lớp trừu tượng: dịch vụ y tế (trọng tâm đa hình) | TV3 |
| `ExaminationService` | Khám bệnh: đơn giá x số lượng + phụ phí chuyên gia | TV3 |
| `LabTestService` | Xét nghiệm: đơn giá x số mẫu + phí vật tư một lần | TV4 |
| `ImagingService` | Chẩn đoán hình ảnh: đơn giá x số lần + phí phim mỗi lần | TV5 |
| `ProcedureService` | Thủ thuật: đơn giá x số lần x hệ số độ phức tạp | TV1 |

### `managers/`

| File (.h trong `include/managers`, .cpp trong `src/managers`) | Nội dung | Phụ trách |
|---|---|---|
| `PatientManager` | Danh sách bệnh nhân: thêm, sửa, tìm kiếm | TV1 |
| `DoctorManager` | Danh sách bác sĩ: thêm, sửa, tìm, đổi trạng thái | TV2 |
| `ServiceCatalog` | Danh mục dịch vụ, giữ con trỏ lớp cha (đa hình) | TV3 |
| `RecordManager` | Tiếp nhận và quản lý phiếu khám | TV4 |
| `InvoiceManager` | Lập hóa đơn, thanh toán, tra cứu | TV5 |

### `features/`

| File (.h trong `include/features`, .cpp trong `src/features`) | Nội dung | Phụ trách |
|---|---|---|
| `Statistics` | Mở rộng: thống kê doanh thu | TV4 |
| `Sorter` | Mở rộng: sắp xếp bệnh nhân theo tên | TV2 |
| `FileStorage` | Mở rộng: đọc/lưu CSV | TV5 |

### `ui/`

| File (.h trong `include/ui`, .cpp trong `src/ui`) | Nội dung | Phụ trách |
|---|---|---|
| `PatientMenu` | Menu quản lý bệnh nhân | TV1 |
| `DoctorMenu` | Menu quản lý bác sĩ | TV2 |
| `ServiceMenu` | Menu danh mục dịch vụ | TV3 |
| `RecordMenu` | Menu tiếp nhận và phiếu khám | TV4 |
| `InvoiceMenu` | Menu hóa đơn và thanh toán | TV5 |

### `data/`

| File (.h trong `include/data`, .cpp trong `src/data`) | Nội dung | Phụ trách |
|---|---|---|
| `LoadSampleData` | Dữ liệu mẫu 5-10 đối tượng, đủ 4 loại dịch vụ | TV3 |

## Đáp ứng yêu cầu bắt buộc

- **YC1 (đóng gói):** thuộc tính `private`; kiểm tra trong constructor và hàm cập nhật (cần cài đặt).
- **YC2 (quan hệ lớp):** `MedicalRecord` chứa `ServiceUsage`; các manager chứa danh sách đối tượng; nghiệp vụ tách khỏi `ui/`.
- **YC3 (đa hình):** 4 lớp con của `MedicalService` ghi đè `calculateCost()`, gọi qua lớp cha, không `if/switch` theo loại.

## Phân công (đề xuất cho 5 người)

| TV | Phân hệ | Lớp con | Mở rộng |
|---|---|---|---|
| TV1 | Bệnh nhân | Patient, ProcedureService | chưa có |
| TV2 | Bác sĩ | Doctor | Sorter |
| TV3 | Dịch vụ, dữ liệu mẫu | ExaminationService | chưa có |
| TV4 | Phiếu khám | LabTestService | Statistics |
| TV5 | Hóa đơn | ImagingService | FileStorage |

Đề bài yêu cầu 2–3 chức năng mở rộng nhưng cũng yêu cầu mỗi thành viên phụ trách ít nhất 1. Với nhóm 4–5 người hai điều này khó khớp, nên hỏi giảng viên; nếu cần, thêm chức năng cho TV1 và TV3.
