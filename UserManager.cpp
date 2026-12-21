
#include "UserManager.h"

#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

// Register a new user
bool UserManager::registerUser(
    const string& username,
    const string& password,
    const string& displayName,
    string& message
)
{
    // Check empty username
    if (username.empty())
    {
        message = "Username cannot be empty!";
        return false;
    }

    // Check empty password
    if (password.empty())
    {
        message = "Password cannot be empty!";
        return false;
    }

    // Check minimum password length
    if (password.length() < 6)
    {
        message = "Password must contain at least 6 characters!";
        return false;
    }

    // Check duplicate username
    if (users.contains(username))
    {
        message = "Username already exists!";
        return false;
    }

    // Use username if display name is empty
    string finalName =
        displayName.empty() ? username : displayName;

    // Create new user
    User newUser(username, password, finalName);

    // Store user in HashMap
    users.insertOrAssign(username, newUser);

    message = "Registration successful!";

    registeredUsernames.push_back(username);

    return true;
}

// Login existing user
const User* UserManager::login(
    const string& username,
    const string& password
) const
{
    const User* user = users.find(username);

    if (user == nullptr)
    {
        return nullptr;
    }

    if (!user->checkPassword(password))
    {
        return nullptr;
    }

    return user;
}

// Get registered users count
size_t UserManager::getUserCount() const
{
    return users.size();
}



bool UserManager::userExists(const string& username) const
{
    return users.contains(username);
}



bool UserManager::saveUsers(const string& filename) const {

    ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    for (const string& username : registeredUsernames) {

        const User* user = users.find(username);

        if (user != nullptr) {

            file << quoted(user->getUsername()) << " "
                << quoted(user->getPassword()) << " "
                << quoted(user->getDisplayName()) << "\n";
        }
    }

    file.close();

    return true;
}



bool UserManager::loadUsers(const string& filename) {

    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    users.clear();
    registeredUsernames.clear();

    string username;
    string password;
    string displayName;

    while (
        file >> quoted(username)
        >> quoted(password)
        >> quoted(displayName)
        ) {

        string message;

        registerUser(
            username,
            password,
            displayName,
            message
        );
    }

    file.close();

    return true;
}