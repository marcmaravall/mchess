#pragma once

#include <cstdint>
#include <string>

#include "move.hpp"

namespace MChess {

// TODO: move consts to other file
typedef uint64_t Bitboard;

static constexpr char PIECE_CHAR[12] = {'P', 'N', 'B', 'R', 'Q', 'K',
                                        'p', 'n', 'b', 'r', 'q', 'k'};

static constexpr const char* BOARD_STRINGS[64] = {
    "a1", "b1", "c1", "d1", "e1", "f1", "g1", "h1", "a2", "b2", "c2",
    "d2", "e2", "f2", "g2", "h2", "a3", "b3", "c3", "d3", "e3", "f3",
    "g3", "h3", "a4", "b4", "c4", "d4", "e4", "f4", "g4", "h4", "a5",
    "b5", "c5", "d5", "e5", "f5", "g5", "h5", "a6", "b6", "c6", "d6",
    "e6", "f6", "g6", "h6", "a7", "b7", "c7", "d7", "e7", "f7", "g7",
    "h7", "a8", "b8", "c8", "d8", "e8", "f8", "g8", "h8"};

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
    Position(const std::string_view fen);
    ~Position() = default;
    Position(const Position& other) = default;
};

}  // namespace MChess
