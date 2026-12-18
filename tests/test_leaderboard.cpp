// tests/test_leaderboard.cpp  -  all Leaderboard tests (LB-1 to LB-2)
#include "../leaderboard.h"
#include "check.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>   // sort

// ===== test functions: paste each piece's test function below this line =====

// LB-1 rank players
void testLB1() {
    cout << "\n=== LB-1 ===\n";
    vector<Player> players(3);
    players[0].name = "a";  players[0].points = 9;   players[0].wins = 3;
    players[1].name = "b";  players[1].points = 9;   players[1].wins = 2;
    players[2].name = "c";  players[2].points = 12;  players[2].wins = 4;

    check("more points ranks higher", rankBefore(players[2], players[0]));
    check("equal points: more wins ranks higher", rankBefore(players[0], players[1]));

    // the same copy + sort that showLeaderboard does
    vector<Player> ranked = players;
    sort(ranked.begin(), ranked.end(), rankBefore);
    check("order is c, a, b", ranked[0].name == "c" && ranked[1].name == "a" && ranked[2].name == "b");
    check("the original list is unchanged", players[0].name == "a" && players[2].name == "c");
}

// LB-2 show the leaderboard (check by eye)
void testLB2() {
    cout << "\n=== LB-2 ===\n";
    vector<Player> players(3);
    players[0].name = "sara";   players[0].points = 30;  players[0].wins = 9;   players[0].draws = 3;  players[0].losses = 6;
    players[1].name = "ali";    players[1].points = 41;  players[1].wins = 12;  players[1].draws = 5;  players[1].losses = 5;
    players[2].name = "hamza";  players[2].points = 12;  players[2].wins = 4;   players[2].losses = 5;
    showLeaderboard(players);

    vector<Player> empty;
    showLeaderboard(empty);
}


int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-2, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====

    if (n == 1 || n == 0) testLB1();
    if (n == 2 || n == 0) testLB2();


    
    return 0;
}