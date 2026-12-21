
#include "ContactManager.h"

#include <fstream>
#include <iomanip>

using namespace std;

// Add a contact
bool ContactManager::addContact(
    const string& owner,
    const string& contactUsername,
    const UserManager& userManager,
    string& message
)
{
    if (owner.empty() || contactUsername.empty())
    {
        message = "Please enter a username.";
        return false;
    }

    if (owner == contactUsername)
    {
        message = "You cannot add yourself as a contact.";
        return false;
    }

    if (!userManager.userExists(contactUsername))
    {
        message = "This user does not exist.";
        return false;
    }

    LinkedList<string>* contacts = contactLists.find(owner);

    if (contacts == nullptr)
    {
        LinkedList<string> newList;
        newList.pushBack(contactUsername);

        contactLists.insertOrAssign(owner, newList);
        contactOwners.push_back(owner);
    }
    else
    {
        if (contacts->contains(contactUsername))
        {
            message = "This contact is already in your list.";
            return false;
        }

        contacts->pushBack(contactUsername);
    }

    message = "Contact added successfully!";
    return true;
}

// Remove a contact
bool ContactManager::removeContact(
    const string& owner,
    const string& contactUsername,
    string& message
)
{
    LinkedList<string>* contacts = contactLists.find(owner);

    if (contacts == nullptr ||
        !contacts->remove(contactUsername))
    {
        message = "Contact not found.";
        return false;
    }

    message = "Contact removed successfully!";
    return true;
}

// Get all contacts
vector<string> ContactManager::getContacts(
    const string& owner
) const
{
    const LinkedList<string>* contacts = contactLists.find(owner);

    if (contacts == nullptr)
        return {};

    return contacts->toVector();
}

// Get number of contacts
size_t ContactManager::getContactCount(
    const string& owner
) const
{
    const LinkedList<string>* contacts = contactLists.find(owner);

    if (contacts == nullptr)
        return 0;

    return contacts->size();
}



bool ContactManager::saveContacts(
    const string& filename
) const {

    ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    for (const string& owner : contactOwners) {

        const LinkedList<string>* contacts =
            contactLists.find(owner);

        if (contacts != nullptr) {

            vector<string> contactList = contacts->toVector();

            for (const string& contact : contactList) {

                file << quoted(owner) << " "
                    << quoted(contact) << "\n";
            }
        }
    }

    file.close();

    return true;
}



bool ContactManager::loadContacts(
    const string& filename,
    const UserManager& userManager
) {

    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    contactLists.clear();
    contactOwners.clear();

    string owner;
    string contact;
    string message;

    while (
        file >> quoted(owner)
        >> quoted(contact)
        ) {

        addContact(
            owner,
            contact,
            userManager,
            message
        );
    }

    file.close();

    return true;
}