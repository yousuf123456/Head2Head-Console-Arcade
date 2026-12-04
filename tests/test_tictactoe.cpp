// tests/test_tictactoe.cpp  -  all Tic-Tac-Toe tests (TTT-1 to TTT-4)
#include "../utils.h"
#include "../games/games.h"
#include "check.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// Functions from the code being tested that are not in any .h file.
// Declaring them here lets the tests call them.
void drawBoard(const char board[3][3]);     // from games/tictactoe.cpp
void makeMove(char board[3][3], const string& name, char mark);   // from games/tictactoe.cpp
bool hasWon(const char board[3][3], char mark);   // from games/tictactoe.cpp
bool isFull(const char board[3][3]);

// ===== test functions: paste each piece's test function below this line =====
// TTT-1 draw the board (check by eye)
void testTTT1() {
    cout << "\n=== TTT-1 ===\n";
    char board[3][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'} };
    drawBoard(board);
    cout << "\n";
    char played[3][3] = { {'X','2','O'}, {'4','X','6'}, {'7','8','O'} };
    drawBoard(played);
}



// TTT-2 read and check a move
void testTTT2() {
    cout << "\n=== TTT-2 ===\n";
    char board[3][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'} };

    // Type: 5
    makeMove(board, "Ali", 'X');
    check("X placed in the middle", board[1][1] == 'X');

    // Type: 5 (taken: must be refused)  then  9
    makeMove(board, "Sara", 'O');
    check("O placed bottom-right", board[2][2] == 'O');
    check("the middle is still X", board[1][1] == 'X');

    // Type: 0 (out of range: refused)  then  1
    makeMove(board, "Ali", 'X');
    check("X placed top-left", board[0][0] == 'X');
}




// TTT-3 win and draw check
void testTTT3() {
    cout << "\n=== TTT-3 ===\n";
    char start[3][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'} };
    char row[3][3]   = { {'X','X','X'}, {'4','O','6'}, {'O','8','9'} };
    char col[3][3]   = { {'O','X','3'}, {'O','X','6'}, {'7','X','9'} };
    char diag[3][3]  = { {'O','2','X'}, {'4','O','X'}, {'7','8','O'} };
    char full[3][3]  = { {'X','O','X'}, {'X','O','O'}, {'O','X','X'} };

    check("X wins with the top row", hasWon(row, 'X'));
    check("O has not won on that board", !hasWon(row, 'O'));
    check("X wins with the middle column", hasWon(col, 'X'));
    check("O wins with a diagonal", hasWon(diag, 'O'));
    check("a full board is full", isFull(full));
    check("that full board has no winner", !hasWon(full, 'X') && !hasWon(full, 'O'));
    check("the starting board is not full", !isFull(start));
}
int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-4, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====
    if (n == 1 || n == 0) testTTT1();
    if (n == 2 || n == 0) testTTT2();
    if (n == 3 || n == 0) testTTT3();

    
    return 0;
}