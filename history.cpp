#include "history.h"
#include "utils.h"      // todayDate, nowTime
#include "accounts.h"   // savePlayers (Orainub, ACC-2)
#include <fstream>
#include <iomanip>      // setw, to line up the columns of the head-to-head screen
#include <cmath>        // round, for the win rate on the profile screen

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

// Adds one outcome to one player's numbers.
// In: p = the player (& so the caller's real player changes, not a copy),
//     outcome = 'W' (win), 'D' (draw) or 'L' (loss).
void applyOutcome(Player& p, char outcome) {
    if (outcome == 'W') {
        p.points += WIN_POINTS;
        p.wins++;
    } else if (outcome == 'D') {
        p.points += DRAW_POINTS;
        p.draws++;
    } else if (outcome == 'L') {
        p.losses++;
    }
}

// Turns a game result into points and saves it: called after every game.
// In: p1, p2 = the two players (references into the players list, so the list itself changes),
//     game = the game's name, result = 1 (p1 won), 2 (p2 won) or 0 (draw),
//     players, matches = the app's real lists.
// A match with a guest is never saved and changes nobody's numbers.
void recordResult(Player& p1, Player& p2, const string& game, int result,
                  vector<Player>& players, vector<Match>& matches) {
    if (p1.isGuest || p2.isGuest) return;

    // Turn the result into one letter per player
    char outcome1, outcome2;
    if (result == 1) {
        outcome1 = 'W';  outcome2 = 'L';
    } else if (result == 2) {
        outcome1 = 'L';  outcome2 = 'W';
    } else {
        outcome1 = 'D';  outcome2 = 'D';
    }

    applyOutcome(p1, outcome1);
    applyOutcome(p2, outcome2);

    // The match record: winner is the winner's name, or "draw"
    Match m;
    m.date = todayDate();
    m.time = nowTime();
    m.p1 = p1.name;
    m.p2 = p2.name;
    m.game = game;
    
    if (result == 1)      m.winner = p1.name;
    else if (result == 2) m.winner = p2.name;
    else                  m.winner = "draw";

    // Save: in memory (the app's list) and on disk (matches.txt).
    // p1 and p2 refer to players inside the list, so the list already holds the new numbers.
    matches.push_back(m);
    appendMatch(m);
    savePlayers(players);      // rewrite players.txt with the new points (ACC-2)
}

// Works out the whole rivalry between two players from the match list.
// In: matches = every saved match (const &: read without copying, cannot be changed),
//     a, b = the two players' names.
// Out: one H2HStats struct holding all the numbers (a struct lets a function return many values).
// A match saved as "b a" counts the same as "a b"; matches with anyone else are ignored.
H2HStats computeHeadToHead(const vector<Match>& matches, const string& a, const string& b) {
    H2HStats s;
    vector<Match> pairMatches;   // only the matches between a and b, oldest first

    for (int i = 0; i < (int)matches.size(); i++) {
        Match m = matches[i];

        // Keep the match only if it was a against b, in either order
        if ((m.p1 == a && m.p2 == b) || (m.p1 == b && m.p2 == a)) {
            s.matches++;
            pairMatches.push_back(m);

            if (m.winner == a) {
                s.winsA++;
                s.pointsA += WIN_POINTS;
            } else if (m.winner == b) {
                s.winsB++;
                s.pointsB += WIN_POINTS;
            } else if (m.winner == "draw") {
                s.draws++;
                s.pointsA += DRAW_POINTS;
                s.pointsB += DRAW_POINTS;
            }
        }
    }

    // Last five: new matches are always added at the end, so the newest are the last ones.
    // Start 5 from the end, or at 0 if they have played fewer than 5 matches.
    int start = (int)pairMatches.size() - 5;
    if (start < 0) start = 0;

    for (int i = start; i < (int)pairMatches.size(); i++) {
        s.lastFive.push_back(pairMatches[i]);
    }

    return s;
}

