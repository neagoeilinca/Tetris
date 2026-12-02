#include "raylib.h"
#include "RegisterView.h"
#include "UIConstants.h"

RegisterView::RegisterView(IAuthenticationService& auth)
    : authService(auth)
{
}

void RegisterView::reset()
{
    username.clear();
    password.clear();
    confirmPassword.clear();
    errorMessage.clear();
    successMessage.clear();
    inputStep = 0;
}

void RegisterView::handleInput()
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
            else if (inputStep == 2)
                confirmPassword += static_cast<char>(key);
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (inputStep == 0 && !username.empty())
            username.pop_back();
        else if (inputStep == 1 && !password.empty())
            password.pop_back();
        else if (inputStep == 2 && !confirmPassword.empty())
            confirmPassword.pop_back();
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (inputStep < 2)
            inputStep++;
        else
            attemptRegister();
    }
}

void RegisterView::attemptRegister()
{
    errorMessage.clear();
    successMessage.clear();

    if (username.empty() || password.empty())
    {
        errorMessage = "Username and password cannot be empty!";
        inputStep = 0;
        return;
    }

    if (password != confirmPassword)
    {
        errorMessage = "Passwords do not match!";
        password.clear();
        confirmPassword.clear();
        inputStep = 1;
        return;
    }

    if (authService.registerPlayer(username, password))
    {
        username.clear();
        password.clear();
        confirmPassword.clear();
        inputStep = 0;
        successMessage = "Registration successful! Press ESC to login.";
    }
    else
    {
        errorMessage = "Username already exists!";
        username.clear();
        password.clear();
        confirmPassword.clear();
        inputStep = 0;
    }
}

void RegisterView::draw() const
{
    BeginDrawing();
    ClearBackground(Color{ 20, 20, 30, 255 });

    int centerX = SCREEN_WIDTH / 2;
    int centerY = SCREEN_HEIGHT / 2;

    DrawText("REGISTER", centerX - 90, centerY - 120, 40, RAYWHITE);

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

    // Confirm Password input
    DrawText("Confirm Password:", centerX - 150, centerY + 100, 20, LIGHTGRAY);
    Color confirmBoxColor = inputStep == 2 ? Color{ 100, 100, 150, 255 } : Color{ 50, 50, 70, 255 };
    DrawRectangle(centerX - 150, centerY + 130, 300, 40, confirmBoxColor);
    DrawRectangleLines(centerX - 150, centerY + 130, 300, 40, RAYWHITE);
    std::string maskedConfirm(confirmPassword.length(), '*');
    DrawText(maskedConfirm.c_str(), centerX - 140, centerY + 138, 20, YELLOW);
    if (inputStep == 2 && static_cast<int>(GetTime() * 2) % 2 == 0)
    {
        DrawText("_", centerX - 140 + MeasureText(maskedConfirm.c_str(), 20), centerY + 138, 20, YELLOW);
    }

    if (!errorMessage.empty())
    {
        DrawText(errorMessage.c_str(), centerX - 150, centerY + 190, 20, RED);
    }

    if (!successMessage.empty())
    {
        DrawText(successMessage.c_str(), centerX - 150, centerY + 190, 20, GREEN);
    }

    DrawText("Press ENTER to continue | Press ESC to go back", centerX - 220, centerY + 240, 18, LIGHTGRAY);

    EndDrawing();
}