// tests/test_accounts.cpp  -  all Accounts tests (ACC-1 to ACC-7)
#include "../accounts.h"
#include "check.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <cstdio>

// ===== test functions: paste each piece's test function below this line =====

// ACC-1 load players
void testACC1() {
    cout << "\n=== ACC-1 ===\n";
    // 1. A file with 3 players
    ofstream out(PLAYERS_FILE);
    out << "ali 1234 41 12 5 5\n";
    out << "sara 1111 30 9 3 6\n";
    out << "hamza 2222 12 4 0 5\n";
    out.close();

    vector<Player> players = loadPlayers();
    check("3 players loaded", players.size() == 3);
    check("first player's name and PIN", players.size() == 3 && players[0].name == "ali" && players[0].pin == "1234");
    check("numbers loaded in the right order", players.size() == 3 && players[1].points == 30 && players[1].wins == 9
                                               && players[1].draws == 3 && players[1].losses == 6);

    // 2. No file at all (c_str() gives the file name in the form remove() needs)
    remove(PLAYERS_FILE.c_str());
    check("a missing file gives 0 players", loadPlayers().size() == 0);
    ifstream again(PLAYERS_FILE);
    check("the missing file was created", (bool)again);
}

int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-7, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====
    if (n == 1 || n == 0) testACC1();

    return 0;
}
