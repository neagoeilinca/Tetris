#pragma once

#include <vector>
#include <string>

class ILeaderboardService
{
public:
    virtual ~ILeaderboardService() = default;

    
    virtual std::vector<std::pair<std::string, int>> getTopPlayers(int count) = 0;
};