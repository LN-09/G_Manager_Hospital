# Sơ đồ lớp

```mermaid
classDiagram
    Person <|-- Patient
    Person <|-- Doctor
    MedicalService <|-- ExaminationService
    MedicalService <|-- LabTestService
    MedicalService <|-- ImagingService
    MedicalService <|-- ProcedureService
    class Person { <<abstract>> -id -name -phone +printInfo()* }
    class MedicalService { <<abstract>> -id -name -basePrice -available +calculateCost(qty)* +getType()* }
    class MedicalRecord { -status +addService() +removeService() +calculateTotal() +complete() +cancel() }
    class Invoice { -paid +getTotal() +confirmPayment() +print() }
    MedicalRecord *-- ServiceUsage
    Invoice *-- ServiceUsage
    PatientManager *-- Patient
    DoctorManager *-- Doctor
    ServiceCatalog *-- MedicalService
    RecordManager *-- MedicalRecord
    InvoiceManager *-- Invoice
    RecordManager --> PatientManager
    RecordManager --> DoctorManager
    RecordManager --> ServiceCatalog
    InvoiceManager --> RecordManager
```

Sơ đồ lược bớt thuộc tính. Khi nộp D2 cần bổ sung đầy đủ theo file `.h`.
