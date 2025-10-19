#ifndef STACK_H
#define STACK_H

#include "Node.h"

// stack (LIFO) used for MISSED callers
struct Stack {

    Node* topPtr = nullptr; // pointer to the top element of the stack

    // push a new customer on top of the stack
    void push(Customer c) {
        Node* n = new Node(c);
        n->next = topPtr;
        topPtr = n;
    }

    // pop: remove the top customer and return it
    Customer pop() {
        Node* temp = topPtr;
        Customer out = temp->data;
        topPtr = topPtr->next;
        delete temp;
        return out;
    }

    // check whether the stack has no elements
    bool isEmpty() const {
        return topPtr == nullptr;
    }

    // destructor: free all nodes 
    ~Stack() {
        while (topPtr != nullptr) {
            Node* nextNode = topPtr->next;
            delete topPtr;
            topPtr = nextNode;
        }
    }
};

#endif
