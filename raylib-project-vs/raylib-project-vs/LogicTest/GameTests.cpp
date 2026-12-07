#include "GameTestFixture.h"

TEST_F(GameTest, NewGame_IsNotStartedWithZeroScore)
{
    createGameWithPieces({ I });

    EXPECT_EQ(NOT_STARTED, game->getStatus());
    EXPECT_EQ(0, game->getScore());
    EXPECT_EQ(0, countFilledCells());
}

TEST_F(GameTest, BoardSize_IsTwentyRowsByTenColumns)
{
    createGameWithPieces({ I });

    EXPECT_EQ(20, game->getRowCount());
    EXPECT_EQ(10, game->getColumnCount());
}

TEST_F(GameTest, GetCellType_OutsideTheBoard_ReturnsEmpty)
{
    createGameWithPieces({ I });
    game->startNewGame();

    EXPECT_EQ(EMPTY, game->getCellType(-1, 3));
    EXPECT_EQ(EMPTY, game->getCellType(1, -1));
    EXPECT_EQ(EMPTY, game->getCellType(20, 3));
    EXPECT_EQ(EMPTY, game->getCellType(1, 10));
}

TEST_F(GameTest, NotStartedGame_IgnoresAllCommands)
{
    createGameWithPieces({ I });

    game->move(LEFT);
    game->rotate();
    game->tick();
    game->hardDrop();
    game->pauseGame();

    EXPECT_EQ(NOT_STARTED, game->getStatus());
    EXPECT_EQ(0, countFilledCells());
}



TEST_F(GameTest, StartNewGame_SpawnsPieceAtTopMiddle)
{
    createGameWithPieces({ I });

    game->startNewGame();

    EXPECT_EQ(RUNNING, game->getStatus());
    EXPECT_EQ(0, game->getScore());
    expectRowFilled(1, 3, 6, I);
    EXPECT_EQ(4, countFilledCells());
}

TEST(GameWithRandomPiecesTest, StartNewGame_SpawnsAPieceMadeOfFourCells)
{
    Game realGame(nullptr, nullptr);

    realGame.startNewGame();

    int filledCells = 0;
    for (int row = 0; row < realGame.getRowCount(); row++)
    {
        for (int column = 0; column < realGame.getColumnCount(); column++)
        {
            if (realGame.getCellType(row, column) != EMPTY)
            {
                filledCells++;
            }
        }
    }

    EXPECT_EQ(RUNNING, realGame.getStatus());
    EXPECT_EQ(4, filledCells);
}

TEST_F(GameTest, StartNewGame_ResetsScoreAndBoard)
{
    createGameWithPieces({ I, I, O });
    game->startNewGame();
    clearBottomRow();
    ASSERT_EQ(100, game->getScore());

    game->startNewGame();

    EXPECT_EQ(0, game->getScore());
    EXPECT_EQ(RUNNING, game->getStatus());
    EXPECT_EQ(EMPTY, game->getCellType(19, 8));
    EXPECT_EQ(4, countFilledCells());
}



TEST_F(GameTest, MoveLeft_ShiftsPieceOneColumn)
{
    createGameWithPieces({ I });
    game->startNewGame();

    game->move(LEFT);

    expectRowFilled(1, 2, 5, I);
    EXPECT_EQ(EMPTY, game->getCellType(1, 6));
}

TEST_F(GameTest, MoveRight_ShiftsPieceOneColumn)
{
    createGameWithPieces({ I });
    game->startNewGame();

    game->move(RIGHT);

    expectRowFilled(1, 4, 7, I);
    EXPECT_EQ(EMPTY, game->getCellType(1, 3));
}

TEST_F(GameTest, MoveDown_ShiftsPieceOneRow)
{
    createGameWithPieces({ I });
    game->startNewGame();

    game->move(DOWN);

    expectRowFilled(2, 3, 6, I);
    EXPECT_EQ(EMPTY, game->getCellType(1, 3));
}

TEST_F(GameTest, MoveLeft_StopsAtLeftWall)
{
    createGameWithPieces({ I });
    game->startNewGame();

    moveTimes(LEFT, 10);

    expectRowFilled(1, 0, 3, I);
    EXPECT_EQ(EMPTY, game->getCellType(1, 4));
}

TEST_F(GameTest, MoveRight_StopsAtRightWall)
{
    createGameWithPieces({ I });
    game->startNewGame();

    moveTimes(RIGHT, 10);

    expectRowFilled(1, 6, 9, I);
    EXPECT_EQ(EMPTY, game->getCellType(1, 5));
}



TEST_F(GameTest, Rotate_TurnsHorizontalIPieceIntoVertical)
{
    createGameWithPieces({ I });
    game->startNewGame();

    game->rotate();

    for (int row = 0; row < 4; row++)
    {
        EXPECT_EQ(I, game->getCellType(row, 5)) << "row=" << row;
    }
    EXPECT_EQ(EMPTY, game->getCellType(1, 3));
    EXPECT_EQ(4, countFilledCells());
}

TEST_F(GameTest, Rotate_IsBlockedWhenThereIsNoRoom)
{
    createGameWithPieces({ I });
    game->startNewGame();
    moveTimes(DOWN, 18); 

    game->rotate();

    expectRowFilled(19, 3, 6, I);
    EXPECT_EQ(EMPTY, game->getCellType(18, 5));
    EXPECT_EQ(4, countFilledCells());
}



TEST_F(GameTest, Tick_MovesPieceDownOneRow)
{
    createGameWithPieces({ I });
    game->startNewGame();

    game->tick();

    expectRowFilled(2, 3, 6, I);
    EXPECT_EQ(EMPTY, game->getCellType(1, 3));
}

TEST_F(GameTest, Tick_WhenPieceCannotMoveDown_LocksItAndSpawnsANewOne)
{
    createGameWithPieces({ I });
    game->startNewGame();

    for (int i = 0; i < 19; i++)
    {
        game->tick();
    }

    expectRowFilled(19, 3, 6, I); 
    expectRowFilled(1, 3, 6, I);  
    EXPECT_EQ(8, countFilledCells());
}

TEST_F(GameTest, HardDrop_PlacesPieceOnTheBottomAndSpawnsTheNextPiece)
{
    createGameWithPieces({ I, O });
    game->startNewGame();

    game->hardDrop();

    expectRowFilled(19, 3, 6, I);
    EXPECT_EQ(O, game->getCellType(0, 4));
    EXPECT_EQ(O, game->getCellType(0, 5));
    EXPECT_EQ(O, game->getCellType(1, 4));
    EXPECT_EQ(O, game->getCellType(1, 5));
    EXPECT_EQ(8, countFilledCells());
}

TEST_F(GameTest, HardDrop_StopsOnTopOfLockedPieces)
{
    createGameWithPieces({ I });
    game->startNewGame();

    game->hardDrop();
    game->hardDrop();

    expectRowFilled(19, 3, 6, I);
    expectRowFilled(18, 3, 6, I);
}



TEST_F(GameTest, Pause_ChangesStatusAndKeepsThePieceVisible)
{
    createGameWithPieces({ I });
    game->startNewGame();

    game->pauseGame();

    EXPECT_EQ(PAUSED, game->getStatus());
    expectRowFilled(1, 3, 6, I);
}

TEST_F(GameTest, PauseTwice_ResumesTheGame)
{
    createGameWithPieces({ I });
    game->startNewGame();

    game->pauseGame();
    game->pauseGame();

    EXPECT_EQ(RUNNING, game->getStatus());
}

TEST_F(GameTest, PausedGame_IgnoresMovesRotationsTicksAndHardDrops)
{
    createGameWithPieces({ I });
    game->startNewGame();
    game->pauseGame();

    game->move(LEFT);
    game->move(DOWN);
    game->rotate();
    game->tick();
    game->hardDrop();

    EXPECT_EQ(PAUSED, game->getStatus());
    expectRowFilled(1, 3, 6, I);
    EXPECT_EQ(4, countFilledCells());
}



TEST_F(GameTest, LockingAPieceWithoutCompletingALine_KeepsScoreAtZero)
{
    createGameWithPieces({ I });
    game->startNewGame();

    game->hardDrop();

    EXPECT_EQ(0, game->getScore());
}

TEST_F(GameTest, ClearingOneLine_AddsOneHundredPoints)
{
    createGameWithPieces({ I, I, O });
    game->startNewGame();

    clearBottomRow();

    EXPECT_EQ(100, game->getScore());
    EXPECT_EQ(RUNNING, game->getStatus());

    
    EXPECT_EQ(O, game->getCellType(19, 8));
    EXPECT_EQ(O, game->getCellType(19, 9));
    EXPECT_EQ(EMPTY, game->getCellType(19, 0));
    EXPECT_EQ(EMPTY, game->getCellType(19, 4));
    EXPECT_EQ(EMPTY, game->getCellType(18, 8));

    
    EXPECT_EQ(6, countFilledCells());
}

TEST_F(GameTest, ClearingTwoLinesAtOnce_AddsThreeHundredPoints)
{
    createGameWithPieces({ O });
    game->startNewGame();


    moveHorizontallyThenHardDrop(-4); 
    moveHorizontallyThenHardDrop(-2); 
    moveHorizontallyThenHardDrop(0);  
    moveHorizontallyThenHardDrop(2);  
    ASSERT_EQ(0, game->getScore());
    moveHorizontallyThenHardDrop(4);  

    EXPECT_EQ(300, game->getScore());
    EXPECT_EQ(4, countFilledCells()); 
}

TEST_F(GameTest, ClearingThreeLinesAtOnce_AddsFiveHundredPoints)
{
   
    createGameWithPieces({ J, I, I, I, I, I, I, I, I, I });
    game->startNewGame();

    game->rotate();
    game->rotate();
    game->rotate();
    moveHorizontally(-3);
    game->hardDrop();

    dropVerticalIPieceInColumn(0);
    for (int column = 2; column <= 9; column++)
    {
        dropVerticalIPieceInColumn(column);
    }

    EXPECT_EQ(500, game->getScore());
    EXPECT_EQ(RUNNING, game->getStatus());

    
    EXPECT_EQ(14, countFilledCells());
}

TEST_F(GameTest, ClearingFourLinesAtOnce_AddsEightHundredPoints)
{
    createGameWithPieces({ I });
    game->startNewGame();

    for (int column = 0; column < 10; column++)
    {
        dropVerticalIPieceInColumn(column);
    }

    EXPECT_EQ(800, game->getScore());
    EXPECT_EQ(4, countFilledCells()); 
}

TEST_F(GameTest, ScoreAccumulatesAcrossMultipleClears)
{
    createGameWithPieces({ I, I, O });
    game->startNewGame();

    clearBottomRow();
    ASSERT_EQ(100, game->getScore());

    
    moveHorizontallyThenHardDrop(-3);
    moveHorizontallyThenHardDrop(1);

    EXPECT_EQ(200, game->getScore());
}



TEST_F(GameTest, StackingPiecesUpToTheTop_EndsTheGame)
{
    createGameWithPieces({ I });
    game->startNewGame();

    for (int i = 0; i < 18; i++)
    {
        game->hardDrop();
    }
    EXPECT_EQ(RUNNING, game->getStatus());

    game->hardDrop();

    EXPECT_EQ(GAME_OVER, game->getStatus());
}

TEST_F(GameTest, AfterGameOver_NewGameCanBeStarted)
{
    createGameWithPieces({ I });
    game->startNewGame();
    stackPiecesUntilGameOver();
    ASSERT_EQ(GAME_OVER, game->getStatus());

    game->startNewGame();

    EXPECT_EQ(RUNNING, game->getStatus());
    EXPECT_EQ(0, game->getScore());
    EXPECT_EQ(4, countFilledCells());
}