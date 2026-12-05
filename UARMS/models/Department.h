// Department.h
// A department owns its programmes (composition: delete the department, its programmes go too).

#pragma once
#include <string>
#include <vector>
#include "../data/Database.h"

class Programme;   // "there is a class called Programme" - its details are in Programme.h

class Department {
public:
    Department() = default;

    // From the class diagram: creates a programme that belongs to this department
    void addProgramme(Programme& programme) const;

    // Loading
    static std::vector<Department> findAll();
    static bool findById(int departmentId, Department& result);

    // Saving. Each throws std::invalid_argument with a clear message when something is wrong.
    void insert();          // stores the new departmentId in this object
    void update() const;
    void remove() const;    // also removes its programmes; refused if any programme has students

    // Getters
    int getDepartmentId() const { return departmentId; }
    std::string getName() const { return name; }
    std::string getCode() const { return code; }

    // Setters
    void setDepartmentId(int value) { departmentId = value; }
    void setName(const std::string& value) { name = value; }
    void setCode(const std::string& value) { code = value; }

private:
    int departmentId = 0;
    std::string name;
    std::string code;

    void validate() const;
    static Department fromRow(const Row& row);
};
