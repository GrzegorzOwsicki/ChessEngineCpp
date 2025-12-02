#pragma once
#include <vector>
#include "Move.h"
#include "Board.h"
#include "Utils.h"



unsigned __int64 CheckCheks(Board* board);
unsigned __int64 CheckSlidingPins(Board* board,unsigned __int64 piece,bool whoToMove);
bool CheckEnPassantPin(Board* board, unsigned __int64 emptiedSquares);
void GenerateKnightMoves(Board* board,std::vector<Move>* moves ,unsigned __int64 legalmoves,bool quietscence = false);
void GenerateKingMoves(Board* board, std::vector<Move>* moves, bool quietscence = false);
void GenerateBishopMoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, int pieceType = 3, bool quietscence = false);
void GenerateRookMoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, int pieceType = 4, bool quietscence = false);
void GenerateQueenMoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, bool quietscence = false);
void GenerateWhitePawnmoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, bool quietscence = false);
void GenerateBlackPawnmoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, bool quietscence = false);
void GenerateMoves(Board* board, std::vector<Move>* moves);
void GenerateCaptures(Board* board, std::vector<Move>* moves);
