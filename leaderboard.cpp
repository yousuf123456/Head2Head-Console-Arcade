#include "leaderboard.h"
#include <algorithm>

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
