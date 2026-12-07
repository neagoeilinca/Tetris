#pragma once

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

#include "Game.h"
#include "MockPieceTypeGenerator.h"

class GameTest : public ::testing::Test
{
protected:
    std::unique_ptr<Game> game;

   
    void createGameWithPieces(const std::vector<EPieceType>& pieces)
    {
        game = std::make_unique<Game>(nullptr, createGenerator(pieces));
    }

    
    void createGameWithPlayerAndPieces(std::shared_ptr<Player> player,
        const std::vector<EPieceType>& pieces)
    {
        game = std::make_unique<Game>(player, createGenerator(pieces));
    }

    void moveTimes(EDirection direction, int times)
    {
        for (int i = 0; i < times; i++)
        {
            game->move(direction);
        }
    }

   
    void moveHorizontally(int columns)
    {
        if (columns < 0)
        {
            moveTimes(LEFT, -columns);
        }
        else
        {
            moveTimes(RIGHT, columns);
        }
    }

    void moveHorizontallyThenHardDrop(int columns)
    {
        moveHorizontally(columns);
        game->hardDrop();
    }

    
    void clearBottomRow()
    {
        moveHorizontallyThenHardDrop(-3);
        moveHorizontallyThenHardDrop(1);
        moveHorizontallyThenHardDrop(4);
    }

   
    void dropVerticalIPieceInColumn(int column)
    {
        game->rotate();
        moveHorizontally(column - 5);
        game->hardDrop();
    }

  
    void stackPiecesUntilGameOver()
    {
        for (int i = 0; i < 19; i++)
        {
            game->hardDrop();
        }
    }

    int countFilledCells() const
    {
        int count = 0;

        for (int row = 0; row < game->getRowCount(); row++)
        {
            for (int column = 0; column < game->getColumnCount(); column++)
            {
                if (game->getCellType(row, column) != EMPTY)
                {
                    count++;
                }
            }
        }

        return count;
    }

    void expectRowFilled(int row, int firstColumn, int lastColumn, EPieceType type) const
    {
        for (int column = firstColumn; column <= lastColumn; column++)
        {
            EXPECT_EQ(type, game->getCellType(row, column))
                << "row=" << row << " column=" << column;
        }
    }

private:
    std::vector<EPieceType> pieceSequence;
    std::size_t nextPieceIndex = 0;

    std::unique_ptr<IPieceTypeGenerator> createGenerator(const std::vector<EPieceType>& pieces)
    {
        pieceSequence = pieces;
        nextPieceIndex = 0;

        auto generator = std::make_unique<::testing::NiceMock<MockPieceTypeGenerator>>();

        ON_CALL(*generator, nextPieceType())
            .WillByDefault(::testing::Invoke([this]() { return takeNextPiece(); }));

        return generator;
    }

    EPieceType takeNextPiece()
    {
        EPieceType type = pieceSequence[nextPieceIndex % pieceSequence.size()];
        nextPieceIndex++;
        return type;
    }
};