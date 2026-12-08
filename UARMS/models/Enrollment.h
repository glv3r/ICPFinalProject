// Enrollment.h
// One student taking one course in one semester. Holds the score and grade once graded.
// This is the class that links many students to many courses.

#pragma once
#include <string>
#include <vector>
#include "../data/Database.h"

class Enrollment {
public:
    Enrollment() = default;

    // From the class diagram.
    // setScore checks 0-100 (throws std::invalid_argument otherwise), then computes the grade.
    void setScore(double value);
    void computeLetterGrade();     // score -> letterGrade + gradePoint, using the grading scale

    bool isGraded() const { return graded; }
    bool isPassed() const { return graded && gradePoint > 0.0; }

    // Loading
    static bool findById(int enrollmentId, Enrollment& result);
    static std::vector<Enrollment> findByStudent(const std::string& studentId);   // oldest semester first
    static std::vector<Enrollment> findByStudentInSemester(const std::string& studentId,
                                                           int semester, const std::string& academicYear);
    static std::vector<Enrollment> findByCourse(const std::string& courseCode,
                                                int semester, const std::string& academicYear);
    static bool isRegistered(const std::string& studentId, const std::string& courseCode,
                             int semester, const std::string& academicYear);
    static bool hasPassed(const std::string& studentId, const std::string& courseCode);

    // Saving
    void insert();             // stores the new enrollmentId in this object
    void saveGrade() const;    // writes score, letterGrade and gradePoint
    void clearGrade();         // back to "not graded yet" (all three set to NULL)
    void remove() const;

    // Getters
    int getEnrollmentId() const { return enrollmentId; }
    std::string getStudentId() const { return studentId; }
    std::string getCourseCode() const { return courseCode; }
    int getSemester() const { return semester; }
    std::string getAcademicYear() const { return academicYear; }
    double getScore() const { return score; }
    std::string getLetterGrade() const { return letterGrade; }
    double getGradePoint() const { return gradePoint; }

    // Setters (score has setScore above)
    void setStudentId(const std::string& value) { studentId = value; }
    void setCourseCode(const std::string& value) { courseCode = value; }
    void setSemester(int value) { semester = value; }
    void setAcademicYear(const std::string& value) { academicYear = value; }

private:
    int enrollmentId = 0;
    std::string studentId;
    std::string courseCode;
    int semester = 1;
    std::string academicYear;
    double score = 0.0;
    std::string letterGrade;
    double gradePoint = 0.0;
    bool graded = false;       // false until a score is entered

    static std::string selectSql();
    static Enrollment fromRow(const Row& row);
    static std::vector<Enrollment> load(const std::string& whereAndOrder, const std::vector<std::string>& params);
};
