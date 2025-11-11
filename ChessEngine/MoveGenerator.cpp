#include "Magic.h"
#include "MoveGenerator.h"
unsigned __int64 CheckCheks(Board* board)
{	
	unsigned __int64 king;
	unsigned __int64 enemyKnights;
	unsigned __int64 enemyBishops;
	unsigned __int64 enemyRooks;
	unsigned __int64 enemyQueens;
	unsigned __int64 allowedMoves = 0;
	unsigned __int64 attackingPieces = 0;
	unsigned __int64 attackNumber = 0;
	int square = 0;

	if (board->MoveWhite) {
		king = board->whiteKing;
		if (!(king & board->blackAllAttacks)) return FULL;
		square = getBitIndex(king);
		enemyKnights = board->blackKnight;
		enemyBishops = board->blackBishop;
		enemyRooks = board->blackRook;
		enemyQueens = board->blackQueen;

		attackingPieces = WhitePawnAttacks[square] & board->blackPawn;
	}
	else {
		king = board->blackKing;
		if (!(king & board->whiteAllAttacks)) return FULL;
		square = getBitIndex(king);
		enemyKnights = board->whiteKnight;
		enemyBishops = board->whiteBishop;
		enemyRooks = board->whiteRook;
		enemyQueens = board->whiteQueen;

		attackingPieces = BlackPawnAttacks[square] & board->whitePawn;
	}

	attackNumber += __popcnt64(attackingPieces);
	if (attackNumber > 1) return 0;
	else if (attackingPieces) allowedMoves |= attackingPieces;

	attackingPieces = KnightAttacks[square] & enemyKnights;
	attackNumber += __popcnt64(attackingPieces);
	if (attackNumber > 1) return 0;
	else if (attackingPieces) allowedMoves |= attackingPieces;

	unsigned __int64 index = (BishopMasks[square] & board->allPieces)*BishopMagic[square] >> bishopShift;
	attackingPieces = BishopAttacks[square][index] & (enemyBishops | enemyQueens);
	attackNumber += __popcnt64(attackingPieces);
	if (attackNumber > 1) return 0;
	else if (attackingPieces) {
		unsigned __int64 attackerSquare = __popcnt64(attackingPieces);
		unsigned __int64 attackerIndex = ((BishopMasks[attackerSquare] & board->allPieces)*BishopMagic[attackerSquare]) >> bishopShift;
		allowedMoves |= (BishopAttacks[attackerSquare][attackerIndex] & BishopAttacks[square][index]);
		allowedMoves |= attackingPieces; 
	}

	index = (RookMasks[square] & board->allPieces) * RookMagic[square] >> rookShift;
	attackingPieces = RookAttacks[square][index] & (enemyRooks | enemyQueens);
	attackNumber += __popcnt64(attackingPieces);
	if (attackNumber > 1) return 0;
	else if (attackingPieces) {
		unsigned __int64 attackerSquare = __popcnt64(attackingPieces);
		unsigned __int64 attackerIndex = ((RookMasks[attackerSquare] & board->allPieces) * RookMagic[attackerSquare]) >> rookShift;
		allowedMoves |= (RookAttacks[attackerSquare][attackerIndex] & RookAttacks[square][index]);
		allowedMoves |= attackingPieces;
	}

	if (attackNumber == 1) return allowedMoves;
	return FULL;
}
unsigned __int64 CheckSlidingPins(Board* board, unsigned __int64 piece)
{
	unsigned __int64 king;
	unsigned __int64 enemyBishops;
	unsigned __int64 enemyRooks;
	unsigned __int64 enemyQueens;
	if (board->MoveWhite) {
		if (!(piece & board->blackSlidingAttacks)) return FULL;
		king = board->whiteKing;
		enemyBishops = board->blackBishop;
		enemyRooks = board->blackRook;
		enemyQueens = board->blackQueen;
	}
	else
	{
		if (!(piece & board->whiteSlidingAttacks)) return FULL;
		king = board->blackKing;
		enemyBishops = board->whiteBishop;
		enemyRooks = board->whiteRook;
		enemyQueens = board->whiteQueen;
	}
	int kingSquare = getBitIndex(king);
	unsigned __int64 attakers = enemyBishops | enemyQueens;
	if (attakers) {
		unsigned __int64 kingTmp = ((BishopMasks[kingSquare] & (board->allPieces ^ piece)) * BishopMagic[kingSquare]) >> bishopShift;
		kingTmp = BishopAttacks[kingSquare][kingTmp];
		attakers &= kingTmp;
		if (attakers) {
			int enemysquare = getBitIndex(attakers);
			unsigned __int64 enemyTmp = ((BishopMasks[enemysquare] & (board->allPieces ^ piece)) * BishopMagic[enemysquare]) >> bishopShift;
			enemyTmp = BishopAttacks[enemysquare][enemyTmp];
			return (kingTmp & enemyTmp)|attakers;
		}
	}
	attakers = enemyRooks | enemyQueens;

	if (attakers) {
		unsigned __int64 kingTmp = ((RookMasks[kingSquare] & (board->allPieces ^ piece)) * RookMagic[kingSquare]) >> rookShift;
		kingTmp = RookAttacks[kingSquare][kingTmp];
		attakers &= kingTmp;
		if (attakers) {
			int enemysquare = getBitIndex(attakers);
			unsigned __int64 enemyTmp = ((RookMasks[enemysquare] & (board->allPieces ^ piece)) * RookMagic[enemysquare]) >> rookShift;
			enemyTmp = RookAttacks[enemysquare][enemyTmp];
			return (kingTmp & enemyTmp)|attakers;
		}
	}
	return FULL;
}
void GenerateKnightMoves(Board* board, std::vector<Move>* moves,unsigned __int64 legalmoves)
{
	unsigned __int64 knights;
	unsigned __int64 myPieces;
	unsigned __int64 enemyPieces;
	if (board->MoveWhite) {
		knights = board->whiteKnight;
		myPieces = board->whitePieces;
		enemyPieces = board->blackPieces;
	}
	else{
		knights = board->blackKnight;
		myPieces = board->blackPieces;
		enemyPieces = board->whitePieces;
	}
	while (knights) {
		unsigned __int64 piece = knights & (0ULL -knights);
		unsigned __int64 allowedmoves = CheckSlidingPins(board, piece)&legalmoves;
		int square = getBitIndex(piece);
		unsigned __int64 attacks = KnightAttacks[square] & (~myPieces);
		while (attacks) {
			unsigned __int64 dest = attacks & (0ULL - attacks);
			if (dest & enemyPieces) moves->push_back(Move(square, dest, 2, 1));
			else moves->push_back(Move(square, getBitIndex(dest), 2, 0));
			attacks ^= dest;
		}
		knights ^= piece;
	}
}

void GenerateKingMoves(Board* board, std::vector<Move>* moves)
{
	unsigned __int64 attacks = 0;
	unsigned __int64 king = 0;
	unsigned __int64 enemyAttacks = 0;
	unsigned __int64 myPieces = 0;
	unsigned __int64 enemyPieces = 0;
	if (board->MoveWhite) {
		king = board->whiteKing;
		myPieces = board->whitePieces;
		enemyAttacks = board->blackAllAttacks;
		enemyPieces = board->blackPieces;
	}
	else {
		king = board->blackKing;
		myPieces = board->blackPieces;
		enemyAttacks = board->whiteAllAttacks;
		enemyPieces = board->whitePieces;
	}
	int square = getBitIndex(king);
	attacks = KingAttacks[square] & ~(myPieces | enemyAttacks);
	while (attacks) {
		unsigned __int64 attack = attacks & -attacks;
		if (attack & enemyPieces) moves->push_back(Move(square, getBitIndex(attack), 6, 1));
		else moves->push_back(Move(square, getBitIndex(attack), 6, 0));
	}
}

