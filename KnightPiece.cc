#include "KnightPiece.hh"
#include "ChessBoard.hh"

using Student::KnightPiece;

//checks validity of knightpiece movement
bool KnightPiece::canMoveToLocation(int toRow, int toColumn)
{
    int dRow = toRow - getRow();
    int dCol = toColumn - getColumn();

    // Get the absolute distance moved in each direction
    int absRow = dRow;
    if (dRow < 0)
    {
        absRow = -dRow;
    }

    int absCol = dCol;
    if (dCol < 0)
    {
        absCol = -dCol;
    }

    //2 squares one way, 1 square other way
    bool isLShape = (absRow == 2 && absCol == 1) || (absRow == 1 && absCol == 2);
    if (!isLShape)
    {
        return false;
    }

    // jumps over pieces no path check needed
    return canLandOn(toRow, toColumn);
}

const char *KnightPiece::toString()
{
    if (getColor() == White)
    {
        return "♘";
    }
    else
    {
        return "♞";
    }
}
