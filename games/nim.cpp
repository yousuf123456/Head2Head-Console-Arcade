#include "../utils.h"
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// Purpose: Prints how many sticks are left, then draws them as | marks, 10 per line.
// In: left = number of sticks remaining.
// Out: nothing (it only prints).
void drawSticks(int left) {
    cout << "Sticks left: " << left << endl;
    for (int i = 1; i <= left; i++){
        cout << "| ";
        if (i % 10 == 0)
            cout << endl;

    }
    if (left % 10 != 0)
        cout << endl;
}

// Purpose: prompts the user to pick sticks (not more than are left)
// In: amount of sticks remaining, name of player
// Out: The quantity of sticks picked by the player
int readTake(int left, const string& name) {
    return readInt(name + ", take how many? ", 1, min(3, left));
}

// Purpose: plays a full game of Nim from 21 sticks; whoever takes the last stick loses.
// In: p1, p2 = the two players' names.
// Out: 1 if p1 wins, 2 if p2 wins (never 0, Nim has no draw).
int playNim(const string& p1, const string& p2){
    int left = 21;
    int current = coinToss();
    while (true){
        clearScreen();
        drawSticks(left);
        string name = (current == 1) ? p1 : p2;
        left -= readTake(left, name);
        if (left == 0)
            return 3 - current; // current took the last stick, so the other player( 3 - current ) automatically wins
        current = 3 - current; 
    }
}