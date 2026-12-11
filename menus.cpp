#include <vector>
#include <ctime>     // time() for srand
#include <cstdlib>   // srand
#include "utils.h"
#include "common.h"
#include "leaderboard.h"   // showLeaderboard (Afnan, LB-2)
#include "admin.h"         // adminLogin (Afnan, ADM-1)
#include "games/games.h"   // playTicTacToe, playNim, playReactionDuel

// The games shown in the game menu. To add a game later: raise NUMBER_OF_GAMES,
// add its name and rules below, then a line in gameMenu and a case in playGame.
const int NUMBER_OF_GAMES = 3;

// Game names and rules, one per game. The game number (1-3) is the index,
// so index 0 is left empty so no need of (i-1).
const string GAME_NAMES[NUMBER_OF_GAMES + 1] = {"", GAME_TIC_TAC_TOE, GAME_NIM, GAME_REACTION_DUEL};

const string RULES[NUMBER_OF_GAMES + 1] = {
    "",

    // 1. Tic-Tac-Toe
    "A coin toss decides who plays X and goes first.\n"
    "Take turns choosing a free cell (1-9).\n"
    "Three in a row (across, down or diagonal) wins.\n"
    "A full board with no line is a draw.\n",

    // 2. Nim
    "21 sticks. On your turn take 1, 2 or 3.\n"
    "Whoever takes the LAST stick loses.\n",

    // 3. Reaction Duel
    "Player 1 keys: Q W E A S D      Player 2 keys: U I O J K L\n"
    "Wait for GO, then type your combo as fast as you can.\n"
    "A wrong key sends you back to the start of your combo.\n"
    "Pressing before GO gives the round to the other player.\n"
    "First to win 3 rounds wins the match.\n"
};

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
    cout << "  #     3 games   |   2 players   |   1 keyboard   #\n";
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

// Shows the list of games and returns the choice: 1-3 = a game, 0 = Back
int gameMenu() {
    clearScreen();
    printHeader("CHOOSE A GAME");

    cout << "  1. Tic-Tac-Toe\n";
    cout << "  2. Nim\n";
    cout << "  3. Reaction Duel\n";
    cout << "  0. Back\n\n";

    return readInt("Choose: ", 0, NUMBER_OF_GAMES);
}

// Returns the name of game number 1-3 (the name saved in matches.txt)
string gameName(int game) {
    return GAME_NAMES[game];
}

// Clears the screen and shows the rules card of one game, then waits for Enter
void showRules(int game) {
    clearScreen();
    printHeader(gameName(game));
    cout << RULES[game] << "\n";
    pauseScreen("Press Enter to start...");
}

// Starts game number 1-3 and returns its result: 1 = p1 won, 2 = p2 won, 0 = draw.
// Every game returns the same three values, so the rest of the app treats every game the same way.
int playGame(int game, const string& p1, const string& p2) {
    switch (game) {
        case 1:
            return playTicTacToe(p1, p2);
        case 2:
            return playNim(p1, p2);
        case 3:
            return playReactionDuel(p1, p2);
        default:
            // Never reached: gameMenu only allows 1 to NUMBER_OF_GAMES, and 0 (Back) never calls playGame.
            // It is here because an int function must return a value on every path.
            return 0;
    }
}

// The main menu: the main function from which every part of the app is reached.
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
