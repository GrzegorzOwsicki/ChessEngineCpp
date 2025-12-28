#include "Magic.h"

unsigned __int64* RookMasks;
unsigned __int64* RookMagic;
unsigned __int64* RookAttacks[64];

unsigned __int64* BishopMasks;
unsigned __int64* BishopMagic;
unsigned __int64* BishopAttacks[64];

unsigned __int64* KnightAttacks;
unsigned __int64* KingAttacks;
unsigned __int64* WhitePawnAttacks;
unsigned __int64* BlackPawnAttacks;
unsigned __int64* between[64];


unsigned __int64 MoveNorth(unsigned __int64 pos)
{
	unsigned __int64 mask = 0;
	if (!(pos & row8)) pos <<= 8;
	while(!(pos & row8)) {
		mask |= pos;
		pos <<= 8;
	}
	return mask&FULL;
}

unsigned __int64 MoveSouth(unsigned __int64 pos)
{
	unsigned __int64 mask = 0;
	if (!(pos & row1)) pos >>= 8;
	while (!(pos & row1)) {
		mask |= pos;
		pos>>= 8;
	}
	return mask & FULL;
}

unsigned __int64 MoveEast(unsigned __int64 pos)
{
	unsigned __int64 mask = 0;
	if (!(pos & columns[7])) pos <<= 1;
	while (!(pos & columns[7])) {
		mask |= pos;
		pos <<= 1;
	}
	return mask & FULL;
}

unsigned __int64 MoveWest(unsigned __int64 pos)
{
	unsigned __int64 mask = 0;
	if (!(pos & columns[0])) pos >>= 1;
	while (!(pos & columns[0])) {
		mask |= pos;
		pos >>= 1;
	}
	return mask & FULL;
}

unsigned __int64 MoveNorthEast(unsigned __int64 pos)
{
	unsigned __int64 mask = 0;
	if (!(pos & (columns[7] | row8))) pos <<= 9;
	while (!(pos & (columns[7] | row8))) {
		mask |= pos;
		pos <<= 9;
	}
	return mask & FULL;
}

unsigned __int64 MoveSouthEast(unsigned __int64 pos)
{
	unsigned __int64 mask = 0;
	if (!(pos & (columns[7] | row1))) pos >>= 7;
	while (!(pos & (columns[7] | row1))) {
		mask |= pos;
		pos >>= 7;
	}
	return mask & FULL;
}

unsigned __int64 MoveSouthWest(unsigned __int64 pos)
{
	unsigned __int64 mask = 0;
	if (!(pos & (columns[0] | row1))) pos >>= 9;
	while (!(pos & (columns[0] | row1))) {
		mask |= pos;
		pos >>= 9;
	}
	return mask & FULL;
}

unsigned __int64 MoveNorthWest(unsigned __int64 pos)
{
	unsigned __int64 mask = 0;
	if (!(pos & (columns[0] | row8))) pos <<= 7;
	while (!(pos & (columns[0] | row8))) {
		mask |= pos;
		pos <<= 7;
	}
	return mask & FULL;
}

unsigned __int64 GetBishopMask(unsigned __int64 pos)
{
	return MoveNorthEast(pos) | MoveSouthEast(pos) | MoveSouthWest(pos) | MoveNorthWest(pos);
}

unsigned __int64 GetBishopAttack(int square, unsigned __int64 bloker)
{
	unsigned __int64 pos = 1ULL << square;
	unsigned __int64 attacks = 0;

	while (!(pos & (row8 | columns[7] | bloker))) {
		pos <<= 9;
		attacks |= pos;
	}

	pos = 1ULL << square;
	while (!(pos & (row1 | columns[7] | bloker))) {
		pos >>= 7;
		attacks |= pos;
	}
	pos = 1ULL << square;
	while (!(pos & (row1 | columns[0] | bloker))) {
		pos >>= 9;
		attacks |= pos;
	}

	pos = 1ULL << square;
	while (!(pos & (row8 | columns[0] | bloker))) {
		pos <<= 7;
		attacks |= pos;
	}
	return attacks & FULL;
}

unsigned __int64 GetRookMask(unsigned __int64 pos)
{
	return MoveNorth(pos) | MoveEast(pos) | MoveSouth(pos) | MoveWest(pos);
}

