#pragma once
#include <vector>
#include "Move.h"
#include "Board.h"
#include "Utils.h"


unsigned __int64 CheckCheks(Board* board);
unsigned __int64 CheckSlidingPins(Board* board,unsigned __int64 piece);
void GenerateKnightMoves(Board* board,std::vector<Move>* moves ,unsigned __int64 legalmoves);
void GenerateKingMoves(Board* board, std::vector<Move>* moves);
void GenerateBishopMoves(Board* boarf, std::vector<Move>* moves, unsigned __int64 legalmoves, int piece = 3);
void GenerateRookMoves(Board* boarf, std::vector<Move>* moves, unsigned __int64 legalmoves, int piece = 4);
void GenerateQueenMoves(Board* boarf, std::vector<Move>* moves, unsigned __int64 legalmoves);
