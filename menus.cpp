#include <vector>
#include <ctime>     // time() for srand
#include <cstdlib>   // srand
#include "utils.h"
#include "common.h"
#include "accounts.h"      // loadPlayers (Yousuf, ACC-1)
#include "history.h"       // loadMatches (Yousuf, HIS-1)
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

// Prepares the app once at the start: randomness and all saved data.
// players, matches are references: they fill runApp's real lists, not copies.
void startUp(vector<Player>& players, vector<Match>& matches) {
    srand(time(0));                          // once per run, so random numbers differ each run

    players = loadPlayers();                 // put the saved players into runApp's list
    matches = loadMatches();                 // the same for the saved matches

    // Room to grow: if the list never has to move in memory when players are added,
    // the pointers to the signed-in players (Player*) stay valid
    players.reserve(players.size() + 100);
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

// The screen shown after every game: who won, then what to do next.
// It does not clear the screen first, so the game's last picture (e.g. the final board) stays visible.
// p1, p2 are pointers: the addresses of the two players (p1->name reaches the name).
// Returns the choice: 1 = Rematch, 2 = Another Game, 3 = Back.
int resultScreen(int game, int result, Player* p1, Player* p2,
                 vector<Player>& players, vector<Match>& matches) {
    // Save the result first (points + match). *p1 = the player that p1 points to.
    recordResult(*p1, *p2, gameName(game), result, players, matches);

    cout << "\n";
    printHeader("RESULT");
    cout << "  " << gameName(game) << ": ";

    if (result == 1)      cout << p1->name << " wins!\n";
    else if (result == 2) cout << p2->name << " wins!\n";
    else                  cout << "It's a draw!\n";

    // recordResult saves nothing when a guest played, so say so;
    // otherwise show the rivalry, which now includes this match
    if (p1->isGuest || p2->isGuest) {
        cout << "  Guest match - not saved\n";
    } else {
        H2HStats s = computeHeadToHead(matches, p1->name, p2->name);
        cout << "  " << rivalryLine(s, p1->name, p2->name) << "\n";
    }

    cout << "\n  1. Rematch   2. Another Game   3. Back\n\n";
    return readInt("Choose: ", 1, 3);
}

// Choose a game -> rules -> play -> result, again and again until the players choose Back.
// Used by Quick Play now and by the lobby (APP-4) later, so the loop is written only once.
void gameLoop(Player* p1, Player* p2, vector<Player>& players, vector<Match>& matches) {
    int g = gameMenu();

    // g == 0 means Back, so playGame is only ever called with a real game number
    while (g != 0) {
        showRules(g);
        int r = playGame(g, p1->name, p2->name);
        int next = resultScreen(g, r, p1, p2, players, matches);

        if (next == 2) g = gameMenu();   // Another Game: choose again (0 ends the loop)
        else if (next == 3) break;       // Back
        // next == 1: Rematch, g stays the same so the same game starts again
    }
}

// The lobby: the home screen while two players are signed in.
// Shows both names and their rivalry, and loops until End Session.
// p1, p2 are pointers to the two players; *p1 is the player itself (needed where a function wants Player&).
void lobby(Player* p1, Player* p2, vector<Player>& players, vector<Match>& matches) {
    while (true) {
        clearScreen();
        printHeader("LOBBY");
        cout << "  " << p1->name << "  vs  " << p2->name << "\n";

        // Rivalry line only for two real players (guest matches are never saved).
        // Worked out again each time round, so it includes the games just played.
        if (!p1->isGuest && !p2->isGuest) {
            H2HStats s = computeHeadToHead(matches, p1->name, p2->name);
            cout << "  " << rivalryLine(s, p1->name, p2->name) << "\n";
        }

        cout << "\n  1. Play a Game\n";
        cout << "  2. Head-to-Head\n";
        cout << "  3. " << p1->name << "'s Profile\n";
        cout << "  4. " << p2->name << "'s Profile\n";
        cout << "  5. End Session\n\n";

        int choice = readInt("Choose: ", 1, 5);

        switch (choice) {
            case 1:
                gameLoop(p1, p2, players, matches);
                break;

            case 2:
                clearScreen();
                // A head-to-head needs two real players
                if (p1->isGuest || p2->isGuest) {
                    cout << "Not available for guests\n";
                } else {
                    H2HStats s = computeHeadToHead(matches, p1->name, p2->name);
                    showHeadToHead(s, p1->name, p2->name);
                }
                pauseScreen();
                break;

            case 3:
                clearScreen();
                // A profile only needs that one player to be real
                if (p1->isGuest) cout << "Not available for guests\n";
                else {
                    ProfileStats s = computeProfile(*p1, matches);
                    showProfile(*p1, s);
                }
                pauseScreen();
                break;

            case 4:
                clearScreen();
                if (p2->isGuest) cout << "Not available for guests\n";
                else {
                    ProfileStats s = computeProfile(*p2, matches);
                    showProfile(*p2, s);
                }
                pauseScreen();
                break;

            case 5:
                return;   // End Session: back to startSession, then the main menu
        }
    }
}

// Starts a session: Player 1 signs in, then Player 2, then both go to the lobby.
// Choosing Back at either sign-in returns to the main menu.
void startSession(vector<Player>& players, vector<Match>& matches) {
    // A place for each player to live if they choose to play as a guest
    Player guest1, guest2;

    // Player* p1 = signInScreen(players, 1, nullptr, guest1);   // WAITING: Orainub, ACC-7
    // if (p1 == nullptr) return;                                 // WAITING: Orainub, ACC-7
    // Player* p2 = signInScreen(players, 2, p1, guest2);        // WAITING: Orainub, ACC-7
    // if (p2 == nullptr) return;                                 // WAITING: Orainub, ACC-7
    guest1.name = "Player1";  guest1.isGuest = true;             // TEMPORARY
    guest2.name = "Player2";  guest2.isGuest = true;             // TEMPORARY
    Player* p1 = &guest1;                                        // TEMPORARY
    Player* p2 = &guest2;                                        // TEMPORARY

    lobby(p1, p2, players, matches);
}

// The main menu:the main function from which every part of the app is reached.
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
                startSession(players, matches);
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
