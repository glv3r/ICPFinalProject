// Session.cpp

#include "Session.h"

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
}
