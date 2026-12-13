#include "ChessBoard.hh"
#include "PawnPiece.hh"
#include "RookPiece.hh"
#include "BishopPiece.hh"
#include "KingPiece.hh"
//chess lab extra credit 1
#include "KnightPiece.hh"
#include "QueenPiece.hh"

using Student::ChessBoard;

std::ostringstream ChessBoard::displayBoard()
{
    std::ostringstream outputString;
    // top scale
    outputString << "  ";
    for (int i = 0; i < numCols; i++){
        outputString << i << " ";
    }
    outputString << std::endl << "  ";
    // top border
    for (int i = 0; i < numCols; i++){
        outputString << "– ";
    }
    outputString << std::endl;

    for (int row = 0; row < numRows; row++){
        outputString << row << "|";
        for (int column = 0; column < numCols; column++){
            ChessPiece *piece = board.at(row).at(column);
            outputString << (piece == nullptr ? " " : piece->toString()) << " ";
        }
        outputString << "|" << std::endl;
    }

    // bottom border
    outputString << "  ";
    for (int i = 0; i < numCols; i++){
        outputString << "– ";
    }
    outputString << std::endl << std::endl;

    return outputString;
}


using Student::ChessPiece;
using Student::KingPiece;

// ChessPiece functions

ChessPiece::ChessPiece(ChessBoard &board, Color color, int row, int column)
    : board(board), color(color), type(Pawn), row(row), column(column)
{
}

Color ChessPiece::getColor()
{
    return color;
}

Type ChessPiece::getType()
{
    return type;
}

int ChessPiece::getRow()
{
    return row;
}

int ChessPiece::getColumn()
{
    return column;
}

void ChessPiece::setType(Type newType)
{
    type = newType;
}

void ChessPiece::setPosition(int newRow, int newColumn)
{
    row = newRow;
    column = newColumn;
}

bool ChessPiece::isPathClear(int toRow, int toColumn)
{
    if (toRow < 0 || toRow >= board.getNumRows() ||
        toColumn < 0 || toColumn >= board.getNumCols())
    {
        return false;
    }

    int dRow = toRow - row;
    int dCol = toColumn - column;

    if (dRow == 0 && dCol == 0)
    {
        return false;
    }

    int absRow = dRow < 0 ? -dRow : dRow;
    int absCol = dCol < 0 ? -dCol : dCol;

    if (dRow != 0 && dCol != 0 && absRow != absCol)
    {
        return false;
    }

    int rowStep = 0;
    int colStep = 0;

    if (dRow > 0)
    {
        rowStep = 1;
    }
    else if (dRow < 0)
    {
        rowStep = -1;
    }

    if (dCol > 0)
    {
        colStep = 1;
    }
    else if (dCol < 0)
    {
        colStep = -1;
    }

    int r = row + rowStep;
    int c = column + colStep;

    while (r != toRow || c != toColumn)
    {
        if (board.getPiece(r, c) != nullptr)
        {
            return false;
        }

        r += rowStep;
        c += colStep;
    }

    return true;
}

bool ChessPiece::canLandOn(int toRow, int toColumn)
{
    if (toRow < 0 || toRow >= board.getNumRows() || toColumn < 0 || toColumn >= board.getNumCols())
        return false;

    ChessPiece *target = board.getPiece(toRow, toColumn);
    return target == nullptr || target->getColor() != color;
}


ChessBoard::ChessBoard(int numRow, int numCol)
    : numRows(numRow), numCols(numCol),
      board(numRow, std::vector<ChessPiece *>(numCol, nullptr))
{
}

ChessBoard::~ChessBoard()
{
    // Delete all pieces when the board is destroyed
    for (int row = 0; row < numRows; row++)
    {
        for (int col = 0; col < numCols; col++)
        {
            delete board[row][col];
        }
    }
}

void ChessBoard::createChessPiece(Color color, Type type, int row, int column)
{
    if (row < 0 || row >= numRows || column < 0 || column >= numCols)
    {
        return;
    }

    ChessPiece *newPiece = nullptr;

    if (type == Pawn)
    {
        newPiece = new Student::PawnPiece(*this, color, row, column);
    }
    else if (type == Rook)
    {
        newPiece = new Student::RookPiece(*this, color, row, column);
    }
    else if (type == Bishop)
    {
        newPiece = new Student::BishopPiece(*this, color, row, column);
    }
    else if (type == King)
    {
        newPiece = new KingPiece(*this, color, row, column);
    }
    else if (type == Knight)
    {
        newPiece = new Student::KnightPiece(*this, color, row, column);
    }
    else if (type == Queen)
    {
        newPiece = new Student::QueenPiece(*this, color, row, column);
    }
    else
    {
        return;
    }

    // Delete the old piece before replacing it
    delete board[row][column];
    board[row][column] = newPiece;
}

bool ChessBoard::isValidMove(int fromRow, int fromColumn, int toRow, int toColumn)
{
    if (!inBounds(fromRow, fromColumn) || !inBounds(toRow, toColumn))
        return false;

    ChessPiece *piece = getPiece(fromRow, fromColumn);
    if (piece == nullptr)
        return false;

    //if piece cannot move to location
    if (!piece->canMoveToLocation(toRow, toColumn))
        return false;
    return (!wouldLeaveKingInCheck(fromRow, fromColumn, toRow, toColumn));
}

