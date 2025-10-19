#ifndef QUEUE_H
#define QUEUE_H

#include "Node.h"

// queue (FIFO) used for WAITING callers
struct Queue {

    Node* head = nullptr; // pointer to the front of the line
    Node* tail = nullptr; // pointer to the back of the line

    // enqueue: add one customer to the back
    void enqueue(Customer c) {
        Node* n = new Node(c);
        if (tail == nullptr) {
            head = n;
            tail = n;
        }
        else {
            tail->next = n;
            tail = n;
        }
    }

    // dequeue: remove one customer from the front and return it
    Customer dequeue() {
        Node* temp = head;
        Customer out = temp->data;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete temp;
        return out;
    }

    // check whether the queue is empty
    bool isEmpty() const {
        return head == nullptr;
    }

    // destructor: free all nodes so there are no leaks
    ~Queue() {
        while (head != nullptr) {
            Node* nextNode = head->next;
            delete head;
            head = nextNode;
        }
        tail = nullptr;
    }
};

#endif