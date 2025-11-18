#pragma once
#include <vector>
#include "Move.h"
#include "Board.h"
#include "Utils.h"



unsigned __int64 CheckCheks(Board* board);
unsigned __int64 CheckSlidingPins(Board* board,unsigned __int64 piece);
bool CheckEnPassantPin(Board* board, unsigned __int64 emptiedSquares);
void GenerateKnightMoves(Board* board,std::vector<Move>* moves ,unsigned __int64 legalmoves);
void GenerateKingMoves(Board* board, std::vector<Move>* moves);
void GenerateBishopMoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, int pieceType = 3);
void GenerateRookMoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, int pieceType = 4);
void GenerateQueenMoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves);
void GenerateWhitePawnmoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves);
void GenerateBlackPawnmoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves);
void GenerateMoves(Board* board, std::vector<Move>* moves);
