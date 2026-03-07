#pragma once
#include <map>
#include <intrin.h>

extern std::map<char, int> columnsToInt;

extern std::map<int, char> columnsToStr;

extern std::map<int, char> promotionToStr;

extern unsigned __int64 row8;
extern unsigned __int64 row7;
extern unsigned __int64 row6;
extern unsigned __int64 row5;
extern unsigned __int64 row4;
extern unsigned __int64 row3;
extern unsigned __int64 row2;
extern unsigned __int64 row1;

extern unsigned __int64 columns[8];

extern unsigned __int64 FULL;
extern unsigned __int64 impossibleBloker;

extern int bishopShift;
extern int rookShift;

//castle Rook Masks
extern unsigned __int64 whiteCastleKingMask;
extern unsigned __int64 whiteCastleQueenMask;
extern unsigned __int64 blackCastleKingMask;
extern unsigned __int64 blackCastleQueenMask;
//Mask for space betwwen rook and king
extern unsigned __int64 whiteCastleKingBetween;
extern unsigned __int64 whiteCastleQueenBetween;
extern unsigned __int64 blackCastleKingBetween;
extern unsigned __int64 blackCastleQueenBetween;
//Squares which king pass durnig castle
extern unsigned __int64 whiteCastleKingSafe;
extern unsigned __int64 whiteCastleQueenSafe;
extern unsigned __int64 blackCastleKingSafe;
extern unsigned __int64 blackCastleQueenSafe;

long extern int MATE;
extern int MAXPLY;