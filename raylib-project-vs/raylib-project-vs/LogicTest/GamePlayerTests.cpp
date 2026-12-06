#include "GameTestFixture.h"

#include <memory>

class GamePlayerTest : public GameTest
{
protected:
    std::shared_ptr<Player> player = std::make_shared<Player>("Ana", "secret");
};

TEST_F(GamePlayerTest, GameWithoutPlayer_HasNoPlayer)
{
    createGameWithPieces({ I });

    EXPECT_TRUE(game->getPlayer() == nullptr);
}

TEST_F(GamePlayerTest, GameWithPlayer_ExposesThatPlayer)
{
    createGameWithPlayerAndPieces(player, { I });

    EXPECT_EQ(player.get(), game->getPlayer());
    EXPECT_EQ("Ana", game->getPlayer()->getName());
}

TEST_F(GamePlayerTest, LockingAPieceWithoutClearingALine_KeepsHighScoreAtZero)
{
    createGameWithPlayerAndPieces(player, { I });
    game->startNewGame();

    game->hardDrop();

    EXPECT_EQ(0, player->getHighScore());
}

TEST_F(GamePlayerTest, ClearingALine_UpdatesTheHighScore)
{
    createGameWithPlayerAndPieces(player, { I, I, O });
    game->startNewGame();

    clearBottomRow();

    EXPECT_EQ(100, game->getScore());
    EXPECT_EQ(100, player->getHighScore());
}

TEST_F(GamePlayerTest, ClearingFourLines_UpdatesTheHighScoreToEightHundred)
{
    createGameWithPlayerAndPieces(player, { I });
    game->startNewGame();

    for (int column = 0; column < 10; column++)
    {
        dropVerticalIPieceInColumn(column);
    }

    EXPECT_EQ(800, player->getHighScore());
}

TEST_F(GamePlayerTest, HighScore_FollowsTheScoreAcrossMultipleClears)
{
    createGameWithPlayerAndPieces(player, { I, I, O });
    game->startNewGame();

    clearBottomRow();
    ASSERT_EQ(100, player->getHighScore());

    moveHorizontallyThenHardDrop(-3);
    moveHorizontallyThenHardDrop(1);

    EXPECT_EQ(200, game->getScore());
    EXPECT_EQ(200, player->getHighScore());
}

TEST_F(GamePlayerTest, ScoreLowerThanTheHighScore_DoesNotOverwriteIt)
{
    player->setHighScore(5000);
    createGameWithPlayerAndPieces(player, { I, I, O });
    game->startNewGame();

    clearBottomRow();

    EXPECT_EQ(100, game->getScore());
    EXPECT_EQ(5000, player->getHighScore());
}

TEST_F(GamePlayerTest, NewGame_ResetsTheScoreButKeepsTheHighScore)
{
    createGameWithPlayerAndPieces(player, { I, I, O });
    game->startNewGame();
    clearBottomRow();
    ASSERT_EQ(100, player->getHighScore());

    game->startNewGame();

    EXPECT_EQ(0, game->getScore());
    EXPECT_EQ(100, player->getHighScore());
}

TEST_F(GamePlayerTest, GameWithPlayerOnly_UsesRandomPieces)
{
    game = std::make_unique<Game>(player, nullptr); // fara generator explicit

    game->startNewGame();

    EXPECT_EQ(RUNNING, game->getStatus());
    EXPECT_EQ(4, countFilledCells());
}

TEST_F(GamePlayerTest, NullGenerator_FallsBackToRandomPieces)
{
    game = std::make_unique<Game>(nullptr, std::unique_ptr<IPieceTypeGenerator>());

    game->startNewGame();

    EXPECT_EQ(RUNNING, game->getStatus());
    EXPECT_EQ(4, countFilledCells());
}