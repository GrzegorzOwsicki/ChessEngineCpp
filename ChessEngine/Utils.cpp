#include "Utils.h"

std::map<char, int> columnsToInt{
	{'a',0},
	{'b',1},
	{'c',2},
	{'d',3},
	{'e',4},
	{'f',5},
	{'g',6},
	{'h',7},
};

std::map<int, char> columnsToStr{
	{0, 'a'},
	{1, 'b'},
	{2, 'c'},
	{3, 'd'},
	{4, 'e'},
	{5, 'f'},
	{6, 'g'},
	{7, 'h'},
};

extern unsigned __int64 row8 = 18374686479671623680;
extern unsigned __int64 row7 = row8 >> 8;
extern unsigned __int64 row6 = row7 >> 8;
extern unsigned __int64 row5 = row6 >> 8;
extern unsigned __int64 row4 = row5 >> 8;
extern unsigned __int64 row3 = row4 >> 8;
extern unsigned __int64 row2 = row3 >> 8;
extern unsigned __int64 row1 = row2 >> 8;

extern unsigned __int64 columnH = 9259542123273814144;
extern unsigned __int64 columnA = 72340172838076673;

extern unsigned __int64 FULL = 0xFFFFFFFFFFFFFFFF;
extern unsigned __int64 impossibleBloker = 33090;