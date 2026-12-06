#include "raylib.h"

#include "Game.h"
#include "PlayerManager.h"
#include "EAppState.h"

#include "UIConstants.h"
#include "StartPage.h"
#include "LoginView.h"
#include "RegisterView.h"
#include "LeaderboardView.h"
#include "TetrisView.h"

#include <memory>

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Tetris");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    PlayerManager playerManager("players.json");

    EAppState appState = EAppState::START_PAGE;
    EAppState leaderboardReturnState = EAppState::START_PAGE;  // NOU: ecranul la care ne intoarcem din clasament
    std::shared_ptr<Player> currentPlayer;
    std::unique_ptr<Game> game;
    std::unique_ptr<TetrisView> view;
    bool scoreSaved = false;

    StartPage startPage;
    LoginView loginView(playerManager);
    RegisterView registerView(playerManager);
    LeaderboardView leaderboardView(playerManager);

    while (!WindowShouldClose() && appState != EAppState::QUIT)
    {
        if (appState == EAppState::START_PAGE)
        {
            startPage.handleInput();

            if (IsKeyPressed(KEY_ENTER))
            {
                if (startPage.getSelectedOption() == 0)
                {
                    appState = EAppState::LOGIN;
                    loginView.reset();
                }
                else if (startPage.getSelectedOption() == 1)
                {
                    appState = EAppState::REGISTER;
                    registerView.reset();
                }
                else if (startPage.getSelectedOption() == 2)   // NOU
                {
                    leaderboardView.refresh();
                    leaderboardReturnState = EAppState::START_PAGE;
                    appState = EAppState::LEADERBOARD;
                }
            }

            if (IsKeyPressed(KEY_ESCAPE))
            {
                appState = EAppState::QUIT;
            }

            startPage.draw();
        }
        else if (appState == EAppState::LOGIN)
        {
            loginView.handleInput();
            currentPlayer = loginView.attemptLogin();

            if (currentPlayer)
            {
                game = std::make_unique<Game>(currentPlayer, nullptr);
                view = std::make_unique<TetrisView>(*game);
                game->startNewGame();
                scoreSaved = false;
                appState = EAppState::GAME;
            }

            if (IsKeyPressed(KEY_ESCAPE))
            {
                appState = EAppState::START_PAGE;
            }

            loginView.draw();
        }
        else if (appState == EAppState::REGISTER)
        {
            registerView.handleInput();

            if (IsKeyPressed(KEY_ESCAPE))
            {
                appState = EAppState::START_PAGE;
            }

            registerView.draw();
        }
        else if (appState == EAppState::LEADERBOARD)
        {
            if (IsKeyPressed(KEY_ESCAPE))
            {
                appState = leaderboardReturnState;   // MODIFICAT: nu mai merge mereu in GAME
            }

            leaderboardView.draw();
        }
        else if (appState == EAppState::GAME)
        {
            view->handleInput();
            view->update(GetFrameTime());
            view->draw();

            if (view->getStatus() == EGameStatus::GAME_OVER)
            {
                if (!scoreSaved)
                {
                    playerManager.save(currentPlayer);
                    scoreSaved = true;
                }
            }
            else
            {
                scoreSaved = false;
            }

            if (IsKeyPressed(KEY_L))
            {
                leaderboardView.refresh();
                leaderboardReturnState = EAppState::GAME;   // NOU
                appState = EAppState::LEADERBOARD;
            }

            if (IsKeyPressed(KEY_ESCAPE))
            {
                playerManager.save(currentPlayer);
                appState = EAppState::START_PAGE;
                view.reset();
                game.reset();
                currentPlayer.reset();
                scoreSaved = false;
            }
        }
    }

    if (currentPlayer)
    {
        playerManager.save(currentPlayer);
    }

    CloseWindow();
    return 0;
}