#include <iostream>
#include "../utils.h"
using namespace std;

// making a 3x3 board for tic tac toe using function
// using 2D arrays
void drawBoard(const char board[3][3])
{
    // nested loop r for rows
    for (int r = 0; r < 3; r++)
    {
        // loop c for columns
        for (int c = 0; c < 3; c++)
        {
            for (int c = 0; c < 3; c++)

            { // printing elements row wise
                cout << board[r][c] << " ";

                // c<2 as no | needed after last element of each row
                if (c < 2)
                {

                    cout << " | ";
                }
            }
            cout << endl
                 << "---+---+---" << endl;
        }
    }
}

void makeMove(char board[3][3], const string &name, char mark)
{
    while (true)
    {
        // using a function to take name and prompt parameter through premade func at header file
        // and give min and max range for user to choose cell
        int cell = readInt(name + ", choose a cell (1-9): ", 1, 9);

        // formula to convert user given row and column to index form
        int row = (cell - 1) / 3;
        int col = (cell - 1) % 3;

        // if the cell already has x OR o it will prompt to try again
        if (board[row][col] == 'X' || board[row][col] == 'O')
        {
            cout << "Cell taken. Try again!" << endl;
        }
        // if place is free mark will be placed
        else
        {
            board[row][col] = mark;
            // once mark is placed loop breaks
            break;
        }
    }
}