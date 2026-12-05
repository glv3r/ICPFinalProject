// ReportGenerator.h
// Builds the transcript and the graduating list. Has no table of its own:
// it reads Student and Enrollment data (a dependency in the class diagram).
// It returns the report as data; the screen decides how to show or print it.

#pragma once
#include <string>
#include <vector>
#include "Student.h"

// One course line on a transcript
struct TranscriptLine {
    std::string courseCode;
    std::string title;
    int creditHours = 0;
    std::string letterGrade;
    double gradePoint = 0.0;
};

// One semester block on a transcript
struct TranscriptSemester {
    int semester = 1;
    std::string academicYear;
    std::vector<TranscriptLine> lines;
    int credits = 0;
    double gpa = 0.0;
};

struct Transcript {
    Student student;
    std::string programmeName;
    std::vector<TranscriptSemester> semesters;   // oldest first, graded courses only
    int totalCredits = 0;
    double cgpa = 0.0;
    std::string degreeClass;
};

// One row of the graduating list
struct GraduationCheck {
    Student student;
    std::string programmeName;
    int creditsEarned = 0;
    int creditsRequired = 0;
    double cgpa = 0.0;
    std::string degreeClass;
    bool eligible = false;
    std::string reason;   // why not eligible ("" when eligible)
};

class ReportGenerator {
public:
    // Throws std::invalid_argument if the student doesn't exist
    Transcript generateTranscript(const std::string& studentId) const;

    // Final-year students for that year ("2026/2027" -> year group 2027): eligible ones first
    std::vector<GraduationCheck> generateGraduatingList(const std::string& academicYear) const;

    // CGPA = sum(grade point x credit hours) / sum(credit hours), graded courses only
    double computeCGPA(const std::string& studentId) const;

    // "First Class", "Second Class Upper", ... (placeholder thresholds from the briefing)
    std::string getDegreeClass(double cgpa) const;

private:
    int creditsPassed(const std::string& studentId) const;
};
