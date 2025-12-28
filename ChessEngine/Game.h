#pragma once
#include "Move.h"
#include "Board.h"
#include "Evaluate.h"
#include "Transposition.h"

void makeMove(Board* board,Move* move);
void unMove(Board* board, Move* move);
int negaMax(Board* board, int depth, int alfa, int beta, int ply);
int quiescence(Board* board, int alfa, int beta , int depth,int ply);
void mvv_lva(std::vector<Move>* moves);
Move interativeDeepening(Board* board, int maxDepth);
Move movePicker(Board* board, int depth);

extern int mvv_lvaTable[6][6];