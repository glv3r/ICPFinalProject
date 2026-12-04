// UserAccount.h
// A login account. Every person has exactly one.
// Passwords are never stored: only their SHA-256 hash is.

#pragma once
#include <string>

class UserAccount {
public:
    UserAccount() = default;

    // Checks the username and password. On success, fills this object and returns true.
    bool login(const std::string& username, const std::string& password);

    // Throws std::invalid_argument with a message if the old password is wrong
    // or the new one is too short.
    bool changePassword(const std::string& oldPassword, const std::string& newPassword);

    // Creating and removing accounts (used by AdminStaff)
    static void create(const std::string& username, const std::string& password,
                       const std::string& role, int personId);
    static void deleteForPerson(int personId);

    // Getters
    std::string getUsername() const { return username; }
    std::string getRole() const { return role; }        // "STUDENT", "FACULTY" or "ADMIN"
    int getPersonId() const { return personId; }
    bool getIsActive() const { return isActive; }

private:
    std::string username;
    std::string passwordHash;
    std::string role;
    int personId = 0;
    bool isActive = false;

    static std::string hashPassword(const std::string& password);
};