unsigned __int64 GetRookAttack(int square, unsigned __int64 bloker)
{
	unsigned __int64 pos = 1ULL << square;
	unsigned __int64 attacks = 0;

	while (!(pos & (row8 | bloker))) {
		pos <<= 8;
		attacks |= pos;
	}

	pos = 1ULL << square;
	while (!(pos & (row1 | bloker))) {
		pos >>= 8;
		attacks |= pos;
	}

	pos = 1ULL << square;
	while (!(pos & (columns[7] | bloker))) {
		pos <<= 1;
		attacks |= pos;
	}

	pos = 1ULL << square;
	while (!(pos & (columns[0] | bloker))) {
		pos >>= 1;
		attacks |= pos;
	}
	return attacks & FULL;
}

unsigned __int64 GenerateBlocker(unsigned __int64 mask, int index)
{
	unsigned __int64 blocker = 0;
	int x = 0;
	for (int i = 0; i < 64; i++) {
		if ((1ULL << i) & mask) {
			if ((1ULL << x) & index) {
				blocker |= 1ULL << i;
			}
			x++;
		}
	}
	return blocker;
}

void GenerateRookBitboards()
{
	std::mt19937_64 rng(5731);
	RookMasks = new unsigned __int64[64];
	RookMagic = new unsigned __int64[64];
	auto usedIndex = std::make_unique<unsigned __int64[]>(8192);
	for (int i = 0; i < 64; i++) {
		RookMasks[i] = GetRookMask(1ULL << i);
		int n = __popcnt64(RookMasks[i]);
		n = 1ULL << n;
		auto RookBlokers = std::make_unique<unsigned __int64[]>(4096);
		memset(RookBlokers.get(), 0xFF, 4096 * sizeof(uint64_t));
		for (int x = 0; x < n; x++) RookBlokers[x] = GenerateBlocker(RookMasks[i],x);
		for (int x = 0; x < 1000000; x++) {
			bool Flag = true;
			unsigned __int64 num = rng()&rng()&rng();
			memset(usedIndex.get(), 0xFF, 8192 * sizeof(uint64_t));
			for (int y = 0; y < 4096; y++) {
				if (RookBlokers[y] != FULL) {
					unsigned __int64 index = ((RookBlokers[y] * num) & FULL) >> rookShift;
					unsigned __int64 attack = GetRookAttack(i, RookBlokers[y]);
					if (usedIndex[index] == FULL) {
						usedIndex[index] = attack;
					}
					else if(usedIndex[index] != attack) {
						Flag = false;
						break;
					}
				}
			}
			if (Flag) {
				RookMagic[i] = num;
				RookAttacks[i] = new unsigned __int64[8192];
				for (int y = 0; y < 8192; y++) {
					RookAttacks[i][y] = usedIndex[y];
				}
				break;
			}
		}
	}
}

void GenerateBishopBitboards()
{
	std::mt19937_64 rng(5731);
	BishopMasks = new unsigned __int64[64];
	BishopMagic = new unsigned __int64[64];
	auto usedIndex = std::make_unique<unsigned __int64[]>(1024);
	for (int i = 0; i < 64; i++) {
		BishopMasks[i] = GetBishopMask(1ULL << i);
		int n = __popcnt64(BishopMasks[i]);
		n = 1ULL << n;
		auto BishopBlokers = std::make_unique<unsigned __int64[]>(512);
		memset(BishopBlokers.get(), 0xFF, 512 * sizeof(uint64_t));
		for (int x = 0; x < n; x++) BishopBlokers[x] = GenerateBlocker(BishopMasks[i], x);
		for (int x = 0; x < 1000000; x++) {
			bool Flag = true;
			unsigned __int64 num = rng() & rng() & rng();
			memset(usedIndex.get(), 0xFF, 1024 * sizeof(uint64_t));
			for (int y = 0; y < 512; y++) {
				if (BishopBlokers[y] != FULL) {
					unsigned __int64 index = ((BishopBlokers[y] * num) & FULL) >> bishopShift;
					unsigned __int64 attack = GetBishopAttack(i, BishopBlokers[y]);
					if (usedIndex[index] == FULL) {
						usedIndex[index] = attack;
					}
					else if (usedIndex[index] != attack) {
						Flag = false;
						break;
					}
				}
			}
			if (Flag) {
				BishopMagic[i] = num;
				BishopAttacks[i] = new unsigned __int64[1024];
				for (int y = 0; y < 1024; y++) {
					BishopAttacks[i][y] = usedIndex[y];
				}
				break;
			}
		}
	}
}

