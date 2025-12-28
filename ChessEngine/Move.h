#pragma once
#include <string>
#include "Utils.h"
#include "Board.h"
class Move
{
public:
	Move(int from, int to, int piece, int capture = 0, int promotion = 0, int enPassant = 0,int castle = 0, unsigned __int64 check =0);
	int from;
	int  to;
	int piece;
	int capture;
	int promotion;
	int enPassant;
	int castle;
	unsigned __int64 check;
	std::string toString();
};

int indentifyCapture(Board* board, unsigned __int64 attack);

inline bool operator==(const Move& a, const Move& b)
{
	return a.from == b.from && a.to == b.to && a.promotion == b.promotion;
}
