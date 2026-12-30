#pragma once

#include <cstdint>
#include <string>

#include "move.hpp"

namespace MChess {

// TODO: move consts to other file
typedef uint64_t Bitboard;
class Position {
private:
    Bitboard m_bitboards[12] = {};
    uint8_t m_enPassant = 0xFF;
    bool m_whiteCastlingKing = false, m_whiteCastlingQueen = false,
         m_blackCastlingKing = false, m_blackCastlingQueen = false;

    // true - white, false - black
    bool m_turn = true;
    int m_halfMoves = 0, m_turns = 0;

public:
    std::string ToFen() const;

public:
    void MakeMove(const Move move);

public:
    Position() = default;
    explicit Position(const std::string_view fen);
    ~Position() = default;
    Position(const Position& other) = default;
};

}  // namespace MChess
