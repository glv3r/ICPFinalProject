// Session.h
// Who is signed in right now. The Sign-in window sets it; every other screen reads it.
//   Session::current().getRole()      -> "ADMIN"
//   Session::current().getPersonId()  -> used to load the Student / Faculty / AdminStaff

#pragma once
#include "UserAccount.h"

namespace Session {
    UserAccount& current();
    bool isSignedIn();
    void signOut();
}
