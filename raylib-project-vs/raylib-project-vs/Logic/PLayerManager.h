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

   
    std::shared_ptr<Player> login(const std::string& name, const std::string& password) override;
    bool registerPlayer(const std::string& name, const std::string& password) override;

  
    void save(std::shared_ptr<Player> player) override;

    
    std::vector<std::pair<std::string, int>> getTopPlayers(int count) override;
};