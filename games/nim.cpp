#include "../utils.h"
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// The function prints how many sticks are left, then draws them as | marks, 10 per line.
// In: left = number of sticks remaining.  Out: nothing (it only prints).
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
// The function takes amount of sticks remaining as input and the name of the player
// It then prompts the user to select sticks from a specific range
// All the edge cases for input are handled by the readInt function
// The min() funcion chooses the smallest between 3 and the amount of sticks remaining
// Thus the min function does not let the user take more sticks than are left.
// out: The quantity of sticks picked by the player
int readTake(int left, const string& name) {
    return readInt(name + ", take how many? ", 1, min(3, left));
}