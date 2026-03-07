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

std::map<int, char> promotionToStr = {

	{0 , '\0'},
	{2 , 'n'},
	{3 , 'b'},
	{4 , 'r'},
	{5 , 'q'},
};



unsigned __int64 row8 = 18374686479671623680;
unsigned __int64 row7 = row8 >> 8;
unsigned __int64 row6 = row7 >> 8;
unsigned __int64 row5 = row6 >> 8;
unsigned __int64 row4 = row5 >> 8;
unsigned __int64 row3 = row4 >> 8;
unsigned __int64 row2 = row3 >> 8;
unsigned __int64 row1 = row2 >> 8;

unsigned __int64 columnH = 9259542123273814144;
unsigned __int64 columnA = 72340172838076673;

extern unsigned __int64 columns[8] = { 72340172838076673,72340172838076673 << 1,72340172838076673 << 2,72340172838076673 << 3,72340172838076673 << 4, 72340172838076673 << 5, 72340172838076673 << 6, 72340172838076673 << 7 };

unsigned __int64 FULL = 0xFFFFFFFFFFFFFFFF;
unsigned __int64 impossibleBloker = 33090;

int bishopShift = 54;
int rookShift = 51;

//Rook Castle Masks
unsigned __int64 whiteCastleKingMask = 160;
unsigned __int64 whiteCastleQueenMask = 9;
unsigned __int64 blackCastleKingMask = 11529215046068469760;
unsigned __int64 blackCastleQueenMask = 648518346341351424;

//Mask for space betwwen rook and king
unsigned __int64 whiteCastleKingBetween = 96;
unsigned __int64 whiteCastleQueenBetween = 14;
unsigned __int64 blackCastleKingBetween = 6917529027641081856;
unsigned __int64 blackCastleQueenBetween = 1008806316530991104;

//Squares which king pass durnig castle
unsigned __int64 whiteCastleKingSafe = 112;
unsigned __int64 whiteCastleQueenSafe = 28;
unsigned __int64 blackCastleKingSafe = 8070450532247928832;
unsigned __int64 blackCastleQueenSafe = 2017612633061982208;

long int MATE = 1000000;
int MAXPLY = 30;

