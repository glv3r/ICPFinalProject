// AppDb.cpp
// Connection details live here and nowhere else.

#include "AppDb.h"

Database& appDb() {
    // Created the first time it's needed, then reused.
    // Deliberately never deleted: Windows closes the connection when the app exits,
    // which avoids shutdown errors in a mixed C++ / .NET program.
    static Database* db = new Database("localhost", "root", "", "uarms");
    return *db;
}
