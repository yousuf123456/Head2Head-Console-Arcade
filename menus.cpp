#include <vector>
#include <ctime>     // time() for srand
#include <cstdlib>   // srand
#include "utils.h"
#include "common.h"
#include "leaderboard.h"   // showLeaderboard (Afnan, LB-2)
#include "admin.h"         // adminLogin (Afnan, ADM-1)

void showSplash()
{
    clearScreen();

    cout << "\n";
    cout << "  ##################################################\n";
    cout << "  #                                                #\n";
    cout << "  #             H E A D   2   H E A D              #\n";
    cout << "  #                                                #\n";
    cout << "  #          C O N S O L E    A R C A D E          #\n";
    cout << "  #                                                #\n";
    cout << "  ##################################################\n";
    cout << "  #                                                #\n";
    cout << "  #     6 games   |   2 players   |   1 keyboard   #\n";
    cout << "  #                                                #\n";
    cout << "  ##################################################\n";
    cout << "\n";
    cout << "             >>  Press Enter to start  <<\n\n";

    pauseScreen("");   // the banner already says Press Enter
}

void startUp(vector<Player>& players, vector<Match>& matches) {
    srand(time(0));
    // players = loadPlayers();                 // put the saved players into runApp's list
    // matches = loadMatches();                 // the same for the saved matches

    // players.reserve(players.size() + 100);   // room to grow (see below)
}

// The main menu: the hub every part of the app is reached from.
// Loops until the user picks Exit, then returns so runApp and main can finish.
// players, matches are references: the menu works on the app's real lists, not copies.
void mainMenu(vector<Player>& players, vector<Match>& matches) {
    while (true) {
        clearScreen();
        printHeader("HEAD2HEAD");
        cout << "  1. Start Session (2 players)\n";
        cout << "  2. Leaderboard\n";
        cout << "  3. Admin Login\n";
        cout << "  4. Exit\n\n";

        int choice = readInt("Choose: ", 1, 4);

        switch (choice) {
            case 1:
                // startSession(players, matches);                   // WAITING: Yousuf, APP-3
                cout << "Start Session coming soon\n";               // TEMPORARY
                pauseScreen();                                       // TEMPORARY
                break;

            case 2:
                clearScreen();
                showLeaderboard(players);
                pauseScreen();
                break;

            case 3:
                clearScreen();
                if (adminLogin(3)) {
                    // adminPanel(players, matches);                 // WAITING: Afnan, ADM-8
                    cout << "Admin panel coming soon\n";             // TEMPORARY
                }
                pauseScreen();
                break;

            case 4:
                return;   // leaves the menu: runApp and then main finish
        }
    }
}

// Runs the whole app: main() only calls this.
// The two lists live here for the whole run and are passed on by reference.
void runApp() {
    vector<Player> players;
    vector<Match> matches;

    startUp(players, matches);
    showSplash();
    mainMenu(players, matches);   // runs until Exit
}
