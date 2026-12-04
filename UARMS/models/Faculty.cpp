// Faculty.cpp

#include "Faculty.h"
#include "../data/AppDb.h"
#include "../util/TextUtil.h"
#include <sstream>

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
    f.staffId              = row[9];
    f.departmentId         = toInt(row[10]);
    f.rank                 = row[11];
    f.highestQualification = row[12];
    f.specialization       = row[13];
    f.hireDate             = row[14];
    return f;
}

std::vector<Faculty> Faculty::findAll() {
    std::vector<Faculty> list;
    for (const Row& row : appDb().query(selectSql() + "ORDER BY p.last_name, p.first_name")) {
        list.push_back(fromRow(row));
    }
    return list;
}

bool Faculty::findById(const std::string& staffId, Faculty& result) {
    std::vector<Row> rows = appDb().query(selectSql() + "WHERE f.staff_id = ?", { staffId });
    if (rows.empty()) return false;
    result = fromRow(rows[0]);
    return true;
}

bool Faculty::findByPersonId(int personId, Faculty& result) {
    std::vector<Row> rows = appDb().query(selectSql() + "WHERE f.person_id = ?", { std::to_string(personId) });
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

// TODO: written with the Course and Enrollment classes.
std::vector<Student> Faculty::viewClassList(const std::string& courseCode) const {
    return {};
}

// TODO: written with the Enrollment class.
bool Faculty::assignGrade(int enrollmentId, double score) {
    return false;
}
