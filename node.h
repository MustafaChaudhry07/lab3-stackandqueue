#ifndef NODE_H
#define NODE_H

#include "Customer.h"

// one node for singly linked structures
struct Node {
    Customer data;  // payload kept in this node
    Node* next;     // pointer to the next node (or nullptr at the end)

    // constructor that copies a Customer into the node
    Node(Customer c) {
        data = c;
        next = nullptr;
    }
};

#endif