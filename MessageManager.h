
#pragma once

#include <string>
#include <vector>

#include "Message.h"
#include "HashMap.h"
#include "LinkedList.h"
#include "Queue.h"
#include "UserManager.h"

using namespace std;

class MessageManager {
private:
    HashMap<string, LinkedList<Message>> conversations;
    vector<string> conversationKeys;

    // Messages wait here (first in, first out) until they are delivered.
    Queue<Message> pendingMessages;

    string generateConversationKey(
        const string& user1,
        const string& user2
    ) const;

    // Puts one message into its conversation list.
    void storeMessage(const Message& msg);

public:
    bool sendMessage(
        const string& sender,
        const string& receiver,
        const string& content,
        const UserManager& userManager,
        string& message
    );

    // Delivers every queued message in order. Returns how many were delivered.
    size_t deliverPending();

    // Number of messages still waiting in the queue.
    size_t getPendingCount() const;

    vector<Message> getConversation(
        const string& user1,
        const string& user2
    ) const;

    size_t getMessageCount(
        const string& user1,
        const string& user2
    ) const;


    bool saveMessages(const string& filename) const;

    bool loadMessages(
        const string& filename,
        const UserManager& userManager
    );
};
