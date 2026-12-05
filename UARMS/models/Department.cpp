// Department.cpp

#include "Department.h"
#include "Programme.h"
#include "../data/AppDb.h"
#include "../util/TextUtil.h"
#include <stdexcept>

static const std::string SELECT_DEPARTMENTS =
    "SELECT department_id, name, code FROM department ";

Department Department::fromRow(const Row& row) {
    Department d;
    d.departmentId = toInt(row[0]);
    d.name = row[1];
    d.code = row[2];
    return d;
}

std::vector<Department> Department::findAll() {
    std::vector<Department> list;
    for (const Row& row : appDb().query(SELECT_DEPARTMENTS + "ORDER BY name")) {
        list.push_back(fromRow(row));
    }
    return list;
}

bool Department::findById(int id, Department& result) {
    std::vector<Row> rows = appDb().query(SELECT_DEPARTMENTS + "WHERE department_id = ?", { std::to_string(id) });
    if (rows.empty()) return false;
    result = fromRow(rows[0]);
    return true;
}

void Department::validate() const {
    if (name.empty() || code.empty())
        throw std::invalid_argument("Department name and code are required.");
}

void Department::insert() {
    validate();
    appDb().execute("INSERT INTO department (name, code) VALUES (?, ?)", { name, code });
    departmentId = static_cast<int>(appDb().lastInsertId());
}

void Department::update() const {
    validate();
    appDb().execute("UPDATE department SET name = ?, code = ? WHERE department_id = ?",
                    { name, code, std::to_string(departmentId) });
}

void Department::remove() const {
    try {
        // programme.department_id is ON DELETE CASCADE, so its programmes go too
        appDb().execute("DELETE FROM department WHERE department_id = ?", { std::to_string(departmentId) });
    }
    catch (const std::exception& ex) {
        if (std::string(ex.what()).find("foreign key") != std::string::npos)
            throw std::invalid_argument(name + " cannot be deleted: one of its programmes still has students or faculty.");
        throw;
    }
}

void Department::addProgramme(Programme& programme) const {
    programme.setDepartmentId(departmentId);
    programme.insert();
}
