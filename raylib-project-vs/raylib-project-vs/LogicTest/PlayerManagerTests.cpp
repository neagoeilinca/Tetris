#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <memory>
#include <string>

#include "IAuthenticationService.h"
#include "ILeaderboardService.h"
#include "IPlayerRepository.h"
#include "PlayerManager.h"

class PlayerManagerTest : public ::testing::Test
{
protected:
    const std::string playersFile = "test_player_manager.json";

    void SetUp() override
    {
        std::remove(playersFile.c_str());
    }

    void TearDown() override
    {
        std::remove(playersFile.c_str());
    }

    // Inregistreaza un jucator (parola "pass") si ii salveaza un scor maxim
    void registerWithHighScore(PlayerManager& manager, const std::string& name, int highScore)
    {
        ASSERT_TRUE(manager.registerPlayer(name, "pass"));

        std::shared_ptr<Player> player = manager.login(name, "pass");
        ASSERT_TRUE(player != nullptr);

        player->setHighScore(highScore);
        manager.save(player);
    }
};

// ---------------------------------------------------------------
// Inregistrare
// ---------------------------------------------------------------

TEST_F(PlayerManagerTest, NewManager_WithMissingFile_HasNoPlayers)
{
    PlayerManager manager(playersFile);

    EXPECT_TRUE(manager.getTopPlayers(10).empty());
    EXPECT_TRUE(manager.login("Ana", "secret") == nullptr);
}

TEST_F(PlayerManagerTest, RegisterPlayer_NewName_ReturnsTrue)
{
    PlayerManager manager(playersFile);

    EXPECT_TRUE(manager.registerPlayer("Ana", "secret"));
}

TEST_F(PlayerManagerTest, RegisterPlayer_ExistingName_ReturnsFalse)
{
    PlayerManager manager(playersFile);
    ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));

    EXPECT_FALSE(manager.registerPlayer("Ana", "other"));
}

TEST_F(PlayerManagerTest, RegisterPlayer_ExistingName_KeepsTheOriginalPassword)
{
    PlayerManager manager(playersFile);
    ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));

    manager.registerPlayer("Ana", "other");

    EXPECT_TRUE(manager.login("Ana", "secret") != nullptr);
    EXPECT_TRUE(manager.login("Ana", "other") == nullptr);
}

TEST_F(PlayerManagerTest, RegisterPlayer_IsPersistedInTheFile)
{
    {
        PlayerManager manager(playersFile);
        ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));
    }

    PlayerManager reloadedManager(playersFile);

    EXPECT_TRUE(reloadedManager.login("Ana", "secret") != nullptr);
}

// ---------------------------------------------------------------
// Login
// ---------------------------------------------------------------

TEST_F(PlayerManagerTest, Login_CorrectCredentials_ReturnsThePlayer)
{
    PlayerManager manager(playersFile);
    ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));

    std::shared_ptr<Player> player = manager.login("Ana", "secret");

    ASSERT_TRUE(player != nullptr);
    EXPECT_EQ("Ana", player->getName());
    EXPECT_EQ(0, player->getHighScore());
}

TEST_F(PlayerManagerTest, Login_WrongPassword_ReturnsNull)
{
    PlayerManager manager(playersFile);
    ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));

    EXPECT_TRUE(manager.login("Ana", "wrong") == nullptr);
}

TEST_F(PlayerManagerTest, Login_UnknownUser_ReturnsNull)
{
    PlayerManager manager(playersFile);
    ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));

    EXPECT_TRUE(manager.login("Bob", "secret") == nullptr);
}

TEST_F(PlayerManagerTest, Login_UserNamesAreCaseSensitive)
{
    PlayerManager manager(playersFile);
    ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));

    EXPECT_TRUE(manager.login("ana", "secret") == nullptr);
}

