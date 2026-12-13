#include "accounts.h"
#include <fstream>

using namespace std;

// Reads every player saved in players.txt into a list.
// Each line is: name pin points wins draws losses   (e.g. "ali 1234 41 12 5 5")
// If the file does not exist yet, it is created empty and an empty list is returned.
// Out: the list of all saved players.
vector<Player> loadPlayers()
{
    vector<Player> players;

    fstream file;
    file.open(PLAYERS_FILE, ios::in); // ios::in = open for reading

    // No file yet (first run): create an empty one so later saves have a file to write to
    if (!file.is_open())
    {
        file.open(PLAYERS_FILE, ios::out); // ios::out = open for writing (creates the file)
        file.close();
        return players;
    }

    // Read in the same order savePlayers writes: name, PIN, points, wins, draws, losses.
    // Keep reading until the end of the file (eof = end of file).
    while (!file.eof())
    {
        Player p;
        file >> p.name >> p.pin >> p.points >> p.wins >> p.draws >> p.losses;

        // Handles the empty read after the file's last newline: that read fails (eof is only set
        // after a failed read), so no player was read and we stop instead of adding an empty one
        if (file.fail())
            break;

        players.push_back(p);
    }

    file.close();
    return players;
}
#include "accounts.h"

// searches the list for a player with this name
// returns the address of that player, or nullptr if not found
Player *findPlayer(vector<Player> &players, const string &name)
{
    for (int i = 0; i < players.size(); i++)
    {
        if (players[i].name == name)
        {
            return &players[i];
        }
    }
    return nullptr;
}


// writes every registered player to players.txt, one line each
// guests are skipped because they are never saved
void savePlayers(const vector<Player> &players)
{
    ofstream file(PLAYERS_FILE); // opening this way empties the file first

    for (int i = 0; i < players.size(); i++)
    {
        if (players[i].isGuest)
        {
            continue; // skip guests, go to the next player
        }

        file << players[i].name << " "
             << players[i].pin << " "
             << players[i].points << " "
             << players[i].wins << " "
             << players[i].draws << " "
             << players[i].losses << endl;
    }
}