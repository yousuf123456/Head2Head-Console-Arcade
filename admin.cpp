#include "admin.h"
#include "accounts.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>     // tolower

using namespace std;

// Purpose: Saves the new admin password inside a txt file.
// In: The new Password.
// Out: Nothing (void function)
void saveAdminPassword(const string& password){

    ofstream file(ADMIN_FILE);
    file << password;
}

// Purpose: returns the saved admin password by reading it through the ADMIN_FILE txt file.
// Also sets the default password if the txt file for password doesn't exist.
// In: nothing
// Out: the stored password.
string loadAdminPassword(){

    ifstream file(ADMIN_FILE);
    string password;

    if (!file){
        saveAdminPassword("admin123");
        return "admin123";
    }
    else{
        file >> password;
        return password;
    }   
}

// Purpose: prompt the user to enter password. recursively calls the function if incorrect password is entered
// for a certain amount of tries. After that, the recursive call stops and the function returns false.
// In: number of tries left
// Out: true if password is correct, false if tries left become zero
bool adminLogin(int triesLeft) {
    if (triesLeft == 0){
        cout << "Too many wrong tries" << endl;
        return false;
    }
    string password = readWord("Admin password: ");
    if ( password == loadAdminPassword())
        return true;
    else{
        cout << "Wrong password, " << triesLeft - 1 << " tries left." << endl;
        return adminLogin(triesLeft - 1);
    }

}

// Purpose: prints the list of total players registered inside the game in tabular form.
// In: vector of struct players.
// Out: nothing, the function only prints.

// using const & so that the provided list is read-only and only data can be printed
void listPlayers(const vector<Player>& players){
    // printing no players if there are no players registered in the system
    if (players.size() == 0){
        cout << "No players yet" << endl;
        return;
    }
    // printing the column titles
    cout << left << setw(12) << "Name" << setw(5) << "Pts" 
    << setw(4) << "W" << setw(4) << "D" << setw(4) << "L" << endl;
    
    // looping through the provided list and printing the data of each player
    for (int i = 0; i < players.size(); i++){

        cout << left << setw(12) << players[i].name << setw(5) << players[i].points 
        << setw(4) << players[i].wins << setw(4) << players[i].draws 
        << setw(4) << players[i].losses << endl;
    }
}

// Purpose: displays the data and record of the matches. the match logs are printed in the order 
// of "newest first", the latest matches will be displayed first.
// In: vector of structs matches. const & is used so that the data provided is read-only.
// Out: Nothing, the function only prints the match log.
void showMatchLog(const vector<Match>& matches){

    if (matches.size() == 0)  { 
        cout << "No matches yet" << endl;
        return;
    }

    for (int i = matches.size() - 1; i >= 0; i--){
        cout << left << setw(12) << matches[i].date << setw(7) << matches[i].time 
        << setw(10) << matches[i].p1 << " vs " << setw(10) << matches[i].p2 
        << setw(13) << matches[i].game << matches[i].winner << endl;
    }
}

// Purpose: lets the admin permanently delete a player account after confirming.
// In: the real list of players (& so the player is removed from the app's own list).
// Out: nothing; prints whether the player was deleted.
void deletePlayer(vector<Player>& players){

    string name = readWord("Delete which player? ");

    // usernames are stored in lowercase, so "Ali" must become "ali" to be found
    for (int i = 0; i < name.length(); i++){
        name[i] = tolower(name[i]);
    }

    // find the player's position; -1 means "not found yet"
    int index = -1;
    for (int i = 0; i < players.size(); i++){
        if (players[i].name == name){
            index = i;
            break;      // found, so stop searching
        }
    }

    if (index == -1){
        cout << "No such player" << endl;
        return;
    }

    // answering n (false) means: stop, delete nothing
    if (!readYesNo("Delete " + name + " permanently? (y/n): "))
        return;

    // begin() + index = the position of that player; erase removes it
    players.erase(players.begin() + index);

    savePlayers(players);

    cout << name << " deleted." << endl;
}


// Purpose: wipes one player's points and W/D/L back to 0, but keeps their account.
// In: the real list of players (we change a player inside it through a pointer).
// Out: nothing, just prints what happened.
void resetPlayerStats(vector<Player>& players){

    string name = readWord("Reset which player? ");

    // usernames are stored in lowercase, so "Ali" must become "ali" to be found
    for (int i = 0; i < name.length(); i++){
        name[i] = tolower(name[i]);
    }

    // findPlayer hands us the address of that player inside the list (or nullptr)
    Player* p = findPlayer(players, name);
    if (p == nullptr){
        cout << "No such player" << endl;
        return;
    }

    if (!readYesNo("Reset " + name + "'s stats? (y/n): "))
        return;

    // changing through the pointer changes the real player in the list
    p->points = 0;
    p->wins = 0;
    p->draws = 0;
    p->losses = 0;

    savePlayers(players);
    cout << name << ": 0 pts 0W 0D 0L" << endl;
}

// Purpose: the admin's menu, it keeps showing until the admin logs out.
// In: the app's real players and matches lists (so deletes/resets actually stick).
// Out: nothing, returns to the main menu on 0.
void adminPanel(vector<Player>& players, vector<Match>& matches){

    while (true){
        clearScreen();
        printHeader("ADMIN PANEL", 40);
        cout << "  1. View all players" << endl;
        cout << "  2. View match log" << endl;
        cout << "  3. Delete a player" << endl;
        cout << "  4. Reset a player's stats" << endl;
        cout << "  0. Logout" << endl;

        int choice = readInt("Choose: ", 0, 4);
        if (choice == 0)
            return;

        switch (choice){
            case 1: listPlayers(players);      break;
            case 2: showMatchLog(matches);     break;
            case 3: deletePlayer(players);     break;
            case 4: resetPlayerStats(players); break;
        }

        pauseScreen();   // give the admin a moment to read before the menu comes back
    }
}


