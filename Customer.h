#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
using namespace std;

// describe one caller’s information
struct Customer {
    string name;    // caller’s name
    int service;    // minutes this call will take

    // constructor to fill fields (defaults allow empty creation)
    Customer(string n = "", int s = 0) {
        name = n;
        service = s;
    }
};

#endif