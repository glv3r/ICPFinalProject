// Session.cpp

#include "Session.h"
#include "Student.h"
#include "Faculty.h"
#include "AdminStaff.h"
#include <stdexcept>

namespace Session {
    UserAccount& current() {
        // One account object for the whole app; never deleted (see AppDb.cpp for why).
        static UserAccount* account = new UserAccount();
        return *account;
    }

    bool isSignedIn() {
        return !current().getUsername().empty();
    }

    void signOut() {
        current() = UserAccount();
    }

    std::unique_ptr<Person> loadPerson() {
        const std::string role = current().getRole();
        const int personId = current().getPersonId();

        if (role == "STUDENT") {
            auto student = std::make_unique<Student>();
            if (Student::findByPersonId(personId, *student)) return student;
        }
        else if (role == "FACULTY") {
            auto lecturer = std::make_unique<Faculty>();
            if (Faculty::findByPersonId(personId, *lecturer)) return lecturer;
        }
        else if (role == "ADMIN") {
            auto admin = std::make_unique<AdminStaff>();
            if (AdminStaff::findByPersonId(personId, *admin)) return admin;
        }
        throw std::runtime_error("No " + role + " record found for this login account.");
    }
}