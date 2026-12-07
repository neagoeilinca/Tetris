#include "GameTestFixture.h"
#include "IAuthenticationService.h"
#include "ILeaderboardService.h"
#include "IPlayerRepository.h"
#include "PlayerManager.h"

#include <cstdio>
#include <memory>
#include <random>
#include <string>
#include <vector>



class IntegrationTest : public GameTest
{
protected:
    const std::string playersFile = "test_integration_players.json";
    std::shared_ptr<Player> currentPlayer;

    void SetUp() override
    {
        std::remove(playersFile.c_str());
    }

    void TearDown() override
    {
        std::remove(playersFile.c_str());
    }

    
    void loginAndStartGame(PlayerManager& manager,
        const std::string& name,
        const std::vector<EPieceType>& pieces)
    {
        currentPlayer = manager.login(name, "pass");
        ASSERT_TRUE(currentPlayer != nullptr);

        createGameWithPlayerAndPieces(currentPlayer, pieces);
        game->startNewGame();
    }

    
    void playFourLineClear()
    {
        for (int column = 0; column < 10; column++)
        {
            dropVerticalIPieceInColumn(column);
        }
    }
};

TEST_F(IntegrationTest, RegisteredPlayerPlaysAndTheHighScoreSurvivesARestart)
{
    {
        PlayerManager manager(playersFile);
        ASSERT_TRUE(manager.registerPlayer("Ana", "pass"));

        loginAndStartGame(manager, "Ana", { I, I, O });
        clearBottomRow();
        ASSERT_EQ(100, game->getScore());

        manager.save(currentPlayer);
    }

    
    PlayerManager restartedManager(playersFile);
    std::shared_ptr<Player> player = restartedManager.login("Ana", "pass");

    ASSERT_TRUE(player != nullptr);
    EXPECT_EQ(100, player->getHighScore());
}

TEST_F(IntegrationTest, LeaderboardRanksPlayersByTheirBestGame)
{
    PlayerManager manager(playersFile);
    ASSERT_TRUE(manager.registerPlayer("Ana", "pass"));
    ASSERT_TRUE(manager.registerPlayer("Bob", "pass"));
    ASSERT_TRUE(manager.registerPlayer("Cara", "pass"));

    
    loginAndStartGame(manager, "Ana", { I, I, O });
    clearBottomRow();
    manager.save(currentPlayer);

    
    loginAndStartGame(manager, "Bob", { I });
    playFourLineClear();
    manager.save(currentPlayer);

    

    auto top = manager.getTopPlayers(10);

    ASSERT_EQ(3u, top.size());
    EXPECT_EQ("Bob", top[0].first);
    EXPECT_EQ(800, top[0].second);
    EXPECT_EQ("Ana", top[1].first);
    EXPECT_EQ(100, top[1].second);
    EXPECT_EQ("Cara", top[2].first);
    EXPECT_EQ(0, top[2].second);
}

TEST_F(IntegrationTest, AWorseGameDoesNotLowerTheSavedHighScore)
{
    {
        PlayerManager manager(playersFile);
        ASSERT_TRUE(manager.registerPlayer("Bob", "pass"));

        
        loginAndStartGame(manager, "Bob", { I });
        playFourLineClear();
        manager.save(currentPlayer);

        
        loginAndStartGame(manager, "Bob", { I, I, O });
        clearBottomRow();
        ASSERT_EQ(100, game->getScore());
        manager.save(currentPlayer);
    }

    PlayerManager restartedManager(playersFile);
    std::shared_ptr<Player> player = restartedManager.login("Bob", "pass");

    ASSERT_TRUE(player != nullptr);
    EXPECT_EQ(800, player->getHighScore());
}