TEST_F(PlayerManagerTest, Login_ReturnsACopy_ChangesAreNotStoredUntilSaved)
{
    PlayerManager manager(playersFile);
    ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));

    std::shared_ptr<Player> firstLogin = manager.login("Ana", "secret");
    ASSERT_TRUE(firstLogin != nullptr);
    firstLogin->setHighScore(999); // fara save

    std::shared_ptr<Player> secondLogin = manager.login("Ana", "secret");

    ASSERT_TRUE(secondLogin != nullptr);
    EXPECT_EQ(0, secondLogin->getHighScore());
}

// ---------------------------------------------------------------
// Salvare si incarcare
// ---------------------------------------------------------------

TEST_F(PlayerManagerTest, Save_PersistsTheHighScoreInTheFile)
{
    {
        PlayerManager manager(playersFile);
        registerWithHighScore(manager, "Ana", 450);
    }

    PlayerManager reloadedManager(playersFile);
    std::shared_ptr<Player> player = reloadedManager.login("Ana", "pass");

    ASSERT_TRUE(player != nullptr);
    EXPECT_EQ(450, player->getHighScore());
}

TEST_F(PlayerManagerTest, Save_DoesNotAffectOtherPlayers)
{
    PlayerManager manager(playersFile);
    registerWithHighScore(manager, "Ana", 450);
    registerWithHighScore(manager, "Bob", 100);

    std::shared_ptr<Player> ana = manager.login("Ana", "pass");
    ana->setHighScore(700);
    manager.save(ana);

    std::shared_ptr<Player> bob = manager.login("Bob", "pass");
    ASSERT_TRUE(bob != nullptr);
    EXPECT_EQ(100, bob->getHighScore());
}

TEST_F(PlayerManagerTest, Save_KeepsThePassword)
{
    PlayerManager manager(playersFile);
    registerWithHighScore(manager, "Ana", 450);

    EXPECT_TRUE(manager.login("Ana", "pass") != nullptr);
    EXPECT_TRUE(manager.login("Ana", "wrong") == nullptr);
}

TEST_F(PlayerManagerTest, Save_NullPlayer_DoesNothing)
{
    PlayerManager manager(playersFile);
    registerWithHighScore(manager, "Ana", 450);

    manager.save(nullptr);

    EXPECT_EQ(1u, manager.getTopPlayers(10).size());
}

TEST_F(PlayerManagerTest, Constructor_LoadsPlayersFromAnExistingFile)
{
    std::ofstream file(playersFile);
    file << R"({"Ana":{"name":"Ana","password":"secret","highScore":42}})";
    file.close();

    PlayerManager manager(playersFile);
    std::shared_ptr<Player> player = manager.login("Ana", "secret");

    ASSERT_TRUE(player != nullptr);
    EXPECT_EQ(42, player->getHighScore());
}

// ---------------------------------------------------------------
// Clasament
// ---------------------------------------------------------------

TEST_F(PlayerManagerTest, GetTopPlayers_SortsByHighScoreDescending)
{
    PlayerManager manager(playersFile);
    registerWithHighScore(manager, "Ana", 300);
    registerWithHighScore(manager, "Bob", 900);
    registerWithHighScore(manager, "Cara", 600);

    auto top = manager.getTopPlayers(10);

    ASSERT_EQ(3u, top.size());
    EXPECT_EQ("Bob", top[0].first);
    EXPECT_EQ(900, top[0].second);
    EXPECT_EQ("Cara", top[1].first);
    EXPECT_EQ(600, top[1].second);
    EXPECT_EQ("Ana", top[2].first);
    EXPECT_EQ(300, top[2].second);
}

TEST_F(PlayerManagerTest, GetTopPlayers_RespectsTheRequestedCount)
{
    PlayerManager manager(playersFile);
    registerWithHighScore(manager, "Ana", 300);
    registerWithHighScore(manager, "Bob", 900);
    registerWithHighScore(manager, "Cara", 600);

    auto top = manager.getTopPlayers(2);

    ASSERT_EQ(2u, top.size());
    EXPECT_EQ("Bob", top[0].first);
    EXPECT_EQ("Cara", top[1].first);
}