void GenerateKnightBitboards()
{
	KnightAttacks = new unsigned __int64[64];
	for (int i = 0; i < 64; i++) {
		unsigned __int64 pos = 1ULL << i;
		unsigned __int64 mask = 0;

		if (!(pos & 18375534216072069891)) mask |= pos << 6;
		if (!(pos & 18446463702556279041)) mask |= pos << 15;
		if (!(pos & 18446603888132915328)) mask |= pos << 17;
		if (!(pos & 18428941609300181184)) mask |= pos << 10;
		if (!(pos & 13889313184910721279)) mask |= pos >> 6;
		if (!(pos & 9259542123273846783)) mask |= pos >> 15;
		if (!(pos & 72340172838141951)) mask |= pos >> 17;
		if (!(pos & 217020518514230271)) mask |= pos >> 10;
		KnightAttacks[i] = mask&FULL;
	}
}

void GenerateKingBitboards()
{
	KingAttacks = new unsigned __int64[64];
	for (int i = 0; i < 64; i++) {
		unsigned __int64 pos = 1ULL << i;
		unsigned __int64 mask = 0;
		if (!(pos & row8)) mask |= pos << 8;
		if (!(pos & row1)) mask |= pos >> 8;
		if (!(pos & columns[0])) mask |= pos >> 1;
		if (!(pos & columns[7])) mask |= pos << 1;
		if (!(pos & (row8 | columns[7]))) mask |= pos << 9;
		if (!(pos & (row1 | columns[7]))) mask |= pos >> 7;
		if (!(pos & (row1 | columns[0]))) mask |= pos >> 9;
		if (!(pos & (row8 | columns[0])))  mask |= pos << 7;
		KingAttacks[i] = mask;
	}
}

void GeneratetWhitePawnBitboards()
{
	WhitePawnAttacks = new unsigned __int64[64];
	for (int i = 0; i < 64; i++) {
		unsigned __int64 pos = 1ULL << i;
		unsigned __int64 mask = 0;
		if (!(pos & (row8))) {
			if (!(pos & columns[7]))  mask |= pos << 9;
			if (!(pos & columns[0]))  mask |= pos << 7;
		}
		WhitePawnAttacks[i] = mask;
	}
}

void GenerateBlackPawnBitboards()
{
	BlackPawnAttacks = new unsigned __int64[64];
	for (int i = 0; i < 64; i++) {
		unsigned __int64 pos = 1ULL << i;
		unsigned __int64 mask = 0;
		if (!(pos & row1)) {
			if (!(pos & columns[7])) mask |= pos >> 7;
			if (!(pos & columns[0]))mask |= pos >> 9;
		}
		BlackPawnAttacks[i] = mask;
	}
}

void GenerateBitboards()
{
	GenerateBishopBitboards();
	GenerateRookBitboards();
	GenerateKnightBitboards();
	GenerateKingBitboards();
	GeneratetWhitePawnBitboards();
	GenerateBlackPawnBitboards();
	GenerateBetweenTables();
}

void GenerateBetweenTables()
{
	for (int i = 0; i < 64; i++) {
		between[i] = new unsigned __int64[64];
		unsigned __int64 ibitmap = 1ULL << i;
		for (int x = 0; x < 64; x++) {
			unsigned __int64 xbitmap = 1ULL << x;
			unsigned __int64 imask = RookMasks[i]&xbitmap;
			unsigned __int64 xmask;
			imask = (imask * RookMagic[i]) >> rookShift;
			imask = RookAttacks[i][imask];
			if (imask&xbitmap) {
				xmask = RookMasks[x] & ibitmap;
				xmask = (xmask * RookMagic[x]) >> rookShift;
				xmask = RookAttacks[x][xmask];
				between[i][x] = (imask & xmask) | xbitmap;
				continue;
			}

			imask = BishopMasks[i] & xbitmap;
			imask = (imask * BishopMagic[i]) >> bishopShift;
			imask = BishopAttacks[i][imask];

			if (imask & xbitmap) {
				xmask = BishopMasks[x] & ibitmap;
				xmask = (xmask * BishopMagic[x]) >> bishopShift;
				xmask = BishopAttacks[x][xmask];
				between[i][x] = (imask & xmask) | xbitmap;
				continue;
			}
			between[i][x] = FULL;
		}
	}
}

void freeMemory() {
	delete[] RookMagic;
	delete[] RookMasks;
	for (int i = 0; i < 64; i++) {
		delete[] RookAttacks[i];
	}
	delete[] BishopMagic;
	delete[] BishopMasks;
	for (int i = 0; i < 64; i++) {
		delete[] BishopAttacks[i];
	}
	delete[] KnightAttacks;
	delete[] KingAttacks;
	delete[] BlackPawnAttacks;
	delete[] WhitePawnAttacks;
	for (int i = 0; i < 64; i++) {
		delete[] between[i];
	}
}
