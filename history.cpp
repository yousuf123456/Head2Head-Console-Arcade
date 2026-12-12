#include "history.h"
#include <fstream>

using namespace std;

// Reads every match saved in matches.txt into a list (oldest first, newest last).
// Each line is: date time p1 p2 game winner   (e.g. "14-11-2026 12:40 ali sara Nim ali")
// winner is a username or "draw".
// If the file does not exist yet, it is created empty and an empty list is returned.
// Out: the list of all saved matches.
vector<Match> loadMatches() {
    vector<Match> matches;

    fstream file;
    file.open(MATCHES_FILE, ios::in);   // ios::in = open for reading

    // No file yet (first run): create an empty one so later matches have a file to be added to
    if (!file.is_open()) {
        file.open(MATCHES_FILE, ios::out);   // ios::out = open for writing (creates the file)
        file.close();
        return matches;
    }

    // Read in the same order appendMatch writes: date, time, p1, p2, game, winner.
    // Keep reading until the end of the file (eof = end of file).
    while (!file.eof()) {
        Match m;
        file >> m.date >> m.time >> m.p1 >> m.p2 >> m.game >> m.winner;

        // Handles the empty read after the file's last newline: that read fails (eof is only set
        // after a failed read), so no match was read and we stop instead of adding an empty one
        if (file.fail()) break;

        matches.push_back(m);
    }

    file.close();
    return matches;
}

// Adds one match as a new last line of matches.txt, keeping every line already there.
// In: m = the match to save (const &: read without copying, and cannot be changed).
void appendMatch(const Match& m) {
    fstream file;
    file.open(MATCHES_FILE, ios::app);   // ios::app = append: write at the end instead of wiping the file

    // Same order loadMatches reads: date, time, p1, p2, game, winner
    file << m.date << " " << m.time << " " << m.p1 << " " << m.p2 << " "
         << m.game << " " << m.winner << endl;

    file.close();
}
