#pragma once

#include "common.h"
#include <vector>
#include <string>

// ===== Yousuf =====
vector<Player> loadPlayers();                                // ACC-1: reads players.txt into a list

// ===== Orainub =====
void savePlayers(const vector<Player>& players);             // ACC-2: writes the whole list to players.txt
Player* findPlayer(vector<Player>& players, const string& name);   // ACC-3: nullptr if not found
Player* registerPlayer(vector<Player>& players);             // ACC-4: returns the new player
Player* loginPlayer(vector<Player>& players);                // ACC-5: nullptr if login failed
bool checkPin(const Player* p, int triesLeft);               // ACC-5: recursive, asks again with one fewer try
Player* signInScreen(vector<Player>& players, int playerNumber,
                     const Player* other);                   // ACC-7: nullptr = Back
