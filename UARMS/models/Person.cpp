// Person.cpp

#include "Person.h"
#include "../data/AppDb.h"
#include "../util/TextUtil.h"

std::string Person::getFullName() const {
    return firstName + " " + lastName;
}

std::string Person::personColumns() {
    return "p.person_id, p.first_name, p.last_name, "
        "DATE_FORMAT(p.date_of_birth, '%Y-%m-%d'), p.gender, p.nationality, "
        "p.email, p.phone, p.address";
}

void Person::loadPersonColumns(const Row& row) {
    personId = toInt(row[0]);
    firstName = row[1];
    lastName = row[2];
    dateOfBirth = row[3];
    gender = row[4];
    nationality = row[5];
    email = row[6];
    phone = row[7];
    address = row[8];
}

void Person::insertPersonRow() {
    // NULLIF(?, '') stores an empty date as NULL instead of failing
    appDb().execute(
        "INSERT INTO person (first_name, last_name, date_of_birth, gender, nationality, email, phone, address) "
        "VALUES (?, ?, NULLIF(?, ''), ?, ?, ?, ?, ?)",
        { firstName, lastName, dateOfBirth, gender, nationality, email, phone, address });
    personId = static_cast<int>(appDb().lastInsertId());
}

void Person::updatePersonRow() const {
    appDb().execute(
        "UPDATE person SET first_name = ?, last_name = ?, date_of_birth = NULLIF(?, ''), gender = ?, "
        "nationality = ?, email = ?, phone = ?, address = ? WHERE person_id = ?",
        { firstName, lastName, dateOfBirth, gender, nationality, email, phone, address,
          std::to_string(personId) });
}

void Person::deletePersonRow() const {
    appDb().execute("DELETE FROM person WHERE person_id = ?", { std::to_string(personId) });
}