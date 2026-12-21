
#pragma once

#include <vector>
#include <cstddef>

using namespace std;

template <typename T>
class LinkedList
{
private:
    struct Node
    {
        T data;
        Node* next;

        Node(const T& value)
        {
            data = value;
            next = nullptr;
        }
    };

    Node* head;
    Node* tail;
    size_t listSize;

public:
    LinkedList()
    {
        head = nullptr;
        tail = nullptr;
        listSize = 0;
    }

    // Copy constructor
    LinkedList(const LinkedList& other) : LinkedList()
    {
        Node* current = other.head;

        while (current != nullptr)
        {
            pushBack(current->data);
            current = current->next;
        }
    }

    // Copy assignment
    LinkedList& operator=(const LinkedList& other)
    {
        if (this == &other)
            return *this;

        clear();

        Node* current = other.head;

        while (current != nullptr)
        {
            pushBack(current->data);
            current = current->next;
        }

        return *this;
    }

    ~LinkedList()
    {
        clear();
    }

    void pushBack(const T& value)
    {
        Node* newNode = new Node(value);

        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }

        listSize++;
    }

    bool remove(const T& value)
    {
        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr)
        {
            if (current->data == value)
            {
                if (previous == nullptr)
                    head = current->next;
                else
                    previous->next = current->next;

                if (current == tail)
                    tail = previous;

                delete current;
                listSize--;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    bool contains(const T& value) const
    {
        Node* current = head;

        while (current != nullptr)
        {
            if (current->data == value)
                return true;

            current = current->next;
        }

        return false;
    }

    vector<T> toVector() const
    {
        vector<T> result;

        Node* current = head;

        while (current != nullptr)
        {
            result.push_back(current->data);
            current = current->next;
        }

        return result;
    }

    size_t size() const
    {
        return listSize;
    }

    bool empty() const
    {
        return listSize == 0;
    }

    void clear()
    {
        Node* current = head;

        while (current != nullptr)
        {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = nullptr;
        tail = nullptr;
        listSize = 0;
    }
};
