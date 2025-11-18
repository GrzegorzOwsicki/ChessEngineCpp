#pragma once
#include <string>
#include "Utils.h"
class Move
{
public:
	Move(int from, int to, int piece, int capture = 0, int promotion = 0, int enPassant = 0,int castle = 0);
	int from;
	int  to;
	int piece;
	int capture;
	int promotion;
	int enPassant;
	int castle;
	std::string toString();
};

