// Student.cpp

#include "Student.h"
#include "Course.h"
#include "Enrollment.h"
#include "Fee.h"
#include "../data/AppDb.h"
#include "../util/AppConfig.h"
#include "../util/TextUtil.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

// Person columns (0-8) first, then the student columns (9-16) in the order fromRow() reads them.
std::string Student::selectSql() {
    return "SELECT " + personColumns() + ", "
        "s.student_id, s.programme_id, s.year_group, "
        "DATE_FORMAT(s.admission_date, '%Y-%m-%d'), s.previous_school, "
        "s.guardian_name, s.guardian_phone, s.status "
        "FROM student s JOIN person p ON p.person_id = s.person_id ";
}

Student Student::fromRow(const Row& row) {
    Student s;
    s.loadPersonColumns(row);          // columns 0-8, written once in Person
    s.studentId = row[9];
    s.programmeId = toInt(row[10]);
    s.yearGroup = toInt(row[11]);
    s.admissionDate = row[12];
    s.previousSchool = row[13];
    s.guardianName = row[14];
    s.guardianPhone = row[15];
    s.status = row[16];
    return s;
}

std::vector<Student> Student::findAll() {
    std::vector<Student> students;
    for (const Row& row : appDb().query(selectSql() + "ORDER BY p.last_name, p.first_name")) {
        students.push_back(fromRow(row));
    }
    return students;
}

bool Student::findById(const std::string& id, Student& result) {
    std::vector<Row> rows = appDb().query(selectSql() + "WHERE s.student_id = ?", { id });
    if (rows.empty()) return false;
    result = fromRow(rows[0]);
    return true;
}

bool Student::findByPersonId(int id, Student& result) {
    std::vector<Row> rows = appDb().query(selectSql() + "WHERE s.person_id = ?", { std::to_string(id) });
    if (rows.empty()) return false;
    result = fromRow(rows[0]);
    return true;
}

std::vector<Student> Student::findByCourse(const std::string& courseCode,
    int semester, const std::string& academicYear) {
    std::vector<Student> students;
    for (const Row& row : appDb().query(
        selectSql() + "JOIN enrollment e ON e.student_id = s.student_id "
        "WHERE e.course_code = ? AND e.semester = ? AND e.academic_year = ? "
        "ORDER BY p.last_name, p.first_name",
        { courseCode, std::to_string(semester), academicYear })) {
        students.push_back(fromRow(row));
    }
    return students;
}

bool Student::exists(const std::string& id) {
    return !appDb().query("SELECT 1 FROM student WHERE student_id = ?", { id }).empty();
}

// A 4-digit number followed by the year group: 0004 + 2027 -> "00042027"
std::string Student::generateId(int year) {
    int count = toInt(appDb().query("SELECT COUNT(*) FROM student")[0][0]);
    for (int n = count + 1; ; ++n) {
        std::ostringstream id;
        id << std::setw(4) << std::setfill('0') << (n % 10000) << year;
        if (!exists(id.str())) return id.str();
    }
}

void Student::insertStudentRow() const {
    appDb().execute(
        "INSERT INTO student (student_id, person_id, programme_id, year_group, admission_date, "
        "previous_school, guardian_name, guardian_phone, status) "
        "VALUES (?, ?, ?, ?, NULLIF(?, ''), ?, ?, ?, ?)",
        { studentId, std::to_string(personId), std::to_string(programmeId), std::to_string(yearGroup),
          admissionDate, previousSchool, guardianName, guardianPhone, status });
}

void Student::updateStudentRow() const {
    appDb().execute(
        "UPDATE student SET programme_id = ?, year_group = ?, admission_date = NULLIF(?, ''), "
        "previous_school = ?, guardian_name = ?, guardian_phone = ?, status = ? WHERE student_id = ?",
        { std::to_string(programmeId), std::to_string(yearGroup), admissionDate,
          previousSchool, guardianName, guardianPhone, status, studentId });
}

void Student::deleteStudentRow() const {
    appDb().execute("DELETE FROM student WHERE student_id = ?", { studentId });
}

std::string Student::displayProfile() const {
    std::ostringstream text;
    text << "Student: " << getFullName() << "\n"
        << "Student ID: " << studentId << "\n"
        << "Year group: " << yearGroup << "\n"
        << "Email: " << email << "\n"
        << "Guardian: " << guardianName << " (" << guardianPhone << ")\n"
        << "Status: " << status;
    return text.str();
}

// The checks from "A student registers for a semester course" in the briefing.
std::string Student::checkCanRegister(const std::string& courseCode) const {
    Course course;
    if (!Course::findById(courseCode, course) || !course.getIsActive())
        return "Not open for registration";

    if (Enrollment::isRegistered(studentId, courseCode,
        AppConfig::CURRENT_SEMESTER, AppConfig::CURRENT_ACADEMIC_YEAR))
        return "Already registered";

    double balance = Fee::totalBalanceForStudent(studentId);
    if (balance > 0.005)
        return "Unpaid fees: GHS " + formatNumber(balance, 2);

    for (const std::string& prerequisite : course.getPrerequisites()) {
        if (!Enrollment::hasPassed(studentId, prerequisite))
            return "Missing " + prerequisite;
    }
    return "";
}

bool Student::registerCourse(const std::string& courseCode) {
    std::string reason = checkCanRegister(courseCode);
    if (!reason.empty())
        throw std::invalid_argument("You cannot register for " + courseCode + ": " + reason + ".");

    Enrollment enrollment;
    enrollment.setStudentId(studentId);
    enrollment.setCourseCode(courseCode);
    enrollment.setSemester(AppConfig::CURRENT_SEMESTER);
    enrollment.setAcademicYear(AppConfig::CURRENT_ACADEMIC_YEAR);
    enrollment.insert();
    return true;
}

bool Student::dropCourse(const std::string& courseCode) {
    for (const Enrollment& e : Enrollment::findByStudentInSemester(
        studentId, AppConfig::CURRENT_SEMESTER, AppConfig::CURRENT_ACADEMIC_YEAR)) {
        if (e.getCourseCode() == courseCode) {
            if (e.isGraded())
                throw std::invalid_argument(courseCode + " has already been graded and cannot be dropped.");
            e.remove();
            return true;
        }
    }
    throw std::invalid_argument("You are not registered for " + courseCode + " this semester.");
}