#pragma once

#include <string>
using namespace std;

// Every game: int playX(const string& p1, const string& p2)
// returns 1 (Player 1 won), 2 (Player 2 won) or 0 (draw)

// games/tictactoe.cpp
int playTicTacToe(const string& p1, const string& p2);

// games/nim.cpp
int playNim(const string& p1, const string& p2);

// games/reaction.cpp
void makeCombos(char combo[2][3], int length);
int keyOwner(char key);
int raceRound(const char combo[2][3], int length, const string& p1, const string& p2);
int playReactionDuel(const string& p1, const string& p2);
