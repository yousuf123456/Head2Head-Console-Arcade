#include <vector>
#include <ctime>     // time() for srand
#include <cstdlib>   // srand
#include "utils.h"
#include "common.h"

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

    pauseScreen();
}

void startUp(vector<Player>& players, vector<Match>& matches) {
    srand(time(0));
    // players = loadPlayers();                 // put the saved players into runApp's list
    // matches = loadMatches();                 // the same for the saved matches

    // players.reserve(players.size() + 100);   // room to grow (see below)
}

void runApp() {
    vector<Player> players;
    vector<Match> matches;

    startUp(players, matches);
    showSplash();
}

void mainMenu(vector<Player>& players, vector<Match>& matches){
    
};