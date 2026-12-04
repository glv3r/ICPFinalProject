// Session.h
// Who is signed in right now. The Sign-in window sets it; every other screen reads it.
//   Session::current().getRole()      -> "ADMIN"
//   Session::loadPerson()->getFullName()

#pragma once
#include "UserAccount.h"
#include "Person.h"
#include <memory>

namespace Session {
    UserAccount& current();
    bool isSignedIn();
    void signOut();

    // Loads the signed-in user as the right kind of Person:
    // a Student, Faculty or AdminStaff object, behind one Person pointer.
    // Callers don't need to know which: person->getFullName(), person->displayProfile()
    // work for all three (polymorphism).
    std::unique_ptr<Person> loadPerson();
}