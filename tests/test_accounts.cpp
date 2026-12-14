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
// ACC-3 find a player
void testACC3() {
    cout << "\n=== ACC-3 ===\n";
    vector<Player> players(2);
    players[0].name = "ali";
    players[1].name = "sara";

    Player* p = findPlayer(players, "sara");
    check("sara was found", p != nullptr);
    if (p != nullptr) {
        p->wins++;                      // change through the pointer...
        check("...changes the real record in the vector", players[1].wins == 1);
        check("the pointer holds the address of players[1]", p == &players[1]);
    }
    check("an unknown name gives nullptr", findPlayer(players, "zed") == nullptr);
}


// ACC-2 save players
void testACC2() {
    cout << "\n=== ACC-2 ===\n";
    vector<Player> players(3);
    players[0].name = "ali";    players[0].pin = "1234";
    players[0].points = 9;      players[0].wins = 3;   players[0].losses = 1;
    players[1].name = "Guest1"; players[1].isGuest = true;           // must NOT be saved
    players[2].name = "sara";   players[2].pin = "1111";
    players[2].points = 4;      players[2].wins = 1;   players[2].draws = 1;   players[2].losses = 2;

    savePlayers(players);

    // Read the file back, one whole line at a time (getline reads a full line)
    ifstream in(PLAYERS_FILE);
    string line1, line2, line3;
    getline(in, line1);
    getline(in, line2);
    bool hasThirdLine = (bool)getline(in, line3);

    check("first line is ali's record", line1 == "ali 1234 9 3 0 1");
    check("second line is sara's record", line2 == "sara 1111 4 1 1 2");
    check("the guest was not saved (only 2 lines)", !hasThirdLine);
}



// ACC-4 register (type the answers shown below)
void testACC4() {
    cout << "\n=== ACC-4 ===\n";
    vector<Player> players(1);
    players[0].name = "ali";
    players[0].pin = "1234";
    players.reserve(10);     // room to grow, so the returned pointer stays valid

    // Type, one per prompt:
    //   ali               -> refused: name taken
    //   Sara              -> accepted (stored as "sara")
    //   12a4              -> refused: not all digits
    //   123               -> refused: not 4 digits
    //   1234, then 9999   -> refused: confirmation does not match
    //   1234, then 1234   -> accepted
    Player* p = registerPlayer(players);
    check("a player was returned", p != nullptr);
    check("name stored in lowercase", p != nullptr && p->name == "sara");
    check("PIN stored", p != nullptr && p->pin == "1234");
    check("the list now has 2 players", players.size() == 2);

    // The last line of the file must be sara's
    ifstream in(PLAYERS_FILE);
    string line, last;
    while (getline(in, line)) last = line;
    check("sara was saved to the file straight away", last.substr(0, 9) == "sara 1234");
}


// ACC-5 login with recursive PIN retries
void testACC5() {
    cout << "\n=== ACC-5 ===\n";
    vector<Player> players(1);
    players[0].name = "ali";
    players[0].pin = "1234";

    // Type: Ali  then  0000  then  1234     (wrong once, then right)
    Player* p = loginPlayer(players);
    check("logged in after one wrong PIN", p != nullptr && p->name == "ali");

    // Type: zed     (unknown username)
    check("unknown username returns nullptr", loginPlayer(players) == nullptr);

    // Type: 1111  2222  3333     (three wrong PINs)
    check("checkPin gives up after 3 wrong tries", checkPin(&players[0], 3) == false);
}




// ACC-7 sign-in screen (type the answers shown below)
void testACC7() {
    cout << "\n=== ACC-7 ===\n";
    vector<Player> players(2);
    players[0].name = "ali";   players[0].pin = "1234";
    players[1].name = "sara";  players[1].pin = "1111";
    players.reserve(10);
    Player guest1, guest2;

    // Player 1 - type: 1, ali, 1234
    Player* p1 = signInScreen(players, 1, nullptr, guest1);
    check("Player 1 is ali", p1 != nullptr && p1->name == "ali");

    // Player 2 - type: 1, ali, 1234   (must be refused: already Player 1)
    //      then type:  1, sara, 1111
    Player* p2 = signInScreen(players, 2, p1, guest2);
    check("Player 2 is sara", p2 != nullptr && p2->name == "sara");

    // Type: 0   (Back)
    check("Back returns nullptr", signInScreen(players, 2, p1, guest2) == nullptr);
}



int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-7, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====
    if (n == 1 || n == 0) testACC1();
    if (n == 3 || n == 0) testACC3();
    if (n == 2 || n == 0) testACC2();
    if (n == 4 || n == 0) testACC4();
    if (n == 5 || n == 0) testACC5();
    if (n == 7 || n == 0) testACC7();
    return 0;
}
