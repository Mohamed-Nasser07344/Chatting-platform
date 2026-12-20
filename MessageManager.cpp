
#include "MessageManager.h"

#include <fstream>
#include <iomanip>

using namespace std;

// Generate the same conversation key
// regardless of which user is first.
string MessageManager::generateConversationKey(
    const string& user1,
    const string& user2
) const {

    if (user1 < user2) {
        return user1 + "|" + user2;
    }

    return user2 + "|" + user1;
}


// Store one message in its conversation (used by delivery and loading)
void MessageManager::storeMessage(const Message& msg) {

    string key = generateConversationKey(msg.getSender(), msg.getReceiver());

    LinkedList<Message>* conversation = conversations.find(key);

    if (conversation != nullptr) {
        conversation->pushBack(msg);
    }
    else {
        LinkedList<Message> newConversation;
        newConversation.pushBack(msg);

        conversations.insertOrAssign(key, newConversation);
        conversationKeys.push_back(key);
    }
}


// Send a private message: it waits in the queue until it is delivered
bool MessageManager::sendMessage(
    const string& sender,
    const string& receiver,
    const string& content,
    const UserManager& userManager,
    string& message
) {

    if (sender.empty() || receiver.empty()) {
        message = "Sender and receiver are required.";
        return false;
    }

    if (content.empty()) {
        message = "Message cannot be empty.";
        return false;
    }

    if (sender == receiver) {
        message = "You cannot send a message to yourself.";
        return false;
    }

    if (!userManager.userExists(sender)) {
        message = "Sender account does not exist.";
        return false;
    }

    if (!userManager.userExists(receiver)) {
        message = "Receiver account does not exist.";
        return false;
    }

    pendingMessages.enqueue(Message(sender, receiver, content));

    message = "Message sent successfully!";
    return true;
}


// Deliver every queued message, oldest first (FIFO)
size_t MessageManager::deliverPending() {

    size_t delivered = 0;
    Message msg;

    while (pendingMessages.dequeue(msg)) {
        storeMessage(msg);
        delivered++;
    }

    return delivered;
}


// Number of messages still waiting in the queue
size_t MessageManager::getPendingCount() const {
    return pendingMessages.size();
}


// Retrieve messages between two users
vector<Message> MessageManager::getConversation(
    const string& user1,
    const string& user2
) const {

    string key = generateConversationKey(user1, user2);

    const LinkedList<Message>* conversation = conversations.find(key);

    if (conversation == nullptr) {
        return {};
    }

    return conversation->toVector();
}


// Get the number of messages in a conversation
size_t MessageManager::getMessageCount(
    const string& user1,
    const string& user2
) const {

    string key = generateConversationKey(user1, user2);

    const LinkedList<Message>* conversation = conversations.find(key);

    if (conversation == nullptr) {
        return 0;
    }

    return conversation->size();
}


bool MessageManager::saveMessages(
    const string& filename
) const {

    ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    for (const string& key : conversationKeys) {

        const LinkedList<Message>* conversation =
            conversations.find(key);

        if (conversation == nullptr) {
            continue;
        }

        vector<Message> messages = conversation->toVector();

        for (const Message& msg : messages) {

            file << quoted(msg.getSender()) << " "
                << quoted(msg.getReceiver()) << " "
                << quoted(msg.getContent()) << " "
                << static_cast<long long>(msg.getSentAt())
                << "\n";
        }
    }

    file.close();

    return true;
}


bool MessageManager::loadMessages(
    const string& filename,
    const UserManager& userManager
) {

    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    conversations.clear();
    conversationKeys.clear();

    string sender;
    string receiver;
    string content;
    long long timestamp;

    while (
        file >> quoted(sender)
        >> quoted(receiver)
        >> quoted(content)
        >> timestamp
        ) {

        if (!userManager.userExists(sender) ||
            !userManager.userExists(receiver) ||
            sender == receiver) {
            continue;
        }

        storeMessage(Message(
            sender,
            receiver,
            content,
            static_cast<time_t>(timestamp)
        ));
    }

    file.close();

    return true;
}
