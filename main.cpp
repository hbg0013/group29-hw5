#include <iostream>
#include <cstdlib>
#include <cassert>
#include <ctime>
#include <iomanip>

using namespace std;

// ---------------- CONSTANTS ----------------
const int NUM_DUELS = 10000;
const double AARON_ACCURACY = 1.0 / 3.0;
const double BOB_ACCURACY = 1.0 / 2.0;
const double CHARLIE_ACCURACY = 1.0;


// ---------------- Function Prototypes ----------------

// Determine if at least two contestants are alive
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive); // bool = pass by value, copy of variable

// Strategy 1 for Aaron
void Aaron_shoots1(bool& B_alive, bool& C_alive);   // bool& = pass by ref, can mod og variable

// Bob's turn
void Bob_shoots(bool& A_alive, bool& C_alive);

// Charlie's turn
void Charlie_shoots(bool& A_alive, bool& B_alive);

// Strategy 2 for Aaron
void Aaron_shoots2(bool& B_alive, bool& C_alive);


// ---------------- Unit Test Prototypes ----------------

void test_at_least_two_alive();
void test_Aaron_shoots1();
void test_Bob_shoots();
void test_Charlie_shoots();
void test_Aaron_shoots2();


int main() 
{

    srand(time(0)); // seeds random num generator using current time

    cout << "*** Welcome to the Duel Simulator ***\n";
  
    // Run unit tests
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    // Strategy 1 win counters
    int Aaron_wins1 = 0;
    int Bob_wins1 = 0;
    int Charlie_wins1 = 0;

    // Strategy 2 win counters
    int Aaron_wins2 = 0;
    int Bob_wins2 = 0;
    int Charlie_wins2 = 0;

    // ---------------- Strategy 1 Simulation ----------------

    cout << "\nReady to test strategy 1 (run 10000 times):\n";
    
    for (int i = 0; i < NUM_DUELS; i++) {
    
        // Reset contestants at the beginning of each duel
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;
    
        while (at_least_two_alive(A_alive, B_alive, C_alive)) {
    
            // Aaron's turn
            if (A_alive) {
                Aaron_shoots1(B_alive, C_alive);
            }
    
            // Bob's turn
            if (B_alive &&
                at_least_two_alive(A_alive, B_alive, C_alive)) {
    
                Bob_shoots(A_alive, C_alive);
            }
    
            // Charlie's turn
            if (C_alive &&
                at_least_two_alive(A_alive, B_alive, C_alive)) {
    
                Charlie_shoots(A_alive, B_alive);
            }
        }
    
        // Record the winner
        if (A_alive) {
            Aaron_wins1++;
        }
        else if (B_alive) {
            Bob_wins1++;
        }
        else if (C_alive) {
            Charlie_wins1++;
        }
    }

    // debugging checks
    // Verify that every duel produced exactly one winner
    assert(Aaron_wins1 + Bob_wins1 + Charlie_wins1 == NUM_DUELS);
    
    // Format percentages to two decimal places
    cout << fixed << setprecision(2);
    
    cout << "Aaron won " << Aaron_wins1 << "/" << NUM_DUELS
         << " duels or "
         << 100.0 * Aaron_wins1 / NUM_DUELS << "%\n";
    
    cout << "Bob won " << Bob_wins1 << "/" << NUM_DUELS
         << " duels or "
         << 100.0 * Bob_wins1 / NUM_DUELS << "%\n";
    
    cout << "Charlie won " << Charlie_wins1 << "/" << NUM_DUELS
         << " duels or "
         << 100.0 * Charlie_wins1 / NUM_DUELS << "%\n";

    // ---------------- Strategy 2 Simulation ----------------

    cout << "\nReady to test strategy 2 (run 10000 times):\n";
    
    for (int i = 0; i < NUM_DUELS; i++) {
    
        // Reset contestants at the beginning of each duel
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;
    
        while (at_least_two_alive(A_alive, B_alive, C_alive)) {
    
            // Aaron's turn using Strategy 2
            if (A_alive) {
                Aaron_shoots2(B_alive, C_alive);
            }
    
            // Bob's turn
            if (B_alive &&
                at_least_two_alive(A_alive, B_alive, C_alive)) {
    
                Bob_shoots(A_alive, C_alive);
            }
    
            // Charlie's turn
            if (C_alive &&
                at_least_two_alive(A_alive, B_alive, C_alive)) {
    
                Charlie_shoots(A_alive, B_alive);
            }
        }
    
        // Record the winner
        if (A_alive) {
            Aaron_wins2++;
        }
        else if (B_alive) {
            Bob_wins2++;
        }
        else if (C_alive) {
            Charlie_wins2++;
        }
    }

    // results check
    // Verify total number of winners
    assert(Aaron_wins2 + Bob_wins2 + Charlie_wins2 == NUM_DUELS);
    
    cout << "Aaron won " << Aaron_wins2 << "/" << NUM_DUELS
         << " duels or "
         << 100.0 * Aaron_wins2 / NUM_DUELS << "%\n";
    
    cout << "Bob won " << Bob_wins2 << "/" << NUM_DUELS
         << " duels or "
         << 100.0 * Bob_wins2 / NUM_DUELS << "%\n";
    
    cout << "Charlie won " << Charlie_wins2 << "/" << NUM_DUELS
         << " duels or "
         << 100.0 * Charlie_wins2 / NUM_DUELS << "%\n";

    // ---------------- Compare Strategies ----------------

    if (Aaron_wins2 > Aaron_wins1) {
        cout << "\nStrategy 2 is better than strategy 1.\n";
    }
    else if (Aaron_wins1 > Aaron_wins2) {
        cout << "\nStrategy 1 is better than strategy 2.\n";
    }
    else {
        cout << "\nBoth strategies are equally effective.\n";
    }

    return 0;
}

