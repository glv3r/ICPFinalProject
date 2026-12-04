// Faculty.h
// A Faculty member (lecturer) IS A Person, plus their teaching details.

#pragma once
#include "Person.h"
#include "Student.h"
#include <vector>

class Faculty : public Person {
public:
    Faculty() = default;

    std::string displayProfile() const override;
    std::string getRole() const override { return "FACULTY"; }

    // Written later, together with the Course and Enrollment classes
    std::vector<Student> viewClassList(const std::string& courseCode) const;
    bool assignGrade(int enrollmentId, double score);

    // Loading
    static std::vector<Faculty> findAll();
    static bool findById(const std::string& staffId, Faculty& result);
    static bool findByPersonId(int personId, Faculty& result);   // used after login

    // Saving the "faculty" row
    void insertFacultyRow() const;
    void updateFacultyRow() const;
    void deleteFacultyRow() const;

    // Getters
    std::string getStaffId() const { return staffId; }
    int getDepartmentId() const { return departmentId; }
    std::string getRank() const { return rank; }
    std::string getHighestQualification() const { return highestQualification; }
    std::string getSpecialization() const { return specialization; }
    std::string getHireDate() const { return hireDate; }

    // Setters
    void setStaffId(const std::string& value) { staffId = value; }
    void setDepartmentId(int value) { departmentId = value; }
    void setRank(const std::string& value) { rank = value; }
    void setHighestQualification(const std::string& value) { highestQualification = value; }
    void setSpecialization(const std::string& value) { specialization = value; }
    void setHireDate(const std::string& value) { hireDate = value; }   // "YYYY-MM-DD"

private:
    std::string staffId;
    int departmentId = 0;
    std::string rank;
    std::string highestQualification;
    std::string specialization;
    std::string hireDate;

    static std::string selectSql();
    static Faculty fromRow(const Row& row);
};
