// src: guess - shared Steam leaderboard controller used by the leaderboard UI
#include "source2/client_leaderboards.h"

CLeaderboardsController& LeaderboardsController() {
    static CLeaderboardsController s_Controller;
    return s_Controller;
}
