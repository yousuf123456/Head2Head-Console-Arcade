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

int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-9, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====
    if (n == 1 || n == 0) testHIS1();
    if (n == 2 || n == 0) testHIS2();

    return 0;
}