// helper function for random num between 0 and 1
double random_shot() 
{
    return static_cast<double>(rand()) / (RAND_MAX + 1.0);
}



// ---------------- Function Implementations ----------------
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) 
{

    return (A_alive && B_alive) ||
           (A_alive && C_alive) ||
           (B_alive && C_alive);
}

void Aaron_shoots1(bool& B_alive, bool& C_alive) {

    if (C_alive) {
        if (random_shot() < AARON_ACCURACY) {
            C_alive = false;
        }
    }
    else if (B_alive) {
        if (random_shot() < AARON_ACCURACY) {
            B_alive = false;
        }
    }
}

void Bob_shoots(bool& A_alive, bool& C_alive) {

    if (C_alive) {
        if (random_shot() < BOB_ACCURACY) {
            C_alive = false;
        }
    }
    else if (A_alive) {
        if (random_shot() < BOB_ACCURACY) {
            A_alive = false;
        }
    }
}

void Charlie_shoots(bool& A_alive, bool& B_alive) {

    if (B_alive) {
        if (random_shot() < CHARLIE_ACCURACY) { // technically don't need ranom since accuracy 100%
            B_alive = false; // charlie doesn't miss
        }
    }
    else if (A_alive) {
        if (random_shot() < CHARLIE_ACCURACY) {
            A_alive = false; // ever
        }
    }
}

void Aaron_shoots2(bool& B_alive, bool& C_alive) {

    // Intentionally miss if both opponents are alive
    if (B_alive && C_alive) {
        return;
    }

    // Otherwise, follow Strategy 1
    Aaron_shoots1(B_alive, C_alive);
}

// ---------------- Unit Test Implementations ----------------
void test_at_least_two_alive() {

    cout << "\nUnit Testing 1: Function - at_least_two_alive()\n";

    cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "Case passed ...\n";

    cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "Case passed ...\n";

    cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "Case passed ...\n";

    cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "Case passed ...\n";

    cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "Case passed ...\n";

    cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "Case passed ...\n";
}

void test_Aaron_shoots1() {

    cout << "\nUnit Testing 2: Function - Aaron_shoots1()\n";

    bool B_alive;
    bool C_alive;

    // Case 1
    cout << "Case 1: Bob alive, Charlie alive\n";

    B_alive = true;
    C_alive = true;

    cout << "\tAaron is shooting at Charlie\n";

    Aaron_shoots1(B_alive, C_alive);

    assert(B_alive == true);

    if (C_alive) {
        cout << "\tAaron misses.\n";
    }
    else {
        cout << "\tCharlie is dead.\n";
    }

    cout << "Case passed ...\n";

    // Case 2
    cout << "Case 2: Bob dead, Charlie alive\n";

    B_alive = false;
    C_alive = true;

    cout << "\tAaron is shooting at Charlie\n";

    Aaron_shoots1(B_alive, C_alive);

    assert(B_alive == false);

    if (C_alive) {
        cout << "\tAaron misses.\n";
    }
    else {
        cout << "\tCharlie is dead.\n";
    }

    cout << "Case passed ...\n";

    // Case 3
    cout << "Case 3: Bob alive, Charlie dead\n";

    B_alive = true;
    C_alive = false;

    cout << "\tAaron is shooting at Bob\n";

    Aaron_shoots1(B_alive, C_alive);

    assert(C_alive == false);

    if (B_alive) {
        cout << "\tAaron misses.\n";
    }
    else {
        cout << "\tBob is dead.\n";
    }

    cout << "Case passed ...\n";

    // Additional accuracy test
cout << "Additional test: Aaron's accuracy\n";

int hits = 0;

for (int i = 0; i < NUM_DUELS; i++) {

    B_alive = true;
    C_alive = true;

    Aaron_shoots1(B_alive, C_alive);

    assert(B_alive == true);

    if (!C_alive) {
        hits++;
    }
}

double accuracy = static_cast<double>(hits) / NUM_DUELS;

assert(accuracy > AARON_ACCURACY - 0.03);
assert(accuracy < AARON_ACCURACY + 0.03);

cout << "\tObserved accuracy: "
     << fixed << setprecision(2)
     << accuracy * 100.0 << "%\n";

cout << "Accuracy test passed ...\n";
}

void test_Bob_shoots() {

    cout << "\nUnit Testing 3: Function - Bob_shoots()\n";

    bool A_alive;
    bool C_alive;

    // Case 1
    cout << "Case 1: Aaron alive, Charlie alive\n";

    A_alive = true;
    C_alive = true;

    cout << "\tBob is shooting at Charlie\n";

    Bob_shoots(A_alive, C_alive);

    assert(A_alive == true);

    if (C_alive) {
        cout << "\tBob misses.\n";
    }
    else {
        cout << "\tCharlie is dead.\n";
    }

    cout << "Case passed ...\n";

    // Case 2
    cout << "Case 2: Aaron dead, Charlie alive\n";

    A_alive = false;
    C_alive = true;

    cout << "\tBob is shooting at Charlie\n";

    Bob_shoots(A_alive, C_alive);

    assert(A_alive == false);

    if (C_alive) {
        cout << "\tBob misses.\n";
    }
    else {
        cout << "\tCharlie is dead.\n";
    }

    cout << "Case passed ...\n";

    // Case 3
    cout << "Case 3: Aaron alive, Charlie dead\n";

    A_alive = true;
    C_alive = false;

    cout << "\tBob is shooting at Aaron\n";

    Bob_shoots(A_alive, C_alive);

    assert(C_alive == false);

    if (A_alive) {
        cout << "\tBob misses.\n";
    }
    else {
        cout << "\tAaron is dead.\n";
    }

    cout << "Case passed ...\n";

    // Additional accuracy test
cout << "Additional test: Bob's accuracy\n";

int hits = 0;

for (int i = 0; i < NUM_DUELS; i++) {

    A_alive = true;
    C_alive = true;

    Bob_shoots(A_alive, C_alive);

    assert(A_alive == true);

    if (!C_alive) {
        hits++;
    }
}

double accuracy = static_cast<double>(hits) / NUM_DUELS;

assert(accuracy > BOB_ACCURACY - 0.03);
assert(accuracy < BOB_ACCURACY + 0.03);

cout << "\tObserved accuracy: "
     << fixed << setprecision(2)
     << accuracy * 100.0 << "%\n";

cout << "Accuracy test passed ...\n";
}

