#pragma once

#include <memory>
#include <string>

class Player;

// Part of Game Logic API
class IAuthenticationService
{
public:
    virtual ~IAuthenticationService() = default;

    virtual std::shared_ptr<Player> login(const std::string& name, const std::string& password) = 0;
    virtual bool registerPlayer(const std::string& name, const std::string& password) = 0;
};