// Enrollment.cpp

#include "Enrollment.h"
#include "../data/AppDb.h"
#include "../util/TextUtil.h"
#include <stdexcept>

// IFNULL(..., '') turns "not graded yet" into empty text
std::string Enrollment::selectSql() {
    return "SELECT enrollment_id, student_id, course_code, semester, academic_year, "
           "IFNULL(score, ''), IFNULL(letter_grade, ''), IFNULL(grade_point, '') "
           "FROM enrollment ";
}

Enrollment Enrollment::fromRow(const Row& row) {
    Enrollment e;
    e.enrollmentId = toInt(row[0]);
    e.studentId    = row[1];
    e.courseCode   = row[2];
    e.semester     = toInt(row[3]);
    e.academicYear = row[4];
    e.graded       = !row[5].empty();
    e.score        = toDouble(row[5]);
    e.letterGrade  = row[6];
    e.gradePoint   = toDouble(row[7]);
    return e;
}

std::vector<Enrollment> Enrollment::load(const std::string& whereAndOrder,
                                         const std::vector<std::string>& params) {
    std::vector<Enrollment> list;
    for (const Row& row : appDb().query(selectSql() + whereAndOrder, params)) {
        list.push_back(fromRow(row));
    }
    return list;
}

bool Enrollment::findById(int id, Enrollment& result) {
    std::vector<Enrollment> list = load("WHERE enrollment_id = ?", { std::to_string(id) });
    if (list.empty()) return false;
    result = list[0];
    return true;
}

std::vector<Enrollment> Enrollment::findByStudent(const std::string& studentId) {
    return load("WHERE student_id = ? ORDER BY academic_year, semester, course_code", { studentId });
}

std::vector<Enrollment> Enrollment::findByStudentInSemester(const std::string& studentId,
                                                            int sem, const std::string& year) {
    return load("WHERE student_id = ? AND semester = ? AND academic_year = ? ORDER BY course_code",
                { studentId, std::to_string(sem), year });
}

std::vector<Enrollment> Enrollment::findByCourse(const std::string& code, int sem, const std::string& year) {
    return load("WHERE course_code = ? AND semester = ? AND academic_year = ? ORDER BY student_id",
                { code, std::to_string(sem), year });
}

bool Enrollment::isRegistered(const std::string& student, const std::string& code,
                              int sem, const std::string& year) {
    return !appDb().query(
        "SELECT 1 FROM enrollment WHERE student_id = ? AND course_code = ? AND semester = ? AND academic_year = ?",
        { student, code, std::to_string(sem), year }).empty();
}

bool Enrollment::hasPassed(const std::string& student, const std::string& code) {
    return !appDb().query(
        "SELECT 1 FROM enrollment WHERE student_id = ? AND course_code = ? AND grade_point > 0",
        { student, code }).empty();
}

void Enrollment::setScore(double value) {
    if (value < 0.0 || value > 100.0)
        throw std::invalid_argument("Score must be between 0 and 100.");
    score = value;
    graded = true;
    computeLetterGrade();
}

// The grading scale from the briefing (placeholder: confirm against the Ashesi handbook)
void Enrollment::computeLetterGrade() {
    if      (score >= 80) { letterGrade = "A";  gradePoint = 4.0; }
    else if (score >= 75) { letterGrade = "B+"; gradePoint = 3.5; }
    else if (score >= 70) { letterGrade = "B";  gradePoint = 3.0; }
    else if (score >= 65) { letterGrade = "C+"; gradePoint = 2.5; }
    else if (score >= 60) { letterGrade = "C";  gradePoint = 2.0; }
    else if (score >= 55) { letterGrade = "D+"; gradePoint = 1.5; }
    else if (score >= 50) { letterGrade = "D";  gradePoint = 1.0; }
    else                  { letterGrade = "E";  gradePoint = 0.0; }
}

void Enrollment::insert() {
    appDb().execute(
        "INSERT INTO enrollment (student_id, course_code, semester, academic_year) VALUES (?, ?, ?, ?)",
        { studentId, courseCode, std::to_string(semester), academicYear });
    enrollmentId = static_cast<int>(appDb().lastInsertId());
}

void Enrollment::saveGrade() const {
    appDb().execute(
        "UPDATE enrollment SET score = ?, letter_grade = ?, grade_point = ? WHERE enrollment_id = ?",
        { formatNumber(score, 2), letterGrade, formatNumber(gradePoint, 1), std::to_string(enrollmentId) });
}

void Enrollment::remove() const {
    appDb().execute("DELETE FROM enrollment WHERE enrollment_id = ?", { std::to_string(enrollmentId) });
}

void Enrollment::clearGrade() {
    appDb().execute("UPDATE enrollment SET score = NULL, letter_grade = NULL, grade_point = NULL "
                    "WHERE enrollment_id = ?", { std::to_string(enrollmentId) });
    graded = false;
    score = 0.0;
    letterGrade = "";
    gradePoint = 0.0;
}
