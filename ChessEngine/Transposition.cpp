#include "Transposition.h"

Transposition::Transposition(unsigned __int64 hash, int depth, Move bestmove, int eval, nodeTypes nodeType) :hash(hash),
depth(depth),
bestmove(bestmove),
eval(eval),
nodeType(nodeType){}

Transposition::~Transposition(){}

unsigned __int64 whiteKingHash[64];
unsigned __int64 whiteQueenHash[64];
unsigned __int64 whiteRookHash[64];
unsigned __int64 whiteBishopHash[64];
unsigned __int64 whiteKnightHash[64];
unsigned __int64 whitePawnHash[64];

unsigned __int64 blackKingHash[64];
unsigned __int64 blackQueenHash[64];
unsigned __int64 blackRookHash[64];
unsigned __int64 blackBishopHash[64];
unsigned __int64 blackKnightHash[64];
unsigned __int64 blackPawnHash[64];

unsigned __int64 whoToMoveHash;
unsigned __int64 castleHash[16];
unsigned __int64 enpassantHash[8];


size_t tt_bytes = 256ULL * 1024 * 1024;
size_t entry_size = sizeof(Transposition);
size_t TT_size = tt_bytes / entry_size;
std::unique_ptr<Transposition[]> TT = std::make_unique<Transposition[]>(TT_size);

unsigned __int64 ZobristHash(Board* board)
{
	unsigned __int64 hash = 0ULL;
	unsigned __int64 pieces = board->whiteKing;
	while (pieces) {
		unsigned __int64 piece = pieces&(0ULL - pieces);
		hash ^= whiteKingHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->whiteQueen;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= whiteQueenHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->whiteRook;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= whiteRookHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->whiteBishop;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= whiteBishopHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->whiteKnight;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= whiteKnightHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->whitePawn;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= whitePawnHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}

	pieces = board->blackKing;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= blackKingHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->blackQueen;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= blackQueenHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->blackRook;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= blackRookHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->blackBishop;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= blackBishopHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->blackKnight;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= blackKnightHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}
	pieces = board->blackPawn;
	while (pieces) {
		unsigned __int64 piece = pieces & (0ULL - pieces);
		hash ^= blackPawnHash[_tzcnt_u64(piece)];
		pieces ^= piece;
	}

	if (!board->MoveWhite) 
	{
		hash ^= whoToMoveHash; 
		if (board->posibleEnPassant && 
			(WhitePawnAttacks[_tzcnt_u64(board->posibleEnPassant)] & board->blackPawn))
			hash ^= enpassantHash[_tzcnt_u64(board->posibleEnPassant) & 7];
	}
	else if (board->posibleEnPassant 
		&& (BlackPawnAttacks[_tzcnt_u64(board->posibleEnPassant)] & board->whitePawn))
		hash ^= enpassantHash[_tzcnt_u64(board->posibleEnPassant)&7];
	
	short int castleindex = board->whiteCastleKing << 0 |
		board->whiteCastleQueen << 1 |
		board->blackCastleKing << 2 |
		board->blackCastleQueen << 3;

	hash ^= castleHash[castleindex];

	return hash;
}

void GenerateHashTabels()
{
	std::mt19937_64 rng(5731);
	for (int i = 0; i < 64; i++)
	{	
		whiteKingHash[i] = rng();
		whiteQueenHash[i] = rng();
		whiteRookHash[i] = rng();
		whiteBishopHash[i] = rng();
		whiteKnightHash[i] = rng();
		whitePawnHash[i] = rng();

		blackKingHash[i] = rng();
		blackQueenHash[i] = rng();
		blackRookHash[i] = rng();
		blackBishopHash[i] = rng();
		blackKnightHash[i] = rng();
		blackPawnHash[i] = rng();
	}
	whoToMoveHash = rng();
	for (int i = 0; i < 16; i++) castleHash[i] = rng();
	for (int i = 0; i < 8; i++) enpassantHash[i] = rng();
}

bool TTprobe(unsigned __int64 hash, int depth, int alfa, int beta, int& eval, Move& bestMove)
{
	size_t index = hash & (TT_size - 1);
	Transposition& transposition = TT[index];

	if (transposition.nodeType == none) return false;

	if (hash == transposition.hash) {
		bestMove = transposition.bestmove;
		if (transposition.depth >= depth) {
			eval = transposition.eval;
			switch (transposition.nodeType)
			{
			case exact:
				return true;
				break;
			case lower:
				if (transposition.eval >= beta) {
					return true;
				}
				break;
			case upper:
				if (transposition.eval <= alfa) {
					return true;
				}
				break;
			default:
				break;
			}
		}
	}
	return false;
}

void TTStore(unsigned __int64 hash, int depth, int eval, nodeTypes type, Move bestMove) {
	size_t index = hash & (TT_size - 1);
	if (depth >= TT[index].depth || hash != TT[index].hash) TT[index] = Transposition(hash, depth, bestMove, eval, type);
}
