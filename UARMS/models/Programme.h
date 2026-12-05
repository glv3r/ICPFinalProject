// Programme.h
// A degree programme, e.g. BSc Computer Science. Belongs to one department.
// Programme and Course: aggregation (a course exists on its own and can be in several programmes).

#pragma once
#include <string>
#include <vector>
#include "../data/Database.h"

class Course;

class Programme {
public:
    Programme() = default;

    // From the class diagram: links an existing course to this programme
    void addCourse(const Course& course) const;

    // Loading
    static std::vector<Programme> findAll();
    static std::vector<Programme> findByDepartment(int departmentId);
    static bool findById(int programmeId, Programme& result);
    int countStudents() const;

    // Saving. Each throws std::invalid_argument with a clear message when something is wrong.
    void insert();          // stores the new programmeId in this object
    void update() const;
    void remove() const;    // refused if students are in this programme

    // Getters
    int getProgrammeId() const { return programmeId; }
    std::string getName() const { return name; }
    std::string getDegreeType() const { return degreeType; }
    int getRequiredCredits() const { return requiredCredits; }
    int getDepartmentId() const { return departmentId; }

    // Setters
    void setProgrammeId(int value) { programmeId = value; }
    void setName(const std::string& value) { name = value; }
    void setDegreeType(const std::string& value) { degreeType = value; }
    void setRequiredCredits(int value) { requiredCredits = value; }
    void setDepartmentId(int value) { departmentId = value; }

private:
    int programmeId = 0;
    std::string name;
    std::string degreeType;
    int requiredCredits = 0;
    int departmentId = 0;

    void validate() const;
    static Programme fromRow(const Row& row);
};