TEST_F(IntegrationTest, UiFlow_RegisterLoginPlaySaveAndShowLeaderboard_UsingOnlyInterfaces)
{
    PlayerManager manager(playersFile);

    
    IAuthenticationService& authentication = manager;
    IPlayerRepository& repository = manager;
    ILeaderboardService& leaderboard = manager;

    
    ASSERT_TRUE(authentication.registerPlayer("Ana", "pass"));
    EXPECT_FALSE(authentication.registerPlayer("Ana", "pass"));

    
    EXPECT_TRUE(authentication.login("Ana", "wrong") == nullptr);
    currentPlayer = authentication.login("Ana", "pass");
    ASSERT_TRUE(currentPlayer != nullptr);

    
    createGameWithPlayerAndPieces(currentPlayer, { I, I, O });
    game->startNewGame();
    clearBottomRow();
    ASSERT_EQ(100, game->getScore());

    
    auto beforeSave = leaderboard.getTopPlayers(10);
    ASSERT_EQ(1u, beforeSave.size());
    EXPECT_EQ(0, beforeSave[0].second);

    repository.save(currentPlayer);

    
    auto afterSave = leaderboard.getTopPlayers(10);
    ASSERT_EQ(1u, afterSave.size());
    EXPECT_EQ("Ana", afterSave[0].first);
    EXPECT_EQ(100, afterSave[0].second);
}



namespace
{
    
    class RecordingListener : public IGameListener
    {
    public:
        int lastScore = 0;
        EGameStatus lastStatus = NOT_STARTED;

        void onGameStatusChanged(EGameStatus status) override { lastStatus = status; }
        void onBoardChanged() override {}
        void onScoreChanged(int score) override { lastScore = score; }
    };

    int countFilledCells(const Game& game)
    {
        int count = 0;

        for (int row = 0; row < game.getRowCount(); row++)
        {
            for (int column = 0; column < game.getColumnCount(); column++)
            {
                if (game.getCellType(row, column) != EMPTY)
                {
                    count++;
                }
            }
        }

        return count;
    }

    ::testing::AssertionResult isConsistent(const Game& game,
        const RecordingListener& listener,
        int previousScore)
    {
        if (listener.lastScore != game.getScore())
        {
            return ::testing::AssertionFailure()
                << "observer has score " << listener.lastScore
                << " but game has " << game.getScore();
        }

        if (listener.lastStatus != game.getStatus())
        {
            return ::testing::AssertionFailure()
                << "observer has status " << listener.lastStatus
                << " but game has " << game.getStatus();
        }

        if (game.getScore() < previousScore)
        {
            return ::testing::AssertionFailure()
                << "score decreased from " << previousScore << " to " << game.getScore();
        }

        
        if (game.getScore() % 100 != 0)
        {
            return ::testing::AssertionFailure() << "invalid score " << game.getScore();
        }

        if (game.getStatus() == RUNNING)
        {
            
            const int filled = countFilledCells(game);

            if (filled < 4 || (filled - 4) % 2 != 0)
            {
                return ::testing::AssertionFailure()
                    << "unexpected number of filled cells: " << filled;
            }
        }

        return ::testing::AssertionSuccess();
    }
}

TEST(RandomSessionTests, ManyRandomCommands_KeepTheGameConsistent)
{
    Game game(nullptr, nullptr); 
    RecordingListener listener;
    game.registerObserver(&listener);
    game.startNewGame();

    std::mt19937 commandGenerator(12345); 
    std::uniform_int_distribution<int> commandChoice(0, 6);

    int previousScore = 0;
    int finishedGames = 0;

    for (int step = 0; step < 20000; step++)
    {
        switch (commandChoice(commandGenerator))
        {
        case 0: game.move(LEFT); break;
        case 1: game.move(RIGHT); break;
        case 2: game.move(DOWN); break;
        case 3: game.rotate(); break;
        case 4: game.hardDrop(); break;
        case 5: game.tick(); break;
        case 6: game.pauseGame(); break;
        }

        ASSERT_TRUE(isConsistent(game, listener, previousScore)) << "step=" << step;
        previousScore = game.getScore();

        if (game.getStatus() == GAME_OVER)
        {
            finishedGames++;
            game.startNewGame();
            previousScore = 0;

            ASSERT_TRUE(isConsistent(game, listener, previousScore)) << "step=" << step;
        }
    }

    
    EXPECT_GT(finishedGames, 0);
}