#pragma once

#include <memory>

// Forward declaration
class Player;

// Part of the Game Logic API
class IPlayerRepository
{
public:
    virtual ~IPlayerRepository() = default;

    virtual void save(std::shared_ptr<Player> player) = 0;
};