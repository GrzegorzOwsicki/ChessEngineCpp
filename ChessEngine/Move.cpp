#include "Move.h"

Move::Move(int from, int to, int piece, int capture, int promotion, int enPassant) {
	this->from =from;
	this->to = to;
	this->piece = piece;
	this->capture = capture;
	this->promotion = promotion;
	this->enPassant = enPassant;
}