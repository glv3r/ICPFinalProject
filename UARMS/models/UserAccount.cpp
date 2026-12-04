// UserAccount.cpp

#include "UserAccount.h"
#include "../data/AppDb.h"
#include "../util/StringConvert.h"
#include "../util/TextUtil.h"
#include <stdexcept>

// SHA-256 of the password, as 64 lowercase hex characters.
// Gives the same result as MySQL's SHA2('password', 256), used in the test data.
std::string UserAccount::hashPassword(const std::string& password) {
    using namespace System;
    using namespace System::Text;
    using namespace System::Security::Cryptography;

    array<Byte>^ bytes = Encoding::UTF8->GetBytes(toManaged(password));
    array<Byte>^ hash = SHA256::Create()->ComputeHash(bytes);
    return toStd(BitConverter::ToString(hash)->Replace("-", "")->ToLower());
}

bool UserAccount::login(const std::string& usernameIn, const std::string& password) {
    std::vector<Row> rows = appDb().query(
        "SELECT username, password_hash, role, person_id, IF(is_active, 1, 0) "
        "FROM user_account WHERE username = ?", { usernameIn });

    if (rows.empty()) return false;                          // no such user
    const Row& row = rows[0];
    if (row[1] != hashPassword(password)) return false;      // wrong password
    if (row[4] != "1") return false;                         // account switched off

    username     = row[0];
    passwordHash = row[1];
    role         = row[2];
    personId     = toInt(row[3]);
    isActive     = true;
    return true;
}

bool UserAccount::changePassword(const std::string& oldPassword, const std::string& newPassword) {
    if (hashPassword(oldPassword) != passwordHash) {
        throw std::invalid_argument("The current password is wrong.");
    }
    if (newPassword.size() < 8) {
        throw std::invalid_argument("The new password must be at least 8 characters.");
    }
    std::string newHash = hashPassword(newPassword);
    appDb().execute("UPDATE user_account SET password_hash = ? WHERE username = ?", { newHash, username });
    passwordHash = newHash;
    return true;
}

void UserAccount::create(const std::string& username, const std::string& password,
                         const std::string& role, int personId) {
    appDb().execute(
        "INSERT INTO user_account (username, password_hash, role, person_id, is_active) "
        "VALUES (?, ?, ?, ?, 1)",
        { username, hashPassword(password), role, std::to_string(personId) });
}

void UserAccount::deleteForPerson(int personId) {
    appDb().execute("DELETE FROM user_account WHERE person_id = ?", { std::to_string(personId) });
}
