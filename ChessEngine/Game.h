#pragma once
#include "Move.h"
#include "Board.h"
#include "Evaluate.h"
void makeMove(Board* board,Move* move);
void unMove(Board* board, Move* move);
int negaMax(Board* board, int depth, int alfa, int beta);
int quiescence(Board* board, int alfa, int beta , int depth = 2);
void mvv_lva(std::vector<Move>* moves);

Move movePicker(Board* board, int depth);

extern int mvv_lvaTable[6][6];