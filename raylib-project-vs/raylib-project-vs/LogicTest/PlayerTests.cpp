#include <gtest/gtest.h>

#include <string>

#include "Player.h"

TEST(PlayerTests, DefaultPlayer_HasEmptyNameAndZeroHighScore)
{
    Player player;

    EXPECT_EQ("", player.getName());
    EXPECT_EQ(0, player.getHighScore());
}

TEST(PlayerTests, Constructor_StoresNameAndStartsWithZeroHighScore)
{
    Player player("Ana", "secret");

    EXPECT_EQ("Ana", player.getName());
    EXPECT_EQ(0, player.getHighScore());
}

TEST(PlayerTests, VerifyPassword_CorrectPassword_ReturnsTrue)
{
    Player player("Ana", "secret");

    EXPECT_TRUE(player.verifyPassword("secret"));
}

TEST(PlayerTests, VerifyPassword_WrongPassword_ReturnsFalse)
{
    Player player("Ana", "secret");

    EXPECT_FALSE(player.verifyPassword("Secret"));
    EXPECT_FALSE(player.verifyPassword("wrong"));
    EXPECT_FALSE(player.verifyPassword(""));
}

TEST(PlayerTests, SetHighScore_ChangesTheHighScore)
{
    Player player("Ana", "secret");

    player.setHighScore(750);

    EXPECT_EQ(750, player.getHighScore());
}

TEST(PlayerTests, SetName_ChangesTheName)
{
    Player player("Ana", "secret");

    player.setName("Maria");

    EXPECT_EQ("Maria", player.getName());
}

TEST(PlayerTests, ToJson_ContainsAllFields)
{
    Player player("Ana", "secret");
    player.setHighScore(250);

    const json j = player.toJson();

    EXPECT_EQ("Ana", j.at("name").get<std::string>());
    EXPECT_EQ("secret", j.at("password").get<std::string>());
    EXPECT_EQ(250, j.at("highScore").get<int>());
}

TEST(PlayerTests, FromJson_RestoresAllFields)
{
    json j;
    j["name"] = "Bob";
    j["password"] = "pw";
    j["highScore"] = 900;

    Player player = Player::fromJson(j);

    EXPECT_EQ("Bob", player.getName());
    EXPECT_EQ(900, player.getHighScore());
    EXPECT_TRUE(player.verifyPassword("pw"));
    EXPECT_FALSE(player.verifyPassword("other"));
}

TEST(PlayerTests, ToJsonThenFromJson_RoundTripKeepsThePlayer)
{
    Player original("Cara", "abc123");
    original.setHighScore(1300);

    Player restored = Player::fromJson(original.toJson());

    EXPECT_EQ("Cara", restored.getName());
    EXPECT_EQ(1300, restored.getHighScore());
    EXPECT_TRUE(restored.verifyPassword("abc123"));
}