#pragma once
// Lớp trừu tượng: thông tin chung của một người
#include <string>

class Person {
private:
    std::string id_;
    std::string name_;
    std::string phone_;

public:
    Person(const std::string& id, const std::string& name, const std::string& phone);
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getPhone() const;
    bool setName(const std::string& name);
    bool setPhone(const std::string& phone);
    virtual void printInfo() const = 0;
    virtual ~Person() = default;
};
