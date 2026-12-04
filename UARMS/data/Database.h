// Database.h
// The only class in UARMS that talks to MySQL (through XAMPP).
// Every query goes through here, always with parameters (blocks SQL injection).
//
// Uses only standard C++ types, so the model classes (Student, Course, ...)
// can call it with plain std::string values.

#pragma once
#include <string>
#include <vector>
#include <memory>

// One result row: each column's value as text ("" when the value is NULL).
using Row = std::vector<std::string>;

class Database {
public:
    // Opens the connection. Throws std::runtime_error if it fails.
    // XAMPP default: host "localhost", user "root", empty password "".
    Database(const std::string& host, const std::string& user,
             const std::string& password, const std::string& schema);
    ~Database();

    // Runs a SELECT. Write ? in the SQL for each value and pass the values in params:
    //   db.query("SELECT * FROM student WHERE student_id = ?", { "51322027" });
    std::vector<Row> query(const std::string& statement,
                           const std::vector<std::string>& params = {});

    // Runs an INSERT, UPDATE or DELETE. Returns how many rows changed.
    int execute(const std::string& statement,
                const std::vector<std::string>& params = {});

    // The AUTO_INCREMENT id created by the last INSERT on this connection
    // (e.g. the new person_id, needed before inserting into student).
    long long lastInsertId();

    // Not copyable: one object = one open connection.
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

private:
    struct Impl;                 // defined in Database.cpp; holds the MySqlConnection
    std::unique_ptr<Impl> impl;
};