TEST_F(PlayerManagerTest, GetTopPlayers_CountLargerThanPlayers_ReturnsAllPlayers)
{
    PlayerManager manager(playersFile);
    registerWithHighScore(manager, "Ana", 300);

    EXPECT_EQ(1u, manager.getTopPlayers(10).size());
}

TEST_F(PlayerManagerTest, GetTopPlayers_CountZero_ReturnsNothing)
{
    PlayerManager manager(playersFile);
    registerWithHighScore(manager, "Ana", 300);

    EXPECT_TRUE(manager.getTopPlayers(0).empty());
}

TEST_F(PlayerManagerTest, GetTopPlayers_LimitOfTen_ReturnsTheBestTen)
{
    PlayerManager manager(playersFile);
    for (int i = 0; i < 12; i++)
    {
        registerWithHighScore(manager, "player" + std::to_string(i), (i + 1) * 10);
    }

    auto top = manager.getTopPlayers(10);

    ASSERT_EQ(10u, top.size());
    EXPECT_EQ("player11", top.front().first);
    EXPECT_EQ(120, top.front().second);
    EXPECT_EQ("player2", top.back().first);
    EXPECT_EQ(30, top.back().second);
}

TEST_F(PlayerManagerTest, GetTopPlayers_NewlyRegisteredPlayerHasZeroScore)
{
    PlayerManager manager(playersFile);
    ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));

    auto top = manager.getTopPlayers(10);

    ASSERT_EQ(1u, top.size());
    EXPECT_EQ("Ana", top[0].first);
    EXPECT_EQ(0, top[0].second);
}

// ---------------------------------------------------------------
// PlayerManager folosit prin interfetele din API (cum face UI-ul)
// ---------------------------------------------------------------

TEST_F(PlayerManagerTest, AsAuthenticationService_RegistersAndLogsInPlayers)
{
    PlayerManager manager(playersFile);
    IAuthenticationService& authentication = manager;

    EXPECT_TRUE(authentication.registerPlayer("Ana", "secret"));
    EXPECT_FALSE(authentication.registerPlayer("Ana", "secret"));

    std::shared_ptr<Player> player = authentication.login("Ana", "secret");
    ASSERT_TRUE(player != nullptr);
    EXPECT_EQ("Ana", player->getName());

    EXPECT_TRUE(authentication.login("Ana", "wrong") == nullptr);
    EXPECT_TRUE(authentication.login("Unknown", "secret") == nullptr);
}

TEST_F(PlayerManagerTest, AsPlayerRepository_SavesThePlayerInTheFile)
{
    {
        PlayerManager manager(playersFile);
        IPlayerRepository& repository = manager;

        ASSERT_TRUE(manager.registerPlayer("Ana", "secret"));
        std::shared_ptr<Player> player = manager.login("Ana", "secret");
        ASSERT_TRUE(player != nullptr);

        player->setHighScore(640);
        repository.save(player);
    }

    PlayerManager reloadedManager(playersFile);
    std::shared_ptr<Player> player = reloadedManager.login("Ana", "secret");

    ASSERT_TRUE(player != nullptr);
    EXPECT_EQ(640, player->getHighScore());
}

TEST_F(PlayerManagerTest, AsLeaderboardService_ReturnsTheBestPlayersFirst)
{
    PlayerManager manager(playersFile);
    registerWithHighScore(manager, "Ana", 200);
    registerWithHighScore(manager, "Bob", 800);

    ILeaderboardService& leaderboard = manager;
    auto top = leaderboard.getTopPlayers(1);

    ASSERT_EQ(1u, top.size());
    EXPECT_EQ("Bob", top[0].first);
    EXPECT_EQ(800, top[0].second);
}