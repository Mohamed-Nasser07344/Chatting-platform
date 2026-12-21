
#pragma once


#include <string>
#include <vector>

#include "HashMap.h"
#include "LinkedList.h"
#include "UserManager.h"

using namespace std;

class ContactManager
{
private:
    // Each username has its own linked list of contacts.
    HashMap<string, LinkedList<string>> contactLists;
    vector<string> contactOwners;

public:
    bool addContact(
        const string& owner,
        const string& contactUsername,
        const UserManager& userManager,
        string& message
    );

    bool removeContact(
        const string& owner,
        const string& contactUsername,
        string& message
    );

    bool saveContacts(const string& filename) const;

    bool loadContacts(
        const string& filename,
        const UserManager& userManager
    );

    vector<string> getContacts(const string& owner) const;

    size_t getContactCount(const string& owner) const;
};
