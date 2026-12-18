// tests/test_nim.cpp  -  all Nim tests (NIM-1 to NIM-3)
#include "../utils.h"
#include "../games/games.h"
#include "check.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// Functions from the code being tested that are not in any .h file.
// Declaring them here lets the tests call them.
void drawSticks(int left);     // from games/nim.cpp

// ===== test functions: paste each piece's test function below this line =====
// NIM-1 draw the sticks (check by eye)
void testNIM1() {
    cout << "\n=== NIM-1 ===\n";
    drawSticks(21);
    drawSticks(10);
    drawSticks(1);
    drawSticks(0);
}

// NIM-2 (reading a move) is now one readInt line inside playNim, so it is tested by NIM-3:
// try 4 or 0 (refused), and near the end try taking more sticks than are left (refused).

// NIM-3 full game
void testNIM3() {
    cout << "\n=== NIM-3 ===\n";
    // Play a whole game. Remember who takes the last stick: that player must LOSE.
    int r = playNim("Ali", "Sara");
    cout << "playNim returned " << r << " (1 = Ali won, 2 = Sara won)\n";
    check("the result is 1 or 2, never 0", r == 1 || r == 2);
}

int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-3, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====
    if (n == 1 || n == 0) testNIM1();
    if (n == 3 || n == 0) testNIM3();
    return 0;
}