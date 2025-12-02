#pragma once
#include "Board.h"
#include "Utils.h"
#include "MoveGenerator.h"
#include "PieceValueTables.h"
int evaluate(Board* board);

int KingMobility(Board* board);
int RookMobility(Board* board, unsigned __int64 whitelegalmoves, unsigned __int64 blacklegalmoves);
int BishopMobility(Board* board, unsigned __int64 whitelegalmoves, unsigned __int64 blacklegalmoves);
int KnightMobility(Board* board, unsigned __int64 whitelegalmoves, unsigned __int64 blacklegalmoves);
int PawnMobility(Board* board, unsigned __int64 whitelegalmoves, unsigned __int64 blacklegalmoves);
int positionValue(unsigned __int64 pieces, int* piecetable);
int PieceValue(Board* board, unsigned __int64 pieces, bool White);
int lightDevelopment(Board* board);

