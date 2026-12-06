#pragma once

#include "EPieceType.h"
#include "Piece.h"

class Board
{
private:
    std::array<std::array<EPieceType, 10>, 20> grid;

public:
    Board();

    void reset();

    bool checkCollision(const Piece& piece, int x, int y) const;

    void mergePiece(const Piece& piece);

    int clearLines();

    const std::array<std::array<EPieceType, 10>, 20>& getGrid() const;
};
