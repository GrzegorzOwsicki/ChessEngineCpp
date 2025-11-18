#include "Move.h"

Move::Move(int from, int to, int piece, int capture, int promotion, int enPassant, int castle) : from(from), to(to), piece(piece), capture(capture),
promotion(promotion), enPassant(enPassant), castle(castle) {}

std::string Move::toString()
{
	return columnsToStr[this->from % 8] + std::to_string(this->from / 8 + 1) + columnsToStr[this->to % 8] + std::to_string(this->to / 8 + 1) + promotionToStr[this->promotion];
}
