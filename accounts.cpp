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

// CHECK PIN (recursive): asks for the player's PIN
// gives back true if they type it right before running out of tries
bool checkPin(const Player* p, int triesLeft)
{
    // STOPPING CASE: no tries left, so give up
    if (triesLeft == 0)
    {
        cout << "Too many wrong tries." << endl;
        return false;
    }

    // ask for the PIN
    string pin = readWord("PIN: ");

    // right PIN: success
    if (pin == p->pin)        // p->pin = the PIN of the player that p points to
    {
        return true;
    }

    // wrong PIN: say how many tries are left after this one
    cout << "Wrong PIN, " << triesLeft - 1 << " tries left." << endl;

    // RECURSIVE CALL: ask again, with one try fewer
    // whatever that call answers (true/false) is passed straight back up
    return checkPin(p, triesLeft - 1);
}








// LOGIN: asks for a username, finds the player, then checks their PIN
// gives back the player's address, or nullptr if login failed
Player* loginPlayer(vector<Player>& players)
{
    // show the title bar:  ======= LOGIN =======
    printHeader("LOGIN");

    // ask for the username
    string name = readWord("Username: ");

    // make it lowercase, because usernames are stored in lowercase
    for (int i = 0; i < name.length(); i++)
    {
        name[i] = tolower(name[i]);
    }

    // look for this player using findPlayer (ACC-3)
    Player* p = findPlayer(players, name);

    // nobody has this name: login fails
    if (p == nullptr)
    {
        cout << "No such player." << endl;
        return nullptr;
    }

    // check the PIN, starting with 3 tries
    if (checkPin(p, 3))
    {
        cout << "Welcome back, " << p->name << "!" << endl;
        return p;             // login worked: give back this player's address
    }

    return nullptr;           // 3 wrong PINs: login fails
}



// SIGN-IN SCREEN: lets one player Login or Register
// playerNumber = 1 or 2 (shown in the title)
// other = the player already signed in (Player 1), or nullptr when signing in Player 1
// guestSlot = only for the optional Guest choice (not used yet)
// gives back the player who signed in, or nullptr if they chose Back
Player* signInScreen(vector<Player>& players, int playerNumber,
                     const Player* other, Player& guestSlot)
{
    while (true) // keep showing the menu until someone signs in or goes back
    {
        // title bar, e.g.  ======= PLAYER 2 =======
        printHeader("PLAYER " + to_string(playerNumber));

        // the menu options
        cout << "  1. Login" << endl;
        cout << "  2. Register" << endl;
        cout << "  0. Back" << endl;

        // read the choice; readInt only accepts 0, 1 or 2
        int choice = readInt("Choose: ", 0, 2);

        Player* p = nullptr;  // will hold whoever signs in

        // run the option they picked
        switch (choice)
        {
            case 1:
                p = loginPlayer(players);       // ACC-5
                break;
            case 2:
                p = registerPlayer(players);    // ACC-4
                break;
            case 0:
                return nullptr;                 // Back: nobody signed in
        }

        // login failed (wrong PIN / unknown name): show the menu again
        if (p == nullptr)
        {
            continue;
        }

        // same account as Player 1? (both pointers hold the same address)
        if (p == other)
        {
            cout << "Already signed in as Player 1." << endl;
            continue;         // show the menu again
        }

        // success: give back the player who signed in
        return p;
    }
}