bool ChessBoard::movePiece(int fromRow, int fromColumn, int toRow, int toColumn)
{
    if (!inBounds(fromRow, fromColumn) || !inBounds(toRow, toColumn))
    {
        return false;
    }

    if (!isValidMove(fromRow, fromColumn, toRow, toColumn))
    {
        return false;
    }

    ChessPiece *piece = board[fromRow][fromColumn];

    // Check if it is the piece's turn
    if (piece == nullptr || piece->getColor() != turn)
    {
        return false;
    }

    // Delete the captured piece if there is one
    if (board[toRow][toColumn] != nullptr)
    {
        delete board[toRow][toColumn];
    }
    else if (piece->getType() == Pawn && fromColumn != toColumn)
    {
        delete board[fromRow][toColumn];
        board[fromRow][toColumn] = nullptr;
    }

    enPassantRow = -1;
    enPassantCol = -1;
    if (piece->getType() == Pawn && (toRow - fromRow == 2 || toRow - fromRow == -2))
    {
        enPassantRow = (fromRow + toRow) / 2;
        enPassantCol = fromColumn;
    }

    // Move the piece to its new position
    board[toRow][toColumn] = piece;
    board[fromRow][fromColumn] = nullptr;

    piece->setPosition(toRow, toColumn);
    piece->setMoved();

    if (piece->getType() == King&&(toColumn- fromColumn == 2 || toColumn - fromColumn == -2))
    {
        int step = (toColumn > fromColumn) ? 1 : -1;
        int rookCol = toColumn + step;
        while (board[fromRow][rookCol] == nullptr)
        {
        rookCol+=step;
        }

        ChessPiece *rook = board[fromRow][rookCol];
        board[fromRow][fromColumn + step] = rook;
        board[fromRow][rookCol] = nullptr;
        rook -> setPosition(fromRow, fromColumn+step);
        rook -> setMoved();
    }

    //pawn promotion - extra credit 2
    if (piece->getType() == Pawn)
    {
        //white piece and it reaches opposite side
        if ((piece->getColor() == White && toRow == 0) )
        {
            createChessPiece(piece->getColor(), Queen, toRow, toColumn);
        }
        //black piece and it reaches opposite side
        else if ((piece->getColor() == Black && toRow == numRows - 1))
        {
        createChessPiece(piece->getColor(), Queen, toRow, toColumn);
        }
    }

    // Switch turns
    turn = (turn == White) ? Black : White;

    return true;
}

bool ChessBoard::canCastle(int fromRow, int fromColumn, int toRow, int toColumn)
{
    if (!inBounds(fromRow, fromColumn) || !inBounds(toRow, toColumn))
    {
        return false;
    }
    else if (fromRow != toRow)
    {
        return false; 
    }

    ChessPiece *king = board[fromRow][fromColumn];
    if (king == nullptr || king->getType() != King || king->hasMoved())
    {return false;}

    int step; 
    if (toColumn > fromColumn)
    {
        step = 1; 
    }
    else if (toColumn <= fromColumn)
    {
        step = -1; 
    }
    int skipCol = fromColumn + step;

    if (board[fromRow][skipCol] != nullptr || board[toRow][toColumn] != nullptr)
    {
        return false;
    }

    int rookCol = toColumn+step;

    while (inBounds(fromRow, rookCol) && board[fromRow][rookCol] == nullptr)
    {
        rookCol += step;
    }

    if (!inBounds(fromRow, rookCol))
    {
        return false;
    }

    ChessPiece *rook = board[fromRow][rookCol];
    
    if (rook->getType() != Rook || rook->getColor() != king->getColor() || rook->hasMoved())
    {
        return false;
    }

    if (isKingInCheck(king->getColor()))
    {
        return false;
    }

    if (wouldLeaveKingInCheck(fromRow, fromColumn, fromRow, skipCol))
    {
        return false;
    }

    board[fromRow][toColumn] = king;
    board[fromRow][fromColumn] = nullptr;
    board[fromRow][skipCol] = rook;
    board[fromRow][rookCol] = nullptr;
    king->setPosition(fromRow, toColumn);
    rook->setPosition(fromRow, skipCol);

    bool inCheck = isKingInCheck(king->getColor());

    board[fromRow][fromColumn] = king;
    board[fromRow][toColumn] = nullptr;
    board[fromRow][rookCol] = rook;
    board[fromRow][skipCol] = nullptr;
    king->setPosition(fromRow, fromColumn);
    rook->setPosition(fromRow, rookCol);

    return !inCheck;
}

bool ChessBoard::isPieceUnderThreat(int row, int column)
{
    if (!inBounds(row, column))
        return false;

    ChessPiece *piece = getPiece(row, column);
    if (piece == nullptr)
        return false;

    for (int r = 0; r < numRows; r++)
    {
        for (int c = 0; c < numCols; c++)
        {
            ChessPiece *other = getPiece(r, c);
            if (other != nullptr && other->getColor() != piece->getColor() && other->canMoveToLocation(row, column))
                return true;
        }
    }
    return false;
}

