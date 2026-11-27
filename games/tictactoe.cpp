#include <iostream>
using namespace std;

// making a 3x3 board for tic tac toe using function
// using 2D arrays
void drawBoard(const char board[3][3]){ 
    for (int r = 0; r<3;r++){ // nested loop r for rows
        for (int c = 0 ; c<3;c++){ // loop c for columns 
            cout<< board[r][c] << " "; // printing elements row wise
             if (c<2){ // c<2 as no | needed after last element of each row
                cout << " | ";
             }
        } cout << endl << "---+---+---"<<endl;
    }
}