void test_Charlie_shoots() {

    cout << "\nUnit Testing 4: Function - Charlie_shoots()\n";

    bool A_alive;
    bool B_alive;

    // Case 1
    cout << "Case 1: Aaron alive, Bob alive\n";

    A_alive = true;
    B_alive = true;

    cout << "\tCharlie is shooting at Bob\n";

    Charlie_shoots(A_alive, B_alive);

    assert(A_alive == true);
    assert(B_alive == false);

    cout << "\tBob is dead.\n";
    cout << "Case passed ...\n";

    // Case 2
    cout << "Case 2: Aaron dead, Bob alive\n";

    A_alive = false;
    B_alive = true;

    cout << "\tCharlie is shooting at Bob\n";

    Charlie_shoots(A_alive, B_alive);

    assert(A_alive == false);
    assert(B_alive == false);

    cout << "\tBob is dead.\n";
    cout << "Case passed ...\n";

    // Case 3
    cout << "Case 3: Aaron alive, Bob dead\n";

    A_alive = true;
    B_alive = false;

    cout << "\tCharlie is shooting at Aaron\n";

    Charlie_shoots(A_alive, B_alive);

    assert(A_alive == false);
    assert(B_alive == false);

    cout << "\tAaron is dead.\n";
    cout << "Case passed ...\n";
}
void test_Aaron_shoots2() {

    cout << "\nUnit Testing 5: Function - Aaron_shoots2()\n";

    bool B_alive;
    bool C_alive;

    // Case 1
    cout << "Case 1: Bob alive, Charlie alive\n";

    B_alive = true;
    C_alive = true;

    Aaron_shoots2(B_alive, C_alive);

    assert(B_alive == true);
    assert(C_alive == true);

    cout << "\tAaron intentionally misses his first shot\n";
    cout << "\tBoth Bob and Charlie are alive.\n";
    cout << "Case passed ...\n";

    // Case 2
    cout << "Case 2: Bob dead, Charlie alive\n";

    B_alive = false;
    C_alive = true;

    cout << "\tAaron is shooting at Charlie\n";

    Aaron_shoots2(B_alive, C_alive);

    assert(B_alive == false);

    if (C_alive) {
        cout << "\tAaron misses.\n";
    }
    else {
        cout << "\tCharlie is dead.\n";
    }

    cout << "Case passed ...\n";

    // Case 3
    cout << "Case 3: Bob alive, Charlie dead\n";

    B_alive = true;
    C_alive = false;

    cout << "\tAaron is shooting at Bob\n";

    Aaron_shoots2(B_alive, C_alive);

    assert(C_alive == false);

    if (B_alive) {
        cout << "\tAaron misses.\n";
    }
    else {
        cout << "\tBob is dead.\n";
    }

    cout << "Case passed ...\n";

    // Additional accuracy test
cout << "Additional test: Aaron's accuracy with one opponent\n";

int hits = 0;

for (int i = 0; i < NUM_DUELS; i++) {

    B_alive = true;
    C_alive = false;

    Aaron_shoots2(B_alive, C_alive);

    assert(C_alive == false);

    if (!B_alive) {
        hits++;
    }
}

double accuracy = static_cast<double>(hits) / NUM_DUELS;

assert(accuracy > AARON_ACCURACY - 0.03);
assert(accuracy < AARON_ACCURACY + 0.03);

cout << "\tObserved accuracy: "
     << fixed << setprecision(2)
     << accuracy * 100.0 << "%\n";

cout << "Accuracy test passed ...\n";
}


