// ReportGenerator.cpp

#include "ReportGenerator.h"
#include "Programme.h"
#include "Fee.h"
#include "../data/AppDb.h"
#include "../util/TextUtil.h"
#include <stdexcept>
#include <cmath>
#include <algorithm>

double ReportGenerator::computeCGPA(const std::string& studentId) const {
    std::vector<Row> rows = appDb().query(
        "SELECT IFNULL(SUM(e.grade_point * c.credit_hours), 0), IFNULL(SUM(c.credit_hours), 0) "
        "FROM enrollment e JOIN course c ON c.course_code = e.course_code "
        "WHERE e.student_id = ? AND e.score IS NOT NULL",
        { studentId });
    double points  = toDouble(rows[0][0]);
    double credits = toDouble(rows[0][1]);
    if (credits == 0.0) return 0.0;
    return std::round(points / credits * 100.0) / 100.0;   // 2 decimal places
}

std::string ReportGenerator::getDegreeClass(double cgpa) const {
    if (cgpa >= 3.60) return "First Class";
    if (cgpa >= 3.00) return "Second Class Upper";
    if (cgpa >= 2.50) return "Second Class Lower";
    if (cgpa >= 2.00) return "Third Class";
    return "Not eligible to graduate";
}

int ReportGenerator::creditsPassed(const std::string& studentId) const {
    std::vector<Row> rows = appDb().query(
        "SELECT IFNULL(SUM(c.credit_hours), 0) FROM enrollment e "
        "JOIN course c ON c.course_code = e.course_code "
        "WHERE e.student_id = ? AND e.grade_point > 0",
        { studentId });
    return static_cast<int>(toDouble(rows[0][0]));
}

Transcript ReportGenerator::generateTranscript(const std::string& studentId) const {
    Transcript t;
    if (!Student::findById(studentId, t.student))
        throw std::invalid_argument("No student with ID " + studentId + ".");

    Programme programme;
    if (Programme::findById(t.student.getProgrammeId(), programme))
        t.programmeName = programme.getName();

    // All graded courses, oldest semester first
    std::vector<Row> rows = appDb().query(
        "SELECT e.semester, e.academic_year, e.course_code, c.title, c.credit_hours, "
        "e.letter_grade, e.grade_point "
        "FROM enrollment e JOIN course c ON c.course_code = e.course_code "
        "WHERE e.student_id = ? AND e.score IS NOT NULL "
        "ORDER BY e.academic_year, e.semester, e.course_code",
        { studentId });

    // Group the rows into semesters
    for (const Row& row : rows) {
        int semester = toInt(row[0]);
        std::string year = row[1];
        if (t.semesters.empty() || t.semesters.back().semester != semester ||
            t.semesters.back().academicYear != year) {
            TranscriptSemester block;
            block.semester = semester;
            block.academicYear = year;
            t.semesters.push_back(block);
        }
        TranscriptLine line;
        line.courseCode  = row[2];
        line.title       = row[3];
        line.creditHours = toInt(row[4]);
        line.letterGrade = row[5];
        line.gradePoint  = toDouble(row[6]);
        t.semesters.back().lines.push_back(line);
    }

    // Semester GPAs and totals
    for (TranscriptSemester& block : t.semesters) {
        double points = 0.0;
        for (const TranscriptLine& line : block.lines) {
            points += line.gradePoint * line.creditHours;
            block.credits += line.creditHours;
        }
        block.gpa = block.credits > 0 ? std::round(points / block.credits * 100.0) / 100.0 : 0.0;
        t.totalCredits += block.credits;
    }

    t.cgpa = computeCGPA(studentId);
    t.degreeClass = getDegreeClass(t.cgpa);
    return t;
}

std::vector<GraduationCheck> ReportGenerator::generateGraduatingList(const std::string& academicYear) const {
    // "2026/2027" -> students in year group 2027
    std::string finalYear = academicYear.size() >= 9 ? academicYear.substr(5, 4) : academicYear;

    std::vector<GraduationCheck> list;
    for (const Student& student : Student::findAll()) {
        if (std::to_string(student.getYearGroup()) != finalYear) continue;
        if (student.getStatus() != "Active") continue;

        GraduationCheck check;
        check.student = student;
        Programme programme;
        if (Programme::findById(student.getProgrammeId(), programme)) {
            check.programmeName = programme.getName();
            check.creditsRequired = programme.getRequiredCredits();
        }
        check.creditsEarned = creditsPassed(student.getStudentId());
        check.cgpa = computeCGPA(student.getStudentId());
        check.degreeClass = getDegreeClass(check.cgpa);
        double balance = Fee::totalBalanceForStudent(student.getStudentId());

        // The three rules from the briefing's assumptions
        if (balance > 0.005)
            check.reason = "Unpaid fees: GHS " + formatNumber(balance, 2);
        else if (check.creditsEarned < check.creditsRequired)
            check.reason = "Credits: " + std::to_string(check.creditsEarned) + " of " +
                           std::to_string(check.creditsRequired) + " required";
        else if (check.cgpa < 2.0)
            check.reason = "CGPA " + formatNumber(check.cgpa, 2) + ", below 2.00";
        check.eligible = check.reason.empty();

        list.push_back(check);
    }

    // Eligible first, then highest CGPA first
    std::sort(list.begin(), list.end(), [](const GraduationCheck& a, const GraduationCheck& b) {
        if (a.eligible != b.eligible) return a.eligible;
        return a.cgpa > b.cgpa;
    });
    return list;
}
