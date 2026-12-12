// tests/test_history.cpp  -  all History and stats tests (HIS-1 to HIS-9)
#include "../history.h"
#include "check.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <cstdio>

// ===== test functions: paste each piece's test function below this line =====

// HIS-1 load matches
void testHIS1() {
    cout << "\n=== HIS-1 ===\n";
    ofstream out(MATCHES_FILE);
    out << "14-11-2026 12:40 ali sara Wordle ali\n";
    out << "14-11-2026 12:52 ali sara Pig draw\n";
    out.close();

    vector<Match> matches = loadMatches();
    check("2 matches loaded", matches.size() == 2);
    check("every field of the first match", matches.size() == 2 && matches[0].date == "14-11-2026"
          && matches[0].time == "12:40" && matches[0].p1 == "ali" && matches[0].p2 == "sara"
          && matches[0].game == "Wordle" && matches[0].winner == "ali");
    check("a draw is read as \"draw\"", matches.size() == 2 && matches[1].winner == "draw");

    remove(MATCHES_FILE.c_str());
    check("a missing file gives 0 matches", loadMatches().size() == 0);
}

// HIS-2 append one match
void testHIS2() {
    cout << "\n=== HIS-2 ===\n";
    remove(MATCHES_FILE.c_str());          // start with no file
    Match a = {"15-11-2026", "10:00", "ali", "sara", "Nim", "sara"};
    Match b = {"15-11-2026", "10:05", "ali", "sara", "Pig", "draw"};
    appendMatch(a);
    appendMatch(b);

    ifstream in(MATCHES_FILE);
    string line1, line2;
    getline(in, line1);
    getline(in, line2);
    check("the first match is still there", line1 == "15-11-2026 10:00 ali sara Nim sara");
    check("the second match was added after it", line2 == "15-11-2026 10:05 ali sara Pig draw");
}

// HIS-3 record a result
void testHIS3() {
    cout << "\n=== HIS-3 ===\n";
    vector<Player> players(2);
    players[0].name = "ali";   players[0].pin = "1234";
    players[1].name = "sara";  players[1].pin = "1111";
    vector<Match> matches;

    recordResult(players[0], players[1], "Nim", 1, players, matches);      // ali wins
    check("the winner gets 3 points and a win", players[0].points == 3 && players[0].wins == 1);
    check("the loser gets a loss", players[1].points == 0 && players[1].losses == 1);
    check("the match is added to the list", matches.size() == 1 && matches[0].winner == "ali" && matches[0].game == "Nim");

    recordResult(players[0], players[1], "Pig", 0, players, matches);      // draw
    check("a draw gives 1 point each", players[0].points == 4 && players[1].points == 1);
    check("a draw is saved as \"draw\"", matches.size() == 2 && matches[1].winner == "draw");

    Player guest;
    guest.name = "Guest2";
    guest.isGuest = true;
    recordResult(players[0], guest, "Nim", 1, players, matches);           // guest match
    check("a guest match changes nothing", players[0].points == 4 && matches.size() == 2);
}

// HIS-4 head-to-head numbers
void testHIS4() {
    cout << "\n=== HIS-4 ===\n";
    vector<Match> m = {
        {"d", "t", "ali",  "sara",  "TicTacToe", "ali"},
        {"d", "t", "sara", "ali",   "Pig",       "ali"},      // order swapped: still counts
        {"d", "t", "ali",  "hamza", "Nim",       "ali"},      // another pair: ignored
        {"d", "t", "ali",  "sara",  "Wordle",    "draw"},
        {"d", "t", "sara", "ali",   "Nim",       "sara"},
        {"d", "t", "ali",  "sara",  "Pig",       "ali"},
        {"d", "t", "ali",  "sara",  "Hangman",   "ali"},
    };
    H2HStats s = computeHeadToHead(m, "ali", "sara");
    check("6 matches between ali and sara", s.matches == 6);
    check("ali 4 wins, sara 1 win, 1 draw", s.winsA == 4 && s.winsB == 1 && s.draws == 1);
    check("points: ali 13, sara 4", s.pointsA == 13 && s.pointsB == 4);
    check("five recent matches kept", s.lastFive.size() == 5);
    check("the oldest of them is the swapped Pig match", s.lastFive.size() == 5 && s.lastFive[0].game == "Pig" && s.lastFive[0].p1 == "sara");
    check("the newest is last", s.lastFive.size() == 5 && s.lastFive[4].game == "Hangman");

    check("a pair that never played has 0 matches", computeHeadToHead(m, "sara", "hamza").matches == 0);
}

// HIS-5 head-to-head screen and lobby line
void testHIS5() {
    cout << "\n=== HIS-5 ===\n";
    H2HStats s;
    check("no matches -> First match!", rivalryLine(s, "Ali", "Sara") == "First match!");

    s.matches = 14;  s.winsA = 8;  s.winsB = 4;  s.draws = 2;
    string line = rivalryLine(s, "Ali", "Sara");
    cout << "Lobby line: " << line << "\n";
    // find() gives the position of some text, or string::npos if it is not there
    check("says Ali leads", line.find("Ali leads") != string::npos);
    check("shows 8 - 4", line.find("8 - 4") != string::npos);
    check("mentions the draws", line.find("2 draws") != string::npos);

    s.winsA = 4;  s.winsB = 8;
    check("Sara leads when she has more wins", rivalryLine(s, "Ali", "Sara").find("Sara leads 8 - 4") != string::npos);
    s.winsA = 3;  s.winsB = 3;
    check("equal wins -> Level", rivalryLine(s, "Ali", "Sara").find("Level") != string::npos);

    // By eye: compare with the App Guide mock-up
    s.winsA = 8;  s.winsB = 4;
    s.lastFive = { {"14-11-2026", "12:40", "ali", "sara", "Pig", "ali"} };
    showHeadToHead(s, "Ali", "Sara");
}

int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-9, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====
    if (n == 1 || n == 0) testHIS1();
    if (n == 2 || n == 0) testHIS2();
    if (n == 3 || n == 0) testHIS3();
    if (n == 4 || n == 0) testHIS4();
    if (n == 5 || n == 0) testHIS5();

    return 0;
}
