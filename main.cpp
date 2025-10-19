#include <iostream>
#include <fstream>
#include <string>


#include "Customer.h"  // defines Customer struct (name, service time)
#include "Queue.h"     // defines Queue class using linked list (FIFO)
#include "Stack.h"     // defines Stack class using linked list (LIFO)

using namespace std;

// --------------------------------------------------------------
// FUNCTION: loadData
// PURPOSE : Read data from a file and place each record
//           in either the Queue (waiting) or Stack (missed).
// ARGUMENTS: filename = file name to read ("calls.txt")
//            waiting  = reference to queue for waiting callers
//            missed   = reference to stack for missed callers
// RETURNS  : true if file opens successfully, false otherwise
// --------------------------------------------------------------
bool loadData(const string& filename, Queue& waiting, Stack& missed) {

    // Open the file for reading
    ifstream in(filename);

    // Check if file failed to open
    if (!in) {
        cout << "Could not open " << filename << endl;
        return false;
    }

    // Variables to store one line of data from file
    
    // caller’s name
    string name;    
    // "waiting" or "missed"
    string state;  
    // number of minutes service will take
    int service;    

    // Loop until the file has no more lines
    while (in >> name >> state >> service) {
        // Create a Customer object from this data
        Customer c(name, service);

        // If the caller is waiting, add to queue (FIFO)
        if (state == "waiting") {
            waiting.enqueue(c);
        }

        // If the caller was missed, add to stack (LIFO)
        else if (state == "missed") {
            missed.push(c);
        }
    }

    // Return true if everything loaded successfully
    return true;
}

// --------------------------------------------------------------
// FUNCTION: runSimulation
// PURPOSE : Simulate the dispatcher’s job of answering 3 waiting
//           callers and then calling back 1 missed caller repeatedly.
// ARGUMENTS: waiting = Queue of waiting callers
//            missed  = Stack of missed callers
// OUTPUT   : Prints timeline showing who is served at what time.
// --------------------------------------------------------------
void runSimulation(Queue& waiting, Stack& missed) {
    // Variable that keeps track of total elapsed time (minutes)
    int time = 0;

    // Keep running until BOTH Queue and Stack are empty
    while (!waiting.isEmpty() || !missed.isEmpty()) {

        // Serve up to 3 waiting customers
        int count = 0;

        // Loop while less than 3 served and queue is not empty
        while (count < 3 && !waiting.isEmpty()) {

            // Remove the next waiting caller from queue
            Customer c = waiting.dequeue();

            // Display message about which caller is being answered
            cout << "[t=" << time << "] Answering (WAITING): " << c.name << " (" << c.service << " min)" << endl;

            // Add service time to the total time
            time = time + c.service;

            // Count one caller served
            count++;
        }

        // After 3 waiting callers, handle 1 missed call if available
        if (!missed.isEmpty()) {
            // Remove the top missed caller from stack
            Customer m = missed.pop();

            // Display message about which missed caller is being called back
            cout << "[t=" << time << "] Calling back (MISSED): " << m.name << " (" << m.service << " min)" << endl;

            // Add their service time to total time
            time =time + m.service;
        }
    }

    // After all callers are handled, display the final time
    cout << "Simulation finished at t=" << time << endl;
}

// --------------------------------------------------------------
// FUNCTION: main
// PURPOSE : Program entry point — sets up Queue and Stack,
//           loads data from file, and runs the simulation.
// --------------------------------------------------------------
int main() {

    // Use "calls.txt" as default input file if no other file is provided
    string file = "calls.txt";

    // Create an empty queue for waiting callers
    Queue waiting;

    // Create an empty stack for missed callers
    Stack missed;

    // Load the data from file into the correct structures
    if (!loadData(file, waiting, missed)) {
        // Exit program if file couldn’t open
        return 1;
    }

    // Run the simulation according to lab rules (3 waiting → 1 missed)
    runSimulation(waiting, missed);

 
    return 0;
}

/* Sample output
[t=0] Answering (WAITING): Alice (3 min)
[t=3] Answering (WAITING): Bob (5 min)
[t=8] Answering (WAITING): David (2 min)
[t=10] Calling back (MISSED): Jack (3 min)
[t=13] Answering (WAITING): Frank (6 min)
[t=19] Answering (WAITING): Henry (4 min)
[t=23] Answering (WAITING): Ivy (5 min)
[t=28] Calling back (MISSED): Grace (2 min)
[t=30] Answering (WAITING): Kelly (2 min)
[t=32] Answering (WAITING): Leo (4 min)
[t=36] Answering (WAITING): Tom (3 min)
[t=39] Calling back (MISSED): Emma (3 min)
[t=42] Answering (WAITING): Brad (5 min)
[t=47] Answering (WAITING): Mustafa (7 min)
[t=54] Answering (WAITING): Linda (4 min)
[t=58] Calling back (MISSED): Charlie (4 min)
Simulation finished at t=62

*/

/* input file calls.txt
Alice waiting 3
Bob waiting 5
Charlie missed 4
David waiting 2
Emma missed 3
Frank waiting 6
Grace missed 2
Henry waiting 4
Ivy waiting 5
Jack missed 3
Kelly waiting 2
Leo waiting 4
Tom waiting 3
Brad waiting 5
Mustafa waiting 7
Linda waiting 4

*/