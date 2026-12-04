// AppDb.h
// The ONE database connection the whole app shares.
// Any class that needs the database calls appDb():
//   appDb().query("SELECT ...");

#pragma once
#include "Database.h"

Database& appDb();
