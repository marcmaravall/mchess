#include "utils.hpp"

#include "move.hpp"

namespace MChess::Utils {

std::string ConvertToBoardPosition(uint8_t squareIndex) {
    return squareIndex < 64 ? BOARD_STRINGS[squareIndex] : "null";
}

int PieceIndexFromChar(char c) {
    for (int i = 0; i < 12; ++i) {
        if (PIECE_CHAR[i] == c) {
            return i;
        }
    }
    return -1;
}

uint8_t SquareFromString(const std::string& sq) {
    if (sq.size() != 2) {
        return 0xFF;
    }
    char file = std::tolower(sq[0]);
    char rank = sq[1];
    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') {
        return 0xFF;
    }
    uint8_t fileIndex = file - 'a';
    uint8_t rankIndex = rank - '1';
    return rankIndex * 8 + fileIndex;
}

std::string MoveToUCIString(const Move move) {
    const bool white = move.PieceType < 6;
    if (move.CastlingMode != Castling::NONE) {
        if (white && move.CastlingMode == Castling::SHORT) {
            return "e1g1";
        } else if (white && move.CastlingMode == Castling::LONG) {
            return "e1c1";
        } else if (move.CastlingMode == Castling::SHORT) {
            return "e8g8";
        } else if (move.CastlingMode == Castling::LONG) {
            return "e8c8";
        }
    }
    std::string res{};
    res += ConvertToBoardPosition(move.From);
    res += ConvertToBoardPosition(move.To);
    if (move.Promotion < 12) {
        res += std::tolower(PIECE_CHAR[move.Promotion]);
    }
    return res;
}

}  // namespace MChess::Utils
