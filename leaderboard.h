#pragma once
#include "common.h"
#include <vector>

bool rankBefore(const Player& a, const Player& b);
vector<Player> rankPlayers(vector<Player> players);
void showLeaderboard(const vector<Player>& players);