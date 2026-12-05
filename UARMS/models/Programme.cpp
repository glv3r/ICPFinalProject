// Programme.cpp

#include "Programme.h"
#include "Course.h"
#include "../data/AppDb.h"
#include "../util/TextUtil.h"
#include <stdexcept>

static const std::string SELECT_PROGRAMMES =
    "SELECT programme_id, name, degree_type, required_credits, department_id FROM programme ";

Programme Programme::fromRow(const Row& row) {
    Programme p;
    p.programmeId     = toInt(row[0]);
    p.name            = row[1];
    p.degreeType      = row[2];
    p.requiredCredits = toInt(row[3]);
    p.departmentId    = toInt(row[4]);
    return p;
}

std::vector<Programme> Programme::findAll() {
    std::vector<Programme> list;
    for (const Row& row : appDb().query(SELECT_PROGRAMMES + "ORDER BY name")) {
        list.push_back(fromRow(row));
    }
    return list;
}

std::vector<Programme> Programme::findByDepartment(int departmentId) {
    std::vector<Programme> list;
    for (const Row& row : appDb().query(SELECT_PROGRAMMES + "WHERE department_id = ? ORDER BY name",
                                        { std::to_string(departmentId) })) {
        list.push_back(fromRow(row));
    }
    return list;
}

bool Programme::findById(int id, Programme& result) {
    std::vector<Row> rows = appDb().query(SELECT_PROGRAMMES + "WHERE programme_id = ?", { std::to_string(id) });
    if (rows.empty()) return false;
    result = fromRow(rows[0]);
    return true;
}

int Programme::countStudents() const {
    return toInt(appDb().query("SELECT COUNT(*) FROM student WHERE programme_id = ?",
                               { std::to_string(programmeId) })[0][0]);
}

void Programme::validate() const {
    if (name.empty() || degreeType.empty())
        throw std::invalid_argument("Programme name and degree type are required.");
    if (requiredCredits <= 0)
        throw std::invalid_argument("Required credits must be more than 0.");
    if (departmentId <= 0)
        throw std::invalid_argument("Choose a department.");
}

void Programme::insert() {
    validate();
    appDb().execute(
        "INSERT INTO programme (name, degree_type, required_credits, department_id) VALUES (?, ?, ?, ?)",
        { name, degreeType, std::to_string(requiredCredits), std::to_string(departmentId) });
    programmeId = static_cast<int>(appDb().lastInsertId());
}

void Programme::update() const {
    validate();
    appDb().execute(
        "UPDATE programme SET name = ?, degree_type = ?, required_credits = ?, department_id = ? "
        "WHERE programme_id = ?",
        { name, degreeType, std::to_string(requiredCredits), std::to_string(departmentId),
          std::to_string(programmeId) });
}

void Programme::remove() const {
    if (countStudents() > 0)
        throw std::invalid_argument(name + " cannot be deleted because students are enrolled in it.");
    appDb().execute("DELETE FROM programme_course WHERE programme_id = ?", { std::to_string(programmeId) });
    appDb().execute("DELETE FROM programme WHERE programme_id = ?", { std::to_string(programmeId) });
}

void Programme::addCourse(const Course& course) const {
    // INSERT IGNORE: adding a course that's already linked does nothing instead of failing
    appDb().execute("INSERT IGNORE INTO programme_course (programme_id, course_code) VALUES (?, ?)",
                    { std::to_string(programmeId), course.getCourseCode() });
}