// Prints the rivalry screen between a and b: totals, points and their last 5 matches.
// In: s = the numbers from computeHeadToHead, a, b = the two names (all const &: read only).
void showHeadToHead(const H2HStats& s, const string& a, const string& b) {
    printHeader(a + " vs " + b);

    cout << "  Played " << s.matches << "    "
         << a << " " << s.winsA << " - " << s.winsB << " " << b
         << "    Draws " << s.draws << "\n";
    cout << "  Points       " << a << " " << s.pointsA << " - " << s.pointsB << " " << b << "\n";

    cout << "  Last 5:\n";
    if (s.lastFive.size() == 0) {
        cout << "    No matches yet\n";
        return;
    }

    // left << setw(12) pads each value to 12 characters so the columns line up
    for (int i = 0; i < (int)s.lastFive.size(); i++) {
        cout << "    " << left << setw(12) << s.lastFive[i].date
             << setw(12) << s.lastFive[i].game << s.lastFive[i].winner << "\n";
    }
}

// Returns one sentence summing up the rivalry, for the lobby and the result screen.
// e.g. "ali leads 8 - 4 (2 draws)", "Level at 3 - 3", or "First match!" if they never played.
string rivalryLine(const H2HStats& s, const string& a, const string& b) {
    if (s.matches == 0) return "First match!";

    string line;
    if (s.winsA > s.winsB)
        line = a + " leads " + to_string(s.winsA) + " - " + to_string(s.winsB);
    else if (s.winsB > s.winsA)
        line = b + " leads " + to_string(s.winsB) + " - " + to_string(s.winsA);
    else
        line = "Level at " + to_string(s.winsA) + " - " + to_string(s.winsB);

    // Mention the draws, with "draw" (one) or "draws" (more than one)
    if (s.draws == 1)     line += " (1 draw)";
    else if (s.draws > 1) line += " (" + to_string(s.draws) + " draws)";

    return line;
}

// RECURSIVE: counts how many matches in a row the player has won,
// starting at matches[index] and going back one match per call.
// In: matches = every saved match (oldest first), name = the player, index = the match to look at.
// Out: the number of wins in a row.
int countStreak(const vector<Match>& matches, const string& name, int index) {
    // Stopping case: no matches left to look at
    if (index < 0) return 0;

    Match m = matches[index];

    // The player is not in this match: skip it, it does not break the streak
    if (m.p1 != name && m.p2 != name) return countStreak(matches, name, index - 1);

    // The player won: this win counts, plus the streak before it
    if (m.winner == name) return 1 + countStreak(matches, name, index - 1);

    // A draw or a loss: the streak ends here
    return 0;
}

// Works out the numbers for one player's profile: win rate and current winning streak.
// In: p = the player, matches = every saved match (both const &: read only).
// Out: one ProfileStats struct.
ProfileStats computeProfile(const Player& p, const vector<Match>& matches) {
    ProfileStats s;

    // Win rate: wins as a percentage of all games played.
    // 100.0 (not 100) makes it a decimal division: 6 / 11 -> 54.5, not 54.
    // played == 0 is checked first, because dividing by zero is not allowed.
    int played = p.wins + p.draws + p.losses;
    if (played == 0) s.winRate = 0;
    else s.winRate = p.wins * 100.0 / played;

    // Streak: start from the newest match (the last one in the list).
    s.streak = countStreak(matches, p.name, (int)matches.size() - 1);

    return s;
}

// Prints one player's profile screen: points, record, win rate and streak.
// In: p = the player, s = the numbers from computeProfile (both const &: read only).
void showProfile(const Player& p, const ProfileStats& s) {
    printHeader("PROFILE: " + p.name);

    cout << "  Points   " << p.points << "\n";
    cout << "  Record   " << p.wins << " W   " << p.draws << " D   " << p.losses << " L\n";

    // round() rounds to the nearest whole number (54.545 -> 55); (int) then drops the ".0"
    cout << "  Win rate " << (int)round(s.winRate) << "%\n";

    cout << "  Streak   ";
    if (s.streak == 0)      cout << "none\n";
    else if (s.streak == 1) cout << "1 win in a row\n";
    else                    cout << s.streak << " wins in a row\n";
}
