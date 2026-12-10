#include <iostream>
#include "../utils.h" // to use readInt function from other file ,
// ../ is used becz it shows go up one folder as its outside game folder
#include <cctype>     // added to use isdigit ready made function
using namespace std;

// array to check winning lines
const int LINES[8][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {1, 4, 7}, {2, 5, 8}, {3, 6, 9}, {1, 5, 9}, {3, 5, 7}};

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
            // printing elements row wise
            cout << " " << board[r][c];

            // c<2 as no | needed after last element of each row
            if (c < 2)
            {
                cout << " |";
            }
        }

        cout << endl;

        // r<2 as no line needed under last row
        if (r < 2)
        {
            cout << "---+---+---" << endl;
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
bool isFull(const char board[3][3])
{
    for (int r = 0; r < 3; r++)
    { // for rows
        for (int c = 0; c < 3; c++)
        { // for columns
            if (isdigit(board[r][c]))
            { // if isdigit return a number means box empty
                return false;
            }
        }
    }
    return true; // if it doesnt return a number condition false so boxes full
}
bool hasWon(const char board[3][3], char mark)
{
    // number of ways we can win like by columns(3) rows(3) diagonals (2)
    for (int i = 0; i < 8; i++)
    {

        int count = 0;

        // number inside boxes like 1,2,3 or 4,5,6 or 7,8,9 for rows
        for (int k = 0; k < 3; k++)
        {
            int cell = LINES[i][k];
            // formula for rows
            int row = (cell - 1) / 3;
            // formula for columns
            int col = (cell - 1) % 3;

            // putting row n col in board for presence of mark
            // in each checked box count + 1

            if (board[row][col] == mark)
            {
                count++;
            }
        }
        // when count = 3 means 3 boxes has same mark player wins
        if (count == 3)
        {
            return true;
        }
    }
    return false;
}

// one full game of tictactor is played here
// if player 1 wins return 1, 2 if p2 wins and 0 if draw
int playTicTacToe(const string &p1, const string &p2)
{

    // making a board fill with 1-9
    char board[3][3];
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            board[r][c] = '1' + r * 3 + c;
        }
    }
    // coin toss chooses who plays first
    int xPlayer = coinToss();
    int current = xPlayer;
    while (true)
    {
        // this turn's player name and mark
        string name = (current == 1) ? p1 : p2;
        char mark = (current == xPlayer) ? 'X' : 'O';

        // show the board and let the player move
        clearScreen();
        drawBoard(board);
        makeMove(board, name, mark);

        // did this player just win?
        if (hasWon(board, mark))
        {
            clearScreen();
            drawBoard(board);
            cout << name << " wins!" << endl;
            return current;
        }

        // board full and nobody won = draw
        if (isFull(board))
        {
            clearScreen();
            drawBoard(board);
            cout << "It's a draw!" << endl;
            return 0;
        }

        // switch player: 1 becomes 2, 2 becomes 1
        current = 3 - current;
    } // end of while loop
} // end of playTicTacToe
