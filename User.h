
#pragma once

#include <string>

using namespace std;

class User
{
private:

    string username;
    string password;
    string displayName;

public:

    // Default constructor
    User()
    {
    }

    // Parameterized constructor
    User(
        const string& user,
        const string& pass,
        const string& display
    )
    {
        username = user;
        password = pass;
        displayName = display;
    }

    // Get username
    string getUsername() const
    {
        return username;
    }


    // Get password
    string getPassword() const {
        return password;
    }

    // Get display name
    string getDisplayName() const
    {
        return displayName;
    }

    // Check password
    bool checkPassword(const string& pass) const
    {
        return password == pass;
    }
};
