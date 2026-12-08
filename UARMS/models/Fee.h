// Fee.h
// One student's fee record for one semester.

#pragma once
#include <string>
#include <vector>
#include "../data/Database.h"

class Fee {
public:
    Fee() = default;

    // From the class diagram.
    // addPayment checks the amount (more than 0, not more than the balance), then saves it.
    void addPayment(double amount);
    double getBalance() const { return amountDue - amountPaid; }
    bool isCleared() const { return getBalance() < 0.005; }   // allows for rounding

    // Loading
    static bool findById(int feeId, Fee& result);
    static std::vector<Fee> findByStudent(const std::string& studentId);      // oldest semester first
    static std::vector<Fee> findBySemester(int semester, const std::string& academicYear);
    static double totalBalanceForStudent(const std::string& studentId);      // all semesters together

    // Saving
    void insert();          // stores the new feeId in this object; throws std::invalid_argument if invalid
    void remove() const;    // refused once any payment has been recorded
    static bool exists(const std::string& studentId, int semester, const std::string& academicYear);

    // Getters
    int getFeeId() const { return feeId; }
    std::string getStudentId() const { return studentId; }
    int getSemester() const { return semester; }
    std::string getAcademicYear() const { return academicYear; }
    double getAmountDue() const { return amountDue; }
    double getAmountPaid() const { return amountPaid; }

    // Setters
    void setStudentId(const std::string& value) { studentId = value; }
    void setSemester(int value) { semester = value; }
    void setAcademicYear(const std::string& value) { academicYear = value; }
    void setAmountDue(double value) { amountDue = value; }

private:
    int feeId = 0;
    std::string studentId;
    int semester = 1;
    std::string academicYear;
    double amountDue = 0.0;
    double amountPaid = 0.0;

    static Fee fromRow(const Row& row);
    static std::vector<Fee> load(const std::string& whereAndOrder, const std::vector<std::string>& params);
};
