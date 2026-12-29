#include "position.hpp"

#include <cctype>
#include <sstream>

namespace MChess {

// TODO: put this in other file
namespace {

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
}  // namespace

Position::Position(const std::string_view fen) {
    std::istringstream ss{std::string(fen)};
    std::string placement{}, activeColor{}, castling{}, enPassant{}, halfmove{},
        fullmove{};
    if (!(ss >> placement >> activeColor >> castling >> enPassant >> halfmove >>
          fullmove)) {
        return;
    }
    int rank = 7;
    int file = 0;
    for (char c : placement) {
        if (c == '/') {
            rank--;
            file = 0;
            if (rank < 0) {
                break;
            }
            continue;
        }

        if (std::isdigit(c)) {
            file += c - '0';
            continue;
        }

        int pieceIndex = PieceIndexFromChar(c);
        if (pieceIndex >= 0 && rank >= 0 && rank < 8 && file >= 0 && file < 8) {
            uint8_t square = rank * 8 + file;
            m_bitboards[pieceIndex] |= (1ULL << square);
        }
        file++;
    }
    m_turn = (activeColor == "w");
    m_whiteCastlingKing = castling.find('K') != std::string::npos;
    m_whiteCastlingQueen = castling.find('Q') != std::string::npos;
    m_blackCastlingKing = castling.find('k') != std::string::npos;
    m_blackCastlingQueen = castling.find('q') != std::string::npos;
    m_enPassant = (enPassant == "-") ? 0xFF : SquareFromString(enPassant);
    try {
        m_halfMoves = std::stoi(halfmove);
    } catch (...) {
        m_halfMoves = 0;
    }
    try {
        m_turns = std::stoi(fullmove);
    } catch (...) {
        m_turns = 0;
    }
}

std::string Position::ToFen() const {
    std::string fen{};
    for (int rank = 7; rank >= 0; rank--) {
        int emptyCount = 0;
        for (int file = 0; file < 8; file++) {
            bool pieceFound = false;
            uint8_t square = rank * 8 + file;
            auto mask = 1ULL << square;
            for (int piece = 0; piece < 12; piece++) {
                if (m_bitboards[piece] & mask) {
                    if (emptyCount > 0) {
                        fen += std::to_string(emptyCount);
                        emptyCount = 0;
                    }
                    fen += PIECE_CHAR[piece];
                    pieceFound = true;
                    break;
                }
            }
            if (!pieceFound) {
                emptyCount++;
            }
        }
        if (emptyCount > 0) {
            fen += std::to_string(emptyCount);
        }
        if (rank != 0) {
            fen += '/';
        }
    }
    fen += ' ';
    fen += (m_turn ? 'w' : 'b');

    std::string castling = "";
    if (m_whiteCastlingKing) {
        castling += 'K';
    }
    if (m_whiteCastlingQueen) {
        castling += 'Q';
    }
    if (m_blackCastlingKing) {
        castling += 'k';
    }
    if (m_blackCastlingQueen) {
        castling += 'q';
    }
    if (castling.empty()) {
        castling = "-";
    }
    fen += ' ' + castling;
    fen += ' ';
    if (m_enPassant < 64) {
        fen += ConvertToBoardPosition(m_enPassant);
    } else {
        fen += '-';
    }

    fen += (" " + std::to_string(m_halfMoves) + " " + std::to_string(m_turns));
    return fen;
}

// This function does not check if the move is legal
void Position::MakeMove(const Move move) {
    m_bitboards[move.PieceType] &= ~(1ULL << move.From);
    if (move.CapturedPiece < 12) {
        m_bitboards[move.CapturedPiece] &= ~(1ULL << move.To);
    }
    if (move.Promotion < 12) {
        m_bitboards[move.Promotion] |= (1ULL << move.To);
    } else {  // no promotion
        m_bitboards[move.PieceType] |= 1ULL << move.To;
    }
    // TODO: implement castling
    constexpr uint8_t whiteKingCastling = 0, whiteCastlingQueen = 0,
                      blackKingCastling = 0, blackQueenCastling = 0;
    // move
    if (move.CastlingMode == Castling::SHORT) {
        if (m_turn) {
        } else {
        }
    }
}

}  // namespace MChess
