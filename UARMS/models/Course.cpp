// Course.cpp

#include "Course.h"
#include "../data/AppDb.h"
#include "../util/TextUtil.h"
#include <stdexcept>
#include <algorithm>

// The last column collects the prerequisites into one text: "CS 112,MATH 211"
std::string Course::selectSql() {
    return "SELECT c.course_code, c.title, c.credit_hours, c.level, IFNULL(c.lecturer_id, ''), "
           "IF(c.is_active, 1, 0), "
           "(SELECT GROUP_CONCAT(cp.prerequisite_code ORDER BY cp.prerequisite_code SEPARATOR ',') "
           " FROM course_prerequisite cp WHERE cp.course_code = c.course_code) "
           "FROM course c ";
}

Course Course::fromRow(const Row& row) {
    Course c;
    c.courseCode    = row[0];
    c.title         = row[1];
    c.creditHours   = toInt(row[2]);
    c.level         = toInt(row[3]);
    c.lecturerId    = row[4];
    c.isActive      = (row[5] == "1");
    c.prerequisites = splitCsv(row[6]);
    return c;
}

std::vector<Course> Course::findAll(bool includeInactive) {
    std::string sql = selectSql();
    if (!includeInactive) sql += "WHERE c.is_active = 1 ";
    std::vector<Course> list;
    for (const Row& row : appDb().query(sql + "ORDER BY c.course_code")) {
        list.push_back(fromRow(row));
    }
    return list;
}

std::vector<Course> Course::findByLecturer(const std::string& staffId) {
    std::vector<Course> list;
    for (const Row& row : appDb().query(selectSql() + "WHERE c.lecturer_id = ? ORDER BY c.course_code",
                                        { staffId })) {
        list.push_back(fromRow(row));
    }
    return list;
}

std::vector<Course> Course::findByProgramme(int programmeId) {
    std::vector<Course> list;
    for (const Row& row : appDb().query(
             selectSql() + "JOIN programme_course pc ON pc.course_code = c.course_code "
                           "WHERE pc.programme_id = ? ORDER BY c.course_code",
             { std::to_string(programmeId) })) {
        list.push_back(fromRow(row));
    }
    return list;
}

bool Course::findById(const std::string& code, Course& result) {
    std::vector<Row> rows = appDb().query(selectSql() + "WHERE c.course_code = ?", { code });
    if (rows.empty()) return false;
    result = fromRow(rows[0]);
    return true;
}

std::string Course::getDetails() const {
    return courseCode + " - " + title + " (" + std::to_string(creditHours) + " credits)";
}

void Course::validate() const {
    if (courseCode.empty() || title.empty())
        throw std::invalid_argument("Course code and title are required.");
    if (creditHours <= 0)
        throw std::invalid_argument("Credit hours must be more than 0.");
    if (std::find(prerequisites.begin(), prerequisites.end(), courseCode) != prerequisites.end())
        throw std::invalid_argument("A course cannot be its own prerequisite.");
}

void Course::savePrerequisites() const {
    appDb().execute("DELETE FROM course_prerequisite WHERE course_code = ?", { courseCode });
    for (const std::string& prerequisite : prerequisites) {
        appDb().execute("INSERT INTO course_prerequisite (course_code, prerequisite_code) VALUES (?, ?)",
                        { courseCode, prerequisite });
    }
}

void Course::insert() const {
    validate();
    appDb().execute(
        "INSERT INTO course (course_code, title, credit_hours, level, lecturer_id, is_active) "
        "VALUES (?, ?, ?, ?, NULLIF(?, ''), ?)",
        { courseCode, title, std::to_string(creditHours), std::to_string(level), lecturerId,
          isActive ? "1" : "0" });
    savePrerequisites();
}

void Course::update() const {
    validate();
    appDb().execute(
        "UPDATE course SET title = ?, credit_hours = ?, level = ?, lecturer_id = NULLIF(?, ''), "
        "is_active = ? WHERE course_code = ?",
        { title, std::to_string(creditHours), std::to_string(level), lecturerId,
          isActive ? "1" : "0", courseCode });
    savePrerequisites();
}

std::vector<int> Course::getProgrammeIds() const {
    std::vector<int> ids;
    for (const Row& row : appDb().query("SELECT programme_id FROM programme_course WHERE course_code = ?",
                                        { courseCode })) {
        ids.push_back(toInt(row[0]));
    }
    return ids;
}

void Course::setProgrammes(const std::vector<int>& programmeIds) const {
    appDb().execute("DELETE FROM programme_course WHERE course_code = ?", { courseCode });
    for (int id : programmeIds) {
        appDb().execute("INSERT INTO programme_course (programme_id, course_code) VALUES (?, ?)",
                        { std::to_string(id), courseCode });
    }
}

bool Course::hasEnrollments(const std::string& code) {
    return !appDb().query("SELECT 1 FROM enrollment WHERE course_code = ? LIMIT 1", { code }).empty();
}

void Course::remove() const {
    if (hasEnrollments(courseCode)) {
        throw std::invalid_argument(courseCode + " cannot be deleted because students have enrolled in it.\n\n"
                                    "Mark it inactive instead, so their transcripts stay correct.");
    }
    appDb().execute("DELETE FROM programme_course WHERE course_code = ?", { courseCode });
    appDb().execute("DELETE FROM course_prerequisite WHERE course_code = ? OR prerequisite_code = ?",
                    { courseCode, courseCode });
    appDb().execute("DELETE FROM course WHERE course_code = ?", { courseCode });
}
