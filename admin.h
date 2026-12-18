#pragma once
#include "common.h"
#include <vector>
#include <string>

string loadAdminPassword();
void saveAdminPassword(const string& password);
bool adminLogin(int triesLeft);
void listPlayers(const vector<Player>& players);
void showMatchLog(const vector<Match>& matches);
void deletePlayer(vector<Player>& players);
void resetPlayerStats(vector<Player>& players);
void adminPanel(vector<Player>& players, vector<Match>& matches);