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

    return 0;
}



// ---------------- Function Implementations ----------------
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) 
{

    return (A_alive && B_alive) ||
           (A_alive && C_alive) ||
           (B_alive && C_alive);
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

