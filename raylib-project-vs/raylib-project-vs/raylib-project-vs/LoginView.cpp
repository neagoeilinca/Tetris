#include "raylib.h"
#include "LoginView.h"
#include "UIConstants.h"

LoginView::LoginView(IAuthenticationService& auth)
    : authService(auth)
{
}

void LoginView::reset()
{
    username.clear();
    password.clear();
    errorMessage.clear();
    inputStep = 0;
    loginSubmitted = false;
}

void LoginView::handleInput()
{
    int key = GetCharPressed();
    while (key > 0)
    {
        if ((key >= 32) && (key <= 125))
        {
            if (inputStep == 0)
                username += static_cast<char>(key);
            else if (inputStep == 1)
                password += static_cast<char>(key);
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (inputStep == 0 && !username.empty())
            username.pop_back();
        else if (inputStep == 1 && !password.empty())
            password.pop_back();
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (inputStep == 0)
        {
            inputStep = 1;
        }
        else if (inputStep == 1)
        {
            loginSubmitted = true; // Abia acum permitem attemptLogin() să ruleze
        }
    }
}

std::shared_ptr<Player> LoginView::attemptLogin()
{
    if (!loginSubmitted)
    {
        return nullptr;
    }
    loginSubmitted = false;


    if (username.empty() || password.empty())
    {
        errorMessage = "Please enter username and password!";
        inputStep = 0;
        return nullptr;
    }

    auto player = authService.login(username, password);
    if (!player)
    {
        errorMessage = "Invalid username or password!";
        password.clear();
        inputStep = 0;
        return nullptr;
    }

    return player;
}
void LoginView::draw() const
{
    BeginDrawing();
    ClearBackground(Color{ 20, 20, 30, 255 });

    int centerX = SCREEN_WIDTH / 2;
    int centerY = SCREEN_HEIGHT / 2;

    DrawText("LOGIN", centerX - 65, centerY - 120, 40, RAYWHITE);

    // Username input
    DrawText("Username:", centerX - 150, centerY - 60, 20, LIGHTGRAY);
    Color usernameBoxColor = inputStep == 0 ? Color{ 100, 100, 150, 255 } : Color{ 50, 50, 70, 255 };
    DrawRectangle(centerX - 150, centerY - 30, 300, 40, usernameBoxColor);
    DrawRectangleLines(centerX - 150, centerY - 30, 300, 40, RAYWHITE);
    DrawText(username.c_str(), centerX - 140, centerY - 22, 20, YELLOW);
    if (inputStep == 0 && static_cast<int>(GetTime() * 2) % 2 == 0)
    {
        DrawText("_", centerX - 140 + MeasureText(username.c_str(), 20), centerY - 22, 20, YELLOW);
    }

    // Password input
    DrawText("Password:", centerX - 150, centerY + 20, 20, LIGHTGRAY);
    Color passwordBoxColor = inputStep == 1 ? Color{ 100, 100, 150, 255 } : Color{ 50, 50, 70, 255 };
    DrawRectangle(centerX - 150, centerY + 50, 300, 40, passwordBoxColor);
    DrawRectangleLines(centerX - 150, centerY + 50, 300, 40, RAYWHITE);
    std::string maskedPassword(password.length(), '*');
    DrawText(maskedPassword.c_str(), centerX - 140, centerY + 58, 20, YELLOW);
    if (inputStep == 1 && static_cast<int>(GetTime() * 2) % 2 == 0)
    {
        DrawText("_", centerX - 140 + MeasureText(maskedPassword.c_str(), 20), centerY + 58, 20, YELLOW);
    }

    // Error message
    if (!errorMessage.empty())
    {
        DrawText(errorMessage.c_str(), centerX - 150, centerY + 115, 20, RED);
    }

    DrawText("Press ENTER to continue | Press ESC to go back", centerX - 220, centerY + 170, 18, LIGHTGRAY);

    EndDrawing();
}