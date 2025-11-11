#pragma once
#include <map>

extern std::map<char, int> columnsToInt;

extern std::map<int, char> columnsToStr;

extern unsigned __int64 row8;
extern unsigned __int64 row7;
extern unsigned __int64 row6;
extern unsigned __int64 row5;
extern unsigned __int64 row4;
extern unsigned __int64 row3;
extern unsigned __int64 row2;
extern unsigned __int64 row1;

extern unsigned __int64 columnH;
extern unsigned __int64 columnA;

extern unsigned __int64 FULL;
extern unsigned __int64 impossibleBloker;

extern int bishopShift;
extern int rookShift;

int getBitIndex(unsigned __int64 value);