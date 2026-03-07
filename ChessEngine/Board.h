#pragma once
#include <string>
#include <iostream>
#include "Magic.h"
class Board
{
public:
	Board(std::string fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
	~Board();
	void setBoard(std::string fen);
	void reinit();
	void updateBoard();
	void display();
	void updateAttackTables();

	unsigned __int64 whitePawn;
	unsigned __int64 whiteKnight;
	unsigned __int64 whiteBishop;
	unsigned __int64 whiteRook;
	unsigned __int64 whiteQueen;
	unsigned __int64 whiteKing;
	unsigned __int64 whitePieces;
	unsigned __int64 whiteSlidingAttacks;
	unsigned __int64 whiteAllAttacks;

	unsigned __int64 blackPawn;
	unsigned __int64 blackKnight;
	unsigned __int64 blackBishop;
	unsigned __int64 blackRook;
	unsigned __int64 blackQueen;
	unsigned __int64 blackKing;
	unsigned __int64 blackPieces;
	unsigned __int64 blackSlidingAttacks;
	unsigned __int64 blackAllAttacks;

	unsigned __int64 allPieces;

	unsigned __int64 posibleEnPassant;

	bool whiteCastleQueen;
	bool whiteCastleKing;
	bool blackCastleQueen;
	bool blackCastleKing;

	bool MoveWhite;

	int halfmoves;
	int moves;

	char boardtable[64];

	std::vector<unsigned __int64> repetitionMoves;
	int ireversibleIndex;

private:
};



