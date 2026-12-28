#pragma once
// Danh sách bác sĩ: thêm, sửa, tìm, đổi trạng thái
#include <string>
#include <vector>
#include "models/Doctor.h"

class DoctorManager{
private:
    std::vector<Doctor> doctors_;
    int nextId_ = 1;

public:
    Doctor& addDoctor(const std::string& name,
                      const std::string& specialty,
                      const std::string& phone,
                      bool active = true);
    bool add(const Doctor& doctor);
    Doctor* findById(int id);
    std::vector<const Doctor*> search(const std::string& keyword) const;
    bool setActive(int id, bool active);
    const std::vector<Doctor>& getAll() const;
};