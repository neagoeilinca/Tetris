#pragma once

#include <vector>
#include <string>

class ILeaderboardService
{
public:
    virtual ~ILeaderboardService() = default;

    // Returns top N players as pairs of (name, highScore)
    virtual std::vector<std::pair<std::string, int>> getTopPlayers(int count) = 0;
};