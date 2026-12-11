#pragma once

#include <string>
#include <iostream>

using namespace std;

struct Player {
    string name;
    string pin;
    int points = 0, wins = 0, draws = 0, losses = 0;
    bool isGuest = false;
};

struct Match {
    string date, time, p1, p2, game, winner;   // winner = a username or "draw"
};

// Files paths (kept constant so they are not mistakenly changed in the code)
const string PLAYERS_FILE = "data/players.txt"; 
const string MATCHES_FILE = "data/matches.txt";
const string ADMIN_FILE = "data/admin.txt";
const string WORDS_FILE = "data/words.txt";
const string HANGMAN_WORDS_FILE = "data/hangman_words.txt";

// Game points (kept constant so they are not mistakenly changed in the code)
const int WIN_POINTS = 3, DRAW_POINTS = 1; 

// Game names (kept constant so they are not mistakenly changed in the code)
// ONE WORD each, no spaces: matches.txt is read with >>, which stops at a space,
// so "Reaction Duel" would be split in two and break loading the match history.
const string GAME_TIC_TAC_TOE = "TicTacToe";
const string GAME_HANGMAN = "Hangman";
const string GAME_NIM = "Nim";
const string GAME_REACTION_DUEL = "ReactionDuel";
const string GAME_WORDLE = "Wordle";
const string GAME_PIG = "Pig";