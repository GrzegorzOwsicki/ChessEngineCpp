#include "Evaluate.h"

int evaluate(Board* board)
{
	
	
	short int wK = __popcnt64(board->whiteKing), 
		wQ = PieceValue(board,board->whiteQueen,true),
		wR = PieceValue(board, board->whiteRook, true),
		wB = PieceValue(board, board->whiteBishop, true),
		wN = PieceValue(board, board->whiteKnight, true),
		wP = PieceValue(board, board->whitePawn, true);
	short int bK = __popcnt64(board->blackKing), 
		bQ = PieceValue(board,board->blackQueen,false),
		bR = PieceValue(board, board->blackRook, false),
		bB = PieceValue(board, board->blackBishop, false),
		bN = PieceValue(board, board->blackKnight, false),
		bP = PieceValue(board, board->blackPawn, false);
	
	
	int positionalValue = 0;
	positionalValue += positionValue(board->whiteQueen, QueenValues);
	positionalValue += positionValue(board->blackQueen, QueenValues);
	positionalValue += positionValue(board->whiteRook , WhiteRookValues);
	positionalValue += positionValue(board->blackRook , BlackRookValues);
	positionalValue += positionValue(board->whiteBishop , WhiteBishopsValues);
	positionalValue += positionValue(board->blackBishop , BlackBishopsValues);
	positionalValue += positionValue(board->whiteKnight , KnightsValues);
	positionalValue += positionValue(board->whiteKnight , KnightsValues);
	positionalValue += positionValue(board->whitePawn , WhitePawnValues);
	positionalValue += positionValue(board->blackPawn, BlackPawnValues);
	positionalValue += positionValue(board->whiteKing, WhiteKingValuesMiddle);
	positionalValue += positionValue(board->blackKing, BlackKingValuesMiddle);

	unsigned __int64 legalmovesWhite = FULL;
	unsigned __int64 legalmovesBlack = FULL;

	if (board->MoveWhite) legalmovesWhite = CheckCheks(board);
	else legalmovesWhite = CheckCheks(board);

	int materialScore = 9*(wQ - bQ) +
		5*(wR - bR) +
		3*(wB + wN - bB - bN) +
		3*(wP - bP);
	int mobility = 0;
	
	mobility += KingMobility(board);
	mobility += RookMobility(board, legalmovesWhite, legalmovesBlack);
	mobility += BishopMobility(board, legalmovesWhite, legalmovesBlack);
	mobility += KnightMobility(board, legalmovesWhite, legalmovesBlack);
	mobility += PawnMobility(board, legalmovesWhite, legalmovesBlack);
	
	int whoToMove = 1;
	if (!board->MoveWhite) whoToMove = -1;

	int development = lightDevelopment(board);

	return (100*materialScore + mobility + positionalValue+development)*whoToMove;
}

int KingMobility(Board* board)
{
	int mobility = 0;
	unsigned __int64 king = board->whiteKing;
	int square = _tzcnt_u16(king);
	unsigned __int64 attacks = KingAttacks[square]&(~board->blackAllAttacks);
	mobility += __popcnt64(attacks);

	king = board->blackKing;
	square = _tzcnt_u16(king);
	attacks = KingAttacks[square] & (~board->blackAllAttacks);
	mobility -= __popcnt64(attacks);
	return mobility;
}

int RookMobility(Board* board, unsigned __int64 whitelegalmoves, unsigned __int64 blacklegalmoves)
{
	int mobility = 0;
	unsigned __int64 rooks = board->whiteRook;
	while (rooks)
	{
		unsigned __int64 rook = rooks & (0ULL - rooks);
		int square = _tzcnt_u64(rook);
		unsigned __int64 allowedmoves = CheckSlidingPins(board, rook, true)& whitelegalmoves;
		unsigned __int64 rooktmp = ((RookMasks[square] & board->allPieces) * RookMagic[square]) >> rookShift;
		rooktmp = RookAttacks[square][rooktmp] & allowedmoves;
		mobility += __popcnt64(rooktmp);
		rooks ^= rook;
	}

	rooks = board->blackRook;
	while (rooks)
	{
		unsigned __int64 rook = rooks & (0ULL - rooks);
		int square = _tzcnt_u64(rook);
		unsigned __int64 allowedmoves = CheckSlidingPins(board, rook, false) & blacklegalmoves;
		unsigned __int64 rooktmp = ((RookMasks[square] & board->allPieces) * RookMagic[square]) >> rookShift;
		rooktmp = RookAttacks[square][rooktmp] & allowedmoves;
		mobility -= __popcnt64(rooktmp);
		rooks ^= rook;
	}
	return mobility;
}

int BishopMobility(Board* board, unsigned __int64 whitelegalmoves, unsigned __int64 blacklegalmoves)
{
	int mobility = 0;
	unsigned __int64 bishops = board->whiteBishop;
	while (bishops)
	{
		unsigned __int64 bishop = bishops & (0ULL - bishops);
		int square = _tzcnt_u64(bishop);
		unsigned __int64 allowedmoves = CheckSlidingPins(board, bishop, true) & whitelegalmoves;
		unsigned __int64 bishoptmp = ((BishopMasks[square] & board->allPieces) * BishopMagic[square]) >> bishopShift;
		bishoptmp = BishopAttacks[square][bishoptmp] & allowedmoves;
		mobility += __popcnt64(bishoptmp);
		bishops ^= bishop;
	}

	bishops = board->blackBishop;
	while (bishops)
	{
		unsigned __int64 bishop = bishops & (0ULL - bishops);
		int square = _tzcnt_u64(bishop);
		unsigned __int64 allowedmoves = CheckSlidingPins(board, bishop, false) & blacklegalmoves;
		unsigned __int64 bishoptmp = ((BishopMasks[square] & board->allPieces) * BishopMagic[square]) >> bishopShift;
		bishoptmp = BishopAttacks[square][bishoptmp] & allowedmoves;
		mobility -= __popcnt64(bishoptmp);
		bishops ^= bishop;
	}
	return mobility;
}

int KnightMobility(Board* board,unsigned __int64 whitelegalmoves, unsigned __int64 blacklegalmoves)
{
	int mobility = 0;
	unsigned __int64 knights = board->whiteKnight;
	while (knights) {
		unsigned __int64 knight = knights & (0ULL - knights);
		int square = _tzcnt_u64(knight);
		unsigned __int64 allowedMoves = CheckSlidingPins(board, knight, true) & whitelegalmoves;
		unsigned __int64 knightattacks = KnightAttacks[square] & allowedMoves;
		mobility += __popcnt64(knightattacks);
		knights ^= knight;
	}
	knights = board->blackKnight;
	while (knights) {
		unsigned __int64 knight = knights & (0ULL - knights);
		int square = _tzcnt_u64(knight);
		unsigned __int64 allowedMoves = CheckSlidingPins(board, knight, false) & blacklegalmoves;
		unsigned __int64 knightattacks = KnightAttacks[square] & allowedMoves;
		mobility -= __popcnt64(knightattacks);
		knights ^= knight;
	}
	
	return mobility;
}

int PawnMobility(Board* board, unsigned __int64 whitelegalmoves, unsigned __int64 blacklegalmoves)
{
	int mobility = 0;
	unsigned __int64 pawns = board->whitePawn;
	unsigned enpassant = row6&board->posibleEnPassant;
	while (pawns)
	{
		unsigned __int64 pawn = pawns & (0ULL - pawns);
		int square = _tzcnt_u64(pawn);
		unsigned __int64 allowedMoves = CheckSlidingPins(board, pawn, true);
		if (!((pawn << 8) & board->allPieces)) {
			unsigned __int64 tmp = pawn << 16;
			if ((pawn & row2) && (!(tmp & board->allPieces)) && (tmp & allowedMoves)) mobility++;
			mobility++;
			if (pawn & row7) mobility += 2;
		}
		unsigned __int64 captures = WhitePawnAttacks[square] & (board->blackPieces | enpassant) & allowedMoves;
		while (captures)
		{
			unsigned __int64 capture = captures & (0ULL - captures);
			if (capture & enpassant) {
				if (CheckEnPassantPin(board, pawn | (capture >> 8))) mobility++;
				else if (!(capture & row8) && (capture & board->blackPieces))mobility++;
				else if (capture & board->blackPieces) mobility += 2;
			}
			captures ^= capture;
		}
		pawns ^= pawn;
	}

	pawns = board->blackPawn;
	enpassant = row3 & board->posibleEnPassant;
	while (pawns)
	{
		unsigned __int64 pawn = pawns & (0ULL - pawns);
		int square = _tzcnt_u64(pawn);
		unsigned __int64 allowedMoves = CheckSlidingPins(board, pawn, false);
		if (!((pawn >> 8) & board->allPieces)) {
			unsigned __int64 tmp = pawn >> 16;
			if ((pawn & row7) && (!(tmp & board->allPieces)) && (tmp & allowedMoves)) mobility--;
			mobility--;
			if (pawn & row2) mobility -= 2;
		}
		unsigned __int64 captures = BlackPawnAttacks[square] & (board->whitePieces | enpassant) & allowedMoves;
		while (captures)
		{
			unsigned __int64 capture = captures & (0ULL - captures);
			if (capture & enpassant) {
				if (CheckEnPassantPin(board, pawn | (capture << 8))) mobility--;
				else if (!(capture & row1) && (capture & board->blackPieces))mobility--;
				else if (capture & board->blackPieces) mobility -= 2;
			}
			captures ^= capture;
		}
		pawns ^= pawn;
	}

	return mobility;
}

int positionValue(unsigned __int64 pieces,  int* valueTable) {
	if (!pieces) return 0;
	int value =0;
	while (pieces)
	{
		unsigned __int64 piece = pieces & (0ULL - pieces);
		int square = _tzcnt_u64(piece);
		value += valueTable[square];
		pieces ^= piece;
	}
	return value;
}

int PieceValue(Board* board, unsigned __int64 pieces, bool White)
{	
	if (!pieces) return 0;
	int value = 0;
	unsigned __int64 enemyAttacks = White ? board->blackAllAttacks : board->whiteAllAttacks;
	unsigned __int64 myAttacks = White ? board->whiteAllAttacks : board->blackAllAttacks;
	while (pieces)
	{
		unsigned __int64 piece = pieces & (0ULL - pieces);
		value += 1;
		if (piece & enemyAttacks) {
			if (piece & myAttacks) value -= 1;
		}
		pieces ^= piece;
			
	}
	return value;
}

int lightDevelopment(Board* board){
	int developmnetBonus = 0;
	unsigned __int64 line = board->whiteBishop & board->whiteKnight;
	line &= row1;
	short int  n = __popcnt64(line);
	developmnetBonus -= n * 100;
	line = board->blackBishop & board->blackKnight;
	line &= row1;
	n = __popcnt64(line);
	developmnetBonus += n * 100;
	unsigned __int64 pieces = board->whiteRook;
	while (pieces)
	{
		unsigned __int64 rook = pieces & (0ULL - pieces);
		line = columns[rook % 8];
		line ^= board->blackAllAttacks | (board->whitePieces^board->whiteRook);
		n = __popcnt64(line);
		developmnetBonus += n * 10;
		pieces ^= rook;
	}
	pieces = board->blackRook;
	while (pieces)
	{
		unsigned __int64 rook = pieces & (0ULL - pieces);
		line = columns[rook % 8];
		line ^= board->whiteAllAttacks | (board->blackPieces ^ board->blackRook);
		n = __popcnt64(line);
		developmnetBonus -= n * 10;
		pieces ^= rook;
	}
	return developmnetBonus;


}
