#pragma once

#include <cstdint>

namespace MChess {

enum class Castling { NONE, SHORT, LONG };

struct Move {
    uint8_t From{}, To{};

    Castling CastlingMode = Castling::NONE;
    uint8_t CapturedPiece = 0xFF;

    // Piece Moved
    uint8_t PieceType = 0;
    // Piece to promote (0xFF if there is no promotion)
    uint8_t Promotion = 0xFF;

    bool Check = false;
    bool Checkmate = false;
};

}  // namespace MChess
