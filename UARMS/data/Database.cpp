// Database.cpp
// Uses MySql.Data.dll (MySQL Connector/NET), the same library as the Week 11 lab.
// Compile this file WITH /clr (the default in a CLR project - change nothing).
// Needs a project reference to MySql.Data.dll (References > Add Reference > Browse).

#include "Database.h"
#include "../util/StringConvert.h"
#include <stdexcept>
#include <vcclr.h>   // gcroot: lets a normal C++ struct hold a .NET object

using namespace System;
using namespace MySql::Data::MySqlClient;

struct Database::Impl {
    gcroot<MySqlConnection^> conn;
};

// Turns each ? in the SQL into a named parameter @p1, @p2, ...
// (MySql.Data expects named parameters). ? inside quotes is left alone.
static String^ toNamedParams(const std::string& sql) {
    std::string out;
    int count = 0;
    char quote = 0;                       // 0 = not inside a quoted string
    for (char c : sql) {
        if (quote != 0) {                 // inside '...' or "..."
            out += c;
            if (c == quote) quote = 0;
        }
        else if (c == '\'' || c == '"') {
            quote = c;
            out += c;
        }
        else if (c == '?') {
            out += "@p" + std::to_string(++count);
        }
        else {
            out += c;
        }
    }
    return toManaged(out);
}

// Gives @p1, @p2, ... their values.
static void bindParams(MySqlCommand^ cmd, const std::vector<std::string>& params) {
    for (size_t i = 0; i < params.size(); ++i) {
        cmd->Parameters->AddWithValue(String::Format("@p{0}", static_cast<int>(i + 1)),
                                      toManaged(params[i]));
    }
}

Database::Database(const std::string& host, const std::string& user,
                   const std::string& password, const std::string& schema)
    : impl(std::make_unique<Impl>())
{
    String^ connectionString = String::Format(
        "server={0};port=3306;user id={1};password={2};database={3}",
        toManaged(host), toManaged(user), toManaged(password), toManaged(schema));

    try {
        impl->conn = gcnew MySqlConnection(connectionString);
        impl->conn->Open();
    }
    catch (MySqlException^ ex) {
        throw std::runtime_error("Could not connect to the database. Is MySQL running in XAMPP?\n"
                                 + toStd(ex->Message));
    }
}

Database::~Database() {
    MySqlConnection^ c = impl->conn;
    if (c != nullptr) {
        c->Close();
    }
}

std::vector<Row> Database::query(const std::string& statement,
                                 const std::vector<std::string>& params) {
    std::vector<Row> rows;
    try {
        MySqlCommand^ cmd = gcnew MySqlCommand(toNamedParams(statement), impl->conn);
        bindParams(cmd, params);

        MySqlDataReader^ reader = cmd->ExecuteReader();
        try {
            while (reader->Read()) {
                Row row;
                for (int c = 0; c < reader->FieldCount; ++c) {
                    // Tip: for DATE columns, SELECT DATE_FORMAT(col, '%Y-%m-%d')
                    // so the text doesn't depend on Windows' date settings.
                    row.push_back(reader->IsDBNull(c) ? "" : toStd(reader->GetValue(c)->ToString()));
                }
                rows.push_back(row);
            }
        }
        finally {
            reader->Close();              // must close before the next command runs
        }
    }
    catch (MySqlException^ ex) {
        throw std::runtime_error("Query failed: " + toStd(ex->Message));
    }
    return rows;
}

int Database::execute(const std::string& statement,
                      const std::vector<std::string>& params) {
    try {
        MySqlCommand^ cmd = gcnew MySqlCommand(toNamedParams(statement), impl->conn);
        bindParams(cmd, params);
        return cmd->ExecuteNonQuery();
    }
    catch (MySqlException^ ex) {
        throw std::runtime_error("Update failed: " + toStd(ex->Message));
    }
}

long long Database::lastInsertId() {
    MySqlCommand^ cmd = gcnew MySqlCommand("SELECT LAST_INSERT_ID()", impl->conn);
    return Convert::ToInt64(cmd->ExecuteScalar());
}
