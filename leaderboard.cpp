#include "leaderboard.h"
#include "utils.h"
#include <algorithm>
#include <iomanip>

using namespace std;

// Purpose: Decides whether player a is ranked above player b based on the criteria: 
//    "more points first; if points are equal, more wins first"
// In: two players (const i.e cannot be altered)
// Out: true if a should be ranked above b, false otherwise
bool rankBefore( const Player& a, const Player& b){

    if (a.points != b.points)
        return (a.points > b.points);
    else 
        return (a.wins > b.wins);

}

// Purpose: Sorts a vector of players using rankBefore function based on wins and points.
// In: A copy of vector of players. Using a copy so that the real list's order, and hence it's 
//     pointers are not altered
// Out: A sorted vector of players.
vector<Player> rankPlayers(vector<Player> players){
    sort(players.begin(), players.end(), rankBefore);
    return players;
}

// Purpose: Printing a ranked leaderboard of all the players
// In: List of Players (read only)
// Out: nothing, the function only prints
void showLeaderboard(const vector<Player>& players){

    vector<Player> ranked = rankPlayers(players);

    if (ranked.size() == 0) {
        cout << "No players yet" << endl;
        return;
    }
    printHeader("LEADERBOARD", 40);

    cout << left << setw(4) << "#" << setw(12) << "Name" << setw(5) << "Pts" << setw(6) << "Plyd" 
    << setw(4) << "W" << setw(4) << "D" << setw(4) << "L" << "Win%" << endl;

    for (int i = 0; i < ranked.size(); i++){
        int played = ranked[i].wins + ranked[i].losses + ranked[i].draws;

        cout << left << setw(4) << i + 1 << setw(12) << ranked[i].name << setw(5) << ranked[i].points
        << setw(6) << played << setw(4) << ranked[i].wins << setw(4) << ranked[i].draws 
        << setw(4) << ranked[i].losses << (played == 0 ? 0 : ranked[i].wins * 100 / played) << endl;
    }

}