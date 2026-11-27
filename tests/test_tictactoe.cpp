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

int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-4, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====
    if (n == 1 || n == 0) testTTT1();

    
    return 0;
}