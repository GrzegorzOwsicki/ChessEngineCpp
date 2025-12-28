#include "Move.h"

Move::Move(int from, int to, int piece, int capture , int promotion, int enPassant, int castle,unsigned __int64 check) : from(from), to(to), piece(piece), capture(capture),
promotion(promotion), enPassant(enPassant), castle(castle), check(check) {}

std::string Move::toString()
{
	std::string str = columnsToStr[this->from % 8] + std::to_string(this->from / 8 + 1) + columnsToStr[this->to % 8] + std::to_string(this->to / 8 + 1) + promotionToStr[this->promotion];
	return str;
}

int indentifyCapture(Board* board, unsigned __int64 attack) {
	int capture = 0;
	if (attack & (board->whitePawn | board->blackPawn)) capture = 1;
	else if (attack & (board->whiteKnight | board->blackKnight)) capture = 2;
	else if (attack & (board->whiteBishop | board->blackBishop)) capture = 3;
	else if (attack & (board->whiteRook | board->blackRook)) capture = 4;
	else if (attack & (board->whiteQueen | board->blackQueen)) capture = 5;
	return capture;
}


