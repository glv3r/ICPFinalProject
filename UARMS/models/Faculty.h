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

    // Students in one of THIS lecturer's courses, current semester.
    // Throws std::invalid_argument if they don't teach that course.
    std::vector<Student> viewClassList(const std::string& courseCode) const;

    // Saves a score (0-100) and its letter grade. Only for courses this lecturer teaches.
    // Throws std::invalid_argument with the reason when not allowed.
    bool assignGrade(int enrollmentId, double score);
    bool removeGrade(int enrollmentId);   // clears a grade entered by mistake (own courses only)

    // Loading
    static std::vector<Faculty> findAll();
    static bool findById(const std::string& staffId, Faculty& result);
    static bool findByPersonId(int personId, Faculty& result);   // used after login
    static std::string generateId();   // e.g. "FAC-0002"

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

    void checkTeaches(const std::string& courseCode) const;
    static std::string selectSql();
    static Faculty fromRow(const Row& row);
};