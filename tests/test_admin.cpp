// tests/test_admin.cpp  -  all Admin tests (ADM-1 to ADM-8)
#include "../admin.h"
#include "check.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <cstdio>


// ===== test functions: paste each piece's test function below this line =====


// ADM-1 admin password file and recursive login
void testADM1() {
    cout << "\n=== ADM-1 ===\n";
    remove(ADMIN_FILE.c_str());                 // pretend this is the first run
    check("first run gives the default password", loadAdminPassword() == "admin123");
    check("...and still gives it the second time", loadAdminPassword() == "admin123");

    ofstream out(ADMIN_FILE);                   // save a different password by hand
    out << "letmein";
    out.close();
    check("a saved password is loaded back", loadAdminPassword() == "letmein");

    out.open(ADMIN_FILE);                       // put the default back
    out << "admin123";
    out.close();

    // Type: wrong   then   admin123
    check("right password on the 2nd try", adminLogin(3) == true);
    // Type: a   b   c     (three wrong)
    check("3 wrong tries -> false", adminLogin(3) == false);
}


// ADM-2 view all players (check by eye)
void testADM2() {
    cout << "\n=== ADM-2 ===\n";
    vector<Player> players(2);
    players[0].name = "ali";   players[0].pin = "1234";  players[0].points = 41;  players[0].wins = 12;
    players[1].name = "sara";  players[1].pin = "1111";  players[1].points = 30;  players[1].wins = 9;
    listPlayers(players);

    vector<Player> none;
    listPlayers(none);
}


// ADM-3 view match log, newest first (check by eye)
void testADM3() {
    cout << "\n=== ADM-3 ===\n";
    vector<Match> matches = {
        {"13-11-2026", "18:00", "ali", "sara", "Nim",    "ali"},
        {"14-11-2026", "12:40", "ali", "sara", "Wordle", "sara"},
        {"15-11-2026", "09:10", "ali", "sara", "Pig",    "draw"},
    };
    showMatchLog(matches);
}


// ADM-4 delete a player
void testADM4() {
    cout << "\n=== ADM-4 ===\n";
    vector<Player> players(3);
    players[0].name = "ali";
    players[1].name = "sara";
    players[2].name = "hamza";

    // Type: sara   then   y
    deletePlayer(players);
    check("2 players left", players.size() == 2);
    check("ali and hamza remain, in order", players.size() == 2 && players[0].name == "ali" && players[1].name == "hamza");

    // Type: zed     (unknown: a message, nothing removed)
    deletePlayer(players);
    check("an unknown name removes nothing", players.size() == 2);

    // Type: ali   then   n     (answer no)
    deletePlayer(players);
    check("answering n keeps the player", players.size() == 2);
}

// ADM-5 reset a player's stats
void testADM5() {
    cout << "\n=== ADM-5 ===\n";
    vector<Player> players(2);
    players[0].name = "ali";
    players[0].points = 41;  players[0].wins = 12;  players[0].draws = 5;  players[0].losses = 5;
    players[1].name = "sara";
    players[1].points = 30;

    // Type: ali   then   y
    resetPlayerStats(players);
    check("ali's numbers are all 0", players[0].points == 0 && players[0].wins == 0
                                     && players[0].draws == 0 && players[0].losses == 0);
    check("ali's account still exists", players.size() == 2 && players[0].name == "ali");
    check("sara is untouched", players[1].points == 30);
}


// ADM-8 admin panel menu
void testADM8() {
    cout << "\n=== ADM-8 ===\n";
    vector<Player> players(1);
    players[0].name = "ali";
    vector<Match> matches;

    // Type: 1 (view players), Enter, 2 (match log), Enter, 0 (logout)
    adminPanel(players, matches);
    cout << "Back from the admin panel: Logout works.\n";
}


int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-8, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====

    if (n == 1 || n == 0) testADM1();
    if (n == 2 || n == 0) testADM2();
    if (n == 3 || n == 0) testADM3();
    if (n == 4 || n == 0) testADM4();
    if (n == 5 || n == 0) testADM5();
    if (n == 8 || n == 0) testADM8();
    
    return 0;
}