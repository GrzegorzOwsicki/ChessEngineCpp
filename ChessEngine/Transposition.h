#pragma once
#include "Move.h"
#include <memory>
#include <random>
enum nodeTypes { exact, lower, upper, none };

extern unsigned __int64 whiteKingHash[64];
extern unsigned __int64 whiteQueenHash[64];
extern unsigned __int64 whiteRookHash[64];
extern unsigned __int64 whiteBishopHash[64];
extern unsigned __int64 whiteKnightHash[64];
extern unsigned __int64 whitePawnHash[64];

extern unsigned __int64 blackKingHash[64];
extern unsigned __int64 blackQueenHash[64];
extern unsigned __int64 blackRookHash[64];
extern unsigned __int64 blackBishopHash[64];
extern unsigned __int64 blackKnightHash[64];
extern unsigned __int64 blackPawnHash[64];

extern unsigned __int64 whoToMoveHash;
extern unsigned __int64 castleHash[16];
extern unsigned __int64 enpassantHash[8];

class Transposition
{
public:
	Transposition(unsigned __int64 hash = 0, int depth = 0, Move bestmove = Move(0,0,0), int eval = 0, nodeTypes nodeType = none);
	~Transposition();
	unsigned __int64 hash;
	int depth;
	Move bestmove;
	int eval;
	nodeTypes nodeType;
};

unsigned __int64 ZobristHash(Board* board);

void GenerateHashTabels();
bool TTprobe(unsigned __int64 hash, int depth, int alfa, int beta, int& eval, Move& bestMove);
void TTStore(unsigned __int64 hash, int depth, int eval, nodeTypes type, Move bestMove);

extern std::unique_ptr<Transposition[]> TT;

