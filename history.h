#pragma once

#include "common.h"
#include <vector>
#include <string>

// ===== Saving and loading matches =====
vector<Match> loadMatches();                                 // HIS-1: reads matches.txt into a list
void appendMatch(const Match& m);                            // HIS-2: adds one match at the end of matches.txt

// ===== Recording a result =====
void applyOutcome(Player& p, char outcome);                  // HIS-3: 'W', 'D' or 'L'
void recordResult(Player& p1, Player& p2, const string& game, int result,
                  vector<Player>& players, vector<Match>& matches);   // HIS-3: points + save

// ===== Head-to-head between two players =====
struct H2HStats {
    int matches = 0, winsA = 0, winsB = 0, draws = 0, pointsA = 0, pointsB = 0;
    vector<Match> lastFive;                                  // their 5 most recent matches, newest last
};
H2HStats computeHeadToHead(const vector<Match>& matches, const string& a, const string& b);   // HIS-4
void showHeadToHead(const H2HStats& s, const string& a, const string& b);                     // HIS-5
string rivalryLine(const H2HStats& s, const string& a, const string& b);                      // HIS-5

// ===== One player's profile =====
struct ProfileStats {
    double winRate = 0;
    int streak = 0;
};
ProfileStats computeProfile(const Player& p, const vector<Match>& matches);          // HIS-6
int countStreak(const vector<Match>& matches, const string& name, int index);        // HIS-6: recursive
void showProfile(const Player& p, const ProfileStats& s);                             // HIS-7
