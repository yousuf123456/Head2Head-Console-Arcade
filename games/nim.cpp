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

// In: We provide the names of the players as strings that cannot be modified.
// Out:{ we return a number 1 (representing the first player winning ) or 2 (representing the second player winning)
//     Zero cannot be returned because the return statement is 3 - current which always gives 1 or 2.}
// The function completes the whole structure of the game by calling the previous two parts in it
// The funcion uses a while (true) loop as the number of turns are not confirm.
// The loop can only be exited until the sticks remaining (left) becomes zero.
// The first turn is chosen randomly using the function coinToss();
// The variable current represents which player's turn is it. slot 1 is represented by 1 (p1)
//   and slot 2 is represented by 2 (p2)
// The current player takes a valid amount of sticks using readTake() and the result is subtracted
//   from the left sticks
// The conditional statement checks whether the remaining sticks are 0 and returns the player who won
//   represented by 3 - current;
// if sticks are remaining then the turn shifts to the other player and the loop runs again
int playNim(const string& p1, const string& p2){
    int left = 21;
    int current = coinToss();
    while (true){
        clearScreen();
        drawSticks(left);
        string name = (current == 1) ? p1 : p2;
        left -= readTake(left, name);
        if (left == 0)
            return 3 - current; 
        // 3 - current is used to represent the player who won because the last player who picked the 
        //   sticks lost. by subtracting the current from 3, we automatically get the other player
        current = 3 - current; 
    }
}