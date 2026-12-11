#include "QueenPiece.hh"
#include "ChessBoard.hh"

using Student::QueenPiece;

//checks validity of queenpiece movement
bool QueenPiece::canMoveToLocation(int toRow, int toColumn)
{
    int dRow = toRow - getRow();
    int dCol = toColumn - getColumn();

    //cant stay in same square
    if (dRow == 0 && dCol == 0)
    {
        return false;
    }

    // same row or column
    bool isStraight = false;
    if (dRow == 0 || dCol == 0)
    {
        isStraight = true;
    }

    //diagonal, same distance in row/col
    bool isDiagonal = false;
    if (dRow == dCol || dRow == -dCol)
    {isDiagonal = true; }

    if (!isStraight && !isDiagonal)
    { return false;
    }

    if (!canLandOn(toRow, toColumn))
    { return false;
    }

    return isPathClear(toRow, toColumn);
}

const char *QueenPiece::toString()
{
    if (getColor() == White)
    { return "♕";
}
    else
    {return "♛";
    }
}
