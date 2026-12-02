#pragma once

#include "IAuthenticationService.h"
#include "Player.h"
#include <memory>
#include <string>

class LoginView
{
private:
    IAuthenticationService& authService;
    std::string username;
    std::string password;
    std::string errorMessage;
    int inputStep = 0;
    bool loginSubmitted = false;

public:
    explicit LoginView(IAuthenticationService& auth);

    void reset();
    void handleInput();
    std::shared_ptr<Player> attemptLogin();
    void draw() const;
};