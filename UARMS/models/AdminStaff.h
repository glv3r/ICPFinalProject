// AdminStaff.h
// An administrator IS A Person. Admins manage student records and record fee payments.

#pragma once
#include "Person.h"
#include "Student.h"
#include "Faculty.h"

class AdminStaff : public Person {
public:
    AdminStaff() = default;

    std::string displayProfile() const override;
    std::string getRole() const override { return "ADMIN"; }

    // Managing students. Each throws std::invalid_argument with a clear message
    // when something is wrong (missing field, programme not found, has enrolments...).
    bool addStudent(Student& student);                 // also creates the student's login
    bool updateStudent(const Student& student);
    bool deleteStudent(const std::string& studentId);  // also deletes the student's login

    // Managing faculty: same rules as students
    bool addFaculty(Faculty& lecturer);              // also creates their login
    bool updateFaculty(const Faculty& lecturer);
    bool deleteFaculty(const std::string& staffId);  // refused if they still teach courses

    // Adds a payment to a fee record. Throws std::invalid_argument if the amount is wrong.
    bool recordPayment(int feeId, double amount);

    // Managing admin staff. You cannot delete your own account.
    bool addAdminStaff(AdminStaff& admin);               // also creates their login
    bool updateAdminStaff(const AdminStaff& admin);
    bool deleteAdminStaff(const std::string& staffId);

    // Loading
    static bool findByPersonId(int personId, AdminStaff& result);   // used after login
    static std::vector<AdminStaff> findAll();
    static bool findById(const std::string& staffId, AdminStaff& result);
    static std::string generateId();   // e.g. "ADM-0002"

    // Saving the "admin_staff" row
    void insertAdminRow() const;
    void updateAdminRow() const;
    void deleteAdminRow() const;

    // Getters
    std::string getStaffId() const { return staffId; }
    std::string getPosition() const { return position; }
    std::string getOffice() const { return office; }
    std::string getHireDate() const { return hireDate; }

    // Setters
    void setStaffId(const std::string& value) { staffId = value; }
    void setPosition(const std::string& value) { position = value; }
    void setOffice(const std::string& value) { office = value; }
    void setHireDate(const std::string& value) { hireDate = value; }

private:
    std::string staffId;
    std::string position;
    std::string office;
    std::string hireDate;

    static void checkStudentFields(const Student& student);   // shared by add and update
    static std::string selectSql();
    static AdminStaff fromRow(const Row& row);
};