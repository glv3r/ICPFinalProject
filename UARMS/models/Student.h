// Student.h
// A Student IS A Person (inheritance), plus the details only students have.

#pragma once
#include "Person.h"
#include <vector>

class Student : public Person {
public:
    Student() = default;

    // Student's own versions of Person's pure virtual functions
    std::string displayProfile() const override;
    std::string getRole() const override { return "STUDENT"; }

    // Registration for the CURRENT semester (set in util/AppConfig.h).
    // checkCanRegister returns "" if allowed, otherwise the reason (for the Eligibility column).
    std::string checkCanRegister(const std::string& courseCode) const;
    // These throw std::invalid_argument with the reason when not allowed.
    bool registerCourse(const std::string& courseCode);
    bool dropCourse(const std::string& courseCode);

    // Loading students. static = called on the class: Student::findAll()
    static std::vector<Student> findAll();
    static bool findById(const std::string& studentId, Student& result);   // false if not found
    static bool findByPersonId(int personId, Student& result);             // used after login
    static std::vector<Student> findByCourse(const std::string& courseCode,
        int semester, const std::string& academicYear);
    static bool exists(const std::string& studentId);
    static std::string generateId(int yearGroup);   // e.g. "00042027"

    // Saving the "student" row (AdminStaff::addStudent etc. call these)
    void insertStudentRow() const;
    void updateStudentRow() const;
    void deleteStudentRow() const;   // refused by MySQL if the student has enrolments

    // Getters
    std::string getStudentId() const { return studentId; }
    int getProgrammeId() const { return programmeId; }
    int getYearGroup() const { return yearGroup; }
    std::string getAdmissionDate() const { return admissionDate; }
    std::string getPreviousSchool() const { return previousSchool; }
    std::string getGuardianName() const { return guardianName; }
    std::string getGuardianPhone() const { return guardianPhone; }
    std::string getStatus() const { return status; }

    // Setters
    void setStudentId(const std::string& value) { studentId = value; }
    void setProgrammeId(int value) { programmeId = value; }
    void setYearGroup(int value) { yearGroup = value; }
    void setAdmissionDate(const std::string& value) { admissionDate = value; }   // "YYYY-MM-DD"
    void setPreviousSchool(const std::string& value) { previousSchool = value; }
    void setGuardianName(const std::string& value) { guardianName = value; }
    void setGuardianPhone(const std::string& value) { guardianPhone = value; }
    void setStatus(const std::string& value) { status = value; }

private:
    std::string studentId;
    int programmeId = 0;
    int yearGroup = 0;
    std::string admissionDate;
    std::string previousSchool;
    std::string guardianName;
    std::string guardianPhone;
    std::string status = "Active";

    static std::string selectSql();            // the shared SELECT for loading students
    static Student fromRow(const Row& row);    // one database row -> one Student
};