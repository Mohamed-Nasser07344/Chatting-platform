
#pragma once

#include <vector>
#include <string>

#include "User.h"
#include "HashMap.h"

using namespace std;

class UserManager
{
private:

    HashMap<string, User> users;
    vector<string> registeredUsernames;

public:

    // Register a new user
    bool registerUser(
        const string& username,
        const string& password,
        const string& displayName,
        string& message
    );


    bool userExists(const string& username) const;


    // Login existing user
    const User* login(
        const string& username,
        const string& password
    ) const;

    // Get number of registered users
    size_t getUserCount() const;

    bool saveUsers(const string& filename) const;
    bool loadUsers(const string& filename);

};