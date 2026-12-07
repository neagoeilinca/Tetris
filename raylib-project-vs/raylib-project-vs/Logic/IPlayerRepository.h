#pragma once

#include <memory>


class Player;


class IPlayerRepository
{
public:
    virtual ~IPlayerRepository() = default;

    virtual void save(std::shared_ptr<Player> player) = 0;
};