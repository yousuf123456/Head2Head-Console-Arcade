#include "accounts.h"
#include "utils.h"     // for printHeader and readWord (Yousuf's helpers)
#include <fstream>     // for ofstream (savePlayers)
#include <cctype>      // for tolower and isdigit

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

// REGISTER: creates a brand-new account
// asks for a username and a PIN, checks both, adds the player to the list,
// saves the file, and gives back the address of the new player
Player *registerPlayer(vector<Player> &players)
{
    // show the title bar:  ======= REGISTER =======
    printHeader("REGISTER");

    // ---------------- STEP 1 & 2: get a username that nobody has ----------------
    string name; // box to hold the username

    while (true) // keep asking until we get a free name
    {
        // ask the player to type a username
        name = readWord("Choose a username: ");

        // change every letter to lowercase, e.g. "Sara" becomes "sara"
        // so "Sara" and "sara" can't become two different accounts
        for (int i = 0; i < name.length(); i++)
        {
            name[i] = tolower(name[i]);
        }

        // look for this name in the list using findPlayer (ACC-3)
        // if it gives back an address (not nullptr), someone already has it
        if (findPlayer(players, name) != nullptr)
        {
            cout << "Username taken, try another." << endl;
            // the loop goes round again and asks for a new name
        }
        else
        {
            break; // name is free, leave the loop
        }
    }

    // ---------------- STEP 3 & 4: get a valid PIN, typed twice ----------------
    string pin; // box to hold the PIN

    while (true) // keep asking until the PIN is valid and confirmed
    {
        // ask for the PIN
        pin = readWord("Choose a 4-digit PIN: ");

        // start by assuming the PIN is OK only if it has exactly 4 characters
        bool ok = (pin.length() == 4);

        // now check every character: if any is NOT a digit, the PIN is not OK
        for (int i = 0; i < pin.length(); i++)
        {
            if (!isdigit(pin[i]))
            {
                ok = false;
            }
        }

        // if the PIN failed either check, show a message and ask again
        if (!ok)
        {
            cout << "PIN must be exactly 4 digits." << endl;
            continue; // jump back to the top of this loop
        }

        // ask the player to type the same PIN again to catch typos
        string again = readWord("Type the PIN again: ");

        // if the two PINs are different, show a message and start the PIN steps again
        if (again != pin)
        {
            cout << "PINs don't match." << endl;
            continue; // jump back to the top of this loop
        }

        break; // PIN is valid AND confirmed, leave the loop
    }

    // ---------------- STEP 5: create the player and save it ----------------
    Player p;      // a new empty player (points, wins, draws, losses start at 0)
    p.name = name; // store the username
    p.pin = pin;   // store the PIN

    players.push_back(p); // add the new player to the END of the list
    savePlayers(players); // write the whole list to players.txt straight away (ACC-2)

    cout << "Account created. Welcome, " << name << "!" << endl;

    // ---------------- STEP 6: give back the new player ----------------
    // players.back() = the last player in the list (the one we just added)
    // & = its address, so the rest of the app can update this exact player
    return &players.back();
}