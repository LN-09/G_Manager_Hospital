#pragma once
// Danh sách bác sĩ: thêm, sửa, tìm, đổi trạng thái
#include <vector>
#include "models/Doctor.h"

class DoctorManager{
    private:
        std::vector<Doctor> doctors_;

    public:
        bool add(const Doctor& doctor);
        Doctor* findById(const std::string& id);
        std::vector<const Doctor*> search(const std::string& keyword) const;
        bool setActive(const std::string& id, bool active);
        const std::vector<Doctor>& getAll() const;
};
