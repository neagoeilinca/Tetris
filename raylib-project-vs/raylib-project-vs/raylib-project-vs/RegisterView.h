#pragma once

#include "IAuthenticationService.h"
#include <memory>
#include <string>

class RegisterView
{
private:
    std::string username;
    std::string password;
    std::string confirmPassword;
    std::string errorMessage;
    std::string successMessage;
    int inputStep = 0;  // 0 = username, 1 = password, 2 = confirm
    IAuthenticationService& authService;

public:
    explicit RegisterView(IAuthenticationService& auth);

    void reset();
    void handleInput();
    void attemptRegister();
    void draw() const;
};