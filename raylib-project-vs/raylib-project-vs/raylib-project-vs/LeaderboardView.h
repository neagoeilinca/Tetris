#pragma once

#include <string>
#include <utility>
#include <vector>

#include "ILeaderboardService.h"

class LeaderboardView
{
private:
    ILeaderboardService& leaderboardService;
    std::vector<std::pair<std::string, int>> leaderboard;

    void loadLeaderboard();

public:
    explicit LeaderboardView(ILeaderboardService& service);

    void refresh();
    void draw() const;
};