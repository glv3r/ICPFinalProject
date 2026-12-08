// Faculty.cpp

#include "Faculty.h"
#include "Course.h"
#include "Enrollment.h"
#include "../data/AppDb.h"
#include "../util/AppConfig.h"
#include "../util/TextUtil.h"
#include <sstream>
#include <stdexcept>
#include <iomanip>

// `rank` has backticks because RANK is a reserved word in newer MySQL versions.
std::string Faculty::selectSql() {
    return "SELECT " + personColumns() + ", "
        "f.staff_id, f.department_id, f.`rank`, f.highest_qualification, "
        "f.specialization, DATE_FORMAT(f.hire_date, '%Y-%m-%d') "
        "FROM faculty f JOIN person p ON p.person_id = f.person_id ";
}

Faculty Faculty::fromRow(const Row& row) {
    Faculty f;
    f.loadPersonColumns(row);          // columns 0-8
    f.staffId = row[9];
    f.departmentId = toInt(row[10]);
    f.rank = row[11];
    f.highestQualification = row[12];
    f.specialization = row[13];
    f.hireDate = row[14];
    return f;
}

std::vector<Faculty> Faculty::findAll() {
    std::vector<Faculty> list;
    for (const Row& row : appDb().query(selectSql() + "ORDER BY p.last_name, p.first_name")) {
        list.push_back(fromRow(row));
    }
    return list;
}

bool Faculty::findById(const std::string& id, Faculty& result) {
    std::vector<Row> rows = appDb().query(selectSql() + "WHERE f.staff_id = ?", { id });
    if (rows.empty()) return false;
    result = fromRow(rows[0]);
    return true;
}

bool Faculty::findByPersonId(int id, Faculty& result) {
    std::vector<Row> rows = appDb().query(selectSql() + "WHERE f.person_id = ?", { std::to_string(id) });
    if (rows.empty()) return false;
    result = fromRow(rows[0]);
    return true;
}

void Faculty::insertFacultyRow() const {
    appDb().execute(
        "INSERT INTO faculty (staff_id, person_id, department_id, `rank`, highest_qualification, "
        "specialization, hire_date) VALUES (?, ?, ?, ?, ?, ?, NULLIF(?, ''))",
        { staffId, std::to_string(personId), std::to_string(departmentId), rank,
          highestQualification, specialization, hireDate });
}

void Faculty::updateFacultyRow() const {
    appDb().execute(
        "UPDATE faculty SET department_id = ?, `rank` = ?, highest_qualification = ?, "
        "specialization = ?, hire_date = NULLIF(?, '') WHERE staff_id = ?",
        { std::to_string(departmentId), rank, highestQualification, specialization, hireDate, staffId });
}

void Faculty::deleteFacultyRow() const {
    appDb().execute("DELETE FROM faculty WHERE staff_id = ?", { staffId });
}

std::string Faculty::displayProfile() const {
    std::ostringstream text;
    text << "Lecturer: " << getFullName() << "\n"
        << "Staff ID: " << staffId << "\n"
        << "Rank: " << rank << "\n"
        << "Qualification: " << highestQualification << "\n"
        << "Specialization: " << specialization << "\n"
        << "Email: " << email;
    return text.str();
}

// Security rule from the briefing: lecturers only see and grade their own courses.
void Faculty::checkTeaches(const std::string& courseCode) const {
    Course course;
    if (!Course::findById(courseCode, course))
        throw std::invalid_argument("No course with code " + courseCode + ".");
    if (course.getLecturerId() != staffId)
        throw std::invalid_argument("You do not teach " + courseCode + ".");
}

std::vector<Student> Faculty::viewClassList(const std::string& courseCode) const {
    checkTeaches(courseCode);
    return Student::findByCourse(courseCode, AppConfig::CURRENT_SEMESTER, AppConfig::CURRENT_ACADEMIC_YEAR);
}

bool Faculty::assignGrade(int enrollmentId, double score) {
    Enrollment enrollment;
    if (!Enrollment::findById(enrollmentId, enrollment))
        throw std::invalid_argument("Enrollment record not found.");
    checkTeaches(enrollment.getCourseCode());

    enrollment.setScore(score);   // checks 0-100 and works out the letter grade
    enrollment.saveGrade();
    return true;
}

std::string Faculty::generateId() {
    int count = toInt(appDb().query("SELECT COUNT(*) FROM faculty")[0][0]);
    for (int n = count + 1; ; ++n) {
        std::ostringstream id;
        id << "FAC-" << std::setw(4) << std::setfill('0') << n;
        Faculty existing;
        if (!findById(id.str(), existing)) return id.str();
    }
}
bool Faculty::removeGrade(int enrollmentId) {
    Enrollment enrollment;
    if (!Enrollment::findById(enrollmentId, enrollment))
        throw std::invalid_argument("Enrollment record not found.");
    checkTeaches(enrollment.getCourseCode());
    enrollment.clearGrade();
    return true;
}