bool ChessBoard::inBounds(int r, int c)
{
    if (r < 0 || r >= numRows || c < 0 || c >= numCols)
    {
        return false;
    }

    return true;
}

// checks if the kingpiece is in check
bool ChessBoard::isKingInCheck(Color color)
{
    for (int r = 0; r < numRows; r++)
    {
        for (int c = 0; c < numCols; c++)
        {
            ChessPiece *piece = board[r][c];

            if (piece != nullptr &&
                piece->getType() == King &&
                piece->getColor() == color &&
                isPieceUnderThreat(r, c))
            {
                return true;
            }
        }
    }

    return false;
}

bool ChessBoard::wouldLeaveKingInCheck(int fromRow, int fromCol, int toRow, int toCol)
{
    ChessPiece *moving =board[fromRow][fromCol];
    ChessPiece *captured= board[toRow][toCol];

    ChessPiece *passed = nullptr;
    if (moving->getType() == Pawn && fromCol != toCol && captured == nullptr)
    {
        passed = board[fromRow][toCol];
        board[fromRow][toCol] = nullptr;
    }

    board[toRow][toCol] = moving;
    board[fromRow][fromCol] = nullptr;
    moving->setPosition(toRow, toCol);

    //get color
    bool inCheck = isKingInCheck(moving->getColor());

    //set pos
    board[fromRow][fromCol] =moving;
    board[toRow][toCol] = captured;
    moving->setPosition(fromRow, fromCol);

    if (passed != nullptr)
    {
        board[fromRow][toCol] = passed;
    }

    return inCheck;
}

//values per piece for scoring purposes
int ChessBoard::pieceValue(Type type)
{
    if (type == King)
    {
        return 200;
    }
    else if ( type == Queen )
    {
        return 9;
    }
    else if (type == Rook)
    {
        return 5;
    }
    else if (type == Knight)
    {
        return 3;
    }
    else if (type == Bishop)
    {
        return 3; 
    }
    else if (type == Pawn)
    {
        return 1;
    }
    return 0;
}

int ChessBoard::countLegalMoves(Color color)
{
    int count = 0;
    for (int fromRow = 0; fromRow < numRows; fromRow++)
    {
        for (int fromCol = 0; fromCol < numCols; fromCol++)
        {
            ChessPiece *piece = board[fromRow][fromCol];
            if (piece == nullptr || piece->getColor() != color)
            {
                continue;
            }

            for (int toRow = 0; toRow < numRows; toRow++)
            {
                for (int toCol = 0; toCol < numCols; toCol++)
                {
                    ChessPiece *target = board[toRow][toCol];
                    if (target != nullptr && target->getType() == King)
                    {
                        continue;
                    }

                    if (isValidMove(fromRow, fromCol, toRow, toCol))
                    {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}

float ChessBoard::scoreBoard()
{
    Color opponent = (turn == White) ? Black : White;

    int material = 0;
    for (int r = 0; r < numRows; r++)
    {
        for (int c = 0; c < numCols; c++)
        {
            ChessPiece *piece = board[r][c];
            if (piece == nullptr)
            {
                continue;
            }

            if (piece->getColor() == turn)
            {
                material += pieceValue(piece->getType());
            }
            else
            {
                material -= pieceValue(piece->getType());
            }
        }
    }

    int moves = countLegalMoves(turn) - countLegalMoves(opponent);

    return material + 0.1f * moves;
}

float ChessBoard::getHighestNextScore()
{
    bool found = false;
    float best = 0;

    for (int fromRow = 0; fromRow < numRows; fromRow++)
    {
        for (int fromCol = 0; fromCol < numCols; fromCol++)
        {
            ChessPiece *piece = board[fromRow][fromCol];
            if (piece == nullptr || piece->getColor() != turn)
            {
                continue;
            }

            for (int toRow = 0; toRow < numRows; toRow++)
            {
                for (int toCol = 0; toCol < numCols; toCol++)
                {
                    if (!isValidMove(fromRow, fromCol, toRow, toCol))
                    {
                        continue;
                    }

                    ChessBoard copy(numRows, numCols);
                    for (int r = 0; r < numRows; r++)
                    {
                        for (int c = 0; c < numCols; c++)
                        {
                            ChessPiece *original = board[r][c];
                            if (original != nullptr)
                            {
                                copy.createChessPiece(original->getColor(), original->getType(), r, c);
                                if (original->hasMoved())
                                {
                                    copy.board[r][c]->setMoved();
                                }
                            }
                        }
                    }
                    copy.turn = turn;
                    copy.enPassantRow = enPassantRow;
                    copy.enPassantCol = enPassantCol;

                    copy.movePiece(fromRow, fromCol, toRow, toCol);
                    copy.turn = turn;

                    float score = copy.scoreBoard();
                    if (!found || score > best)
                    {
                        best = score;
                        found = true;
                    }
                }
            }
        }
    }

    if (!found)
    {
        return scoreBoard();
    }
    return best;
}
