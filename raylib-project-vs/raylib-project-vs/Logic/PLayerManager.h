#pragma once
#include "Player.h"
#include "ILeaderboardService.h"
#include "IPlayerRepository.h"
#include "IAuthenticationService.h"

#include <vector>
#include <string>
#include <map>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class PlayerManager : public ILeaderboardService,
    public IPlayerRepository,
    public IAuthenticationService
{
private:
    std::string playersFilePath;
    std::map<std::string, json> players;

    void loadAllPlayers();
    void saveAllPlayers();

public:
    explicit PlayerManager(const std::string& filename);

    // IAuthenticationService
    std::shared_ptr<Player> login(const std::string& name, const std::string& password) override;
    bool registerPlayer(const std::string& name, const std::string& password) override;

    // IPlayerRepository
    void save(std::shared_ptr<Player> player) override;

    // ILeaderboardService
    std::vector<std::pair<std::string, int>> getTopPlayers(int count) override;
};