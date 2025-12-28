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
		square = _tzcnt_u64(king);
		enemyKnights = board->blackKnight;
		enemyBishops = board->blackBishop;
		enemyRooks = board->blackRook;
		enemyQueens = board->blackQueen;

		attackingPieces = WhitePawnAttacks[square] & board->blackPawn;
	}
	else {
		king = board->blackKing;
		if (!(king & board->whiteAllAttacks)) return FULL;
		square = _tzcnt_u64(king);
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
		unsigned __int64 attackerSquare = _tzcnt_u64(attackingPieces);
		unsigned __int64 attackerIndex = ((BishopMasks[attackerSquare] & board->allPieces)*BishopMagic[attackerSquare]) >> bishopShift;
		allowedMoves |= (BishopAttacks[attackerSquare][attackerIndex] & BishopAttacks[square][index]);
		allowedMoves |= attackingPieces; 
	}

	index = (RookMasks[square] & board->allPieces) * RookMagic[square] >> rookShift;
	attackingPieces = RookAttacks[square][index] & (enemyRooks | enemyQueens);
	attackNumber += __popcnt64(attackingPieces);
	if (attackNumber > 1) return 0;
	else if (attackingPieces) {
		unsigned __int64 attackerSquare = _tzcnt_u64(attackingPieces);
		unsigned __int64 attackerIndex = ((RookMasks[attackerSquare] & board->allPieces) * RookMagic[attackerSquare]) >> rookShift;
		allowedMoves |= (RookAttacks[attackerSquare][attackerIndex] & RookAttacks[square][index]);
		allowedMoves |= attackingPieces;
	}

	if (attackNumber == 1) return allowedMoves;
	return FULL;
}
unsigned __int64 CheckSlidingPins(Board* board, unsigned __int64 piece,bool whoToMove)
{
	unsigned __int64 king;
	unsigned __int64 enemyBishops;
	unsigned __int64 enemyRooks;
	unsigned __int64 enemyQueens;
	if (whoToMove) {
		if (!(piece & board->blackSlidingAttacks)) 
		{ 
			return FULL; 
		}
		king = board->whiteKing;
		enemyBishops = board->blackBishop;
		enemyRooks = board->blackRook;
		enemyQueens = board->blackQueen;
	}
	else
	{
		if (!(piece & board->whiteSlidingAttacks)) {
			return FULL;
		}
		king = board->blackKing;
		enemyBishops = board->whiteBishop;
		enemyRooks = board->whiteRook;
		enemyQueens = board->whiteQueen;
	}
	int kingSquare = _tzcnt_u64(king);
	int pieceSquare = _tzcnt_u64(piece);
	unsigned __int64 attakers;
	unsigned __int64 kingTmp = ((BishopMasks[kingSquare] & (board->allPieces ^ piece)) * BishopMagic[kingSquare]) >> bishopShift;
	kingTmp = BishopAttacks[kingSquare][kingTmp];
	unsigned __int64 pieceTmp = ((BishopMasks[pieceSquare] & (board->allPieces)) * BishopMagic[pieceSquare]) >> bishopShift;
	pieceTmp = BishopAttacks[pieceSquare][pieceTmp];
	if (kingTmp & piece)
	{
		attakers = enemyBishops | enemyQueens;
		attakers &= kingTmp&pieceTmp;
		if (attakers) {
			int enemysquare = _tzcnt_u64(attakers);
			unsigned __int64 enemyTmp = ((BishopMasks[enemysquare] & (board->allPieces ^ piece)) * BishopMagic[enemysquare]) >> bishopShift;
			enemyTmp = BishopAttacks[enemysquare][enemyTmp];
			return (kingTmp & enemyTmp) | attakers;
		}
	}
	kingTmp = ((RookMasks[kingSquare] & (board->allPieces ^ piece)) * RookMagic[kingSquare]) >> rookShift;
	kingTmp = RookAttacks[kingSquare][kingTmp];
	pieceTmp = ((RookMasks[pieceSquare] & (board->allPieces)) * RookMagic[pieceSquare]) >> rookShift;
	pieceTmp = RookAttacks[pieceSquare][pieceTmp];
	if (kingTmp & piece) {
		attakers = enemyRooks | enemyQueens;
		attakers &= kingTmp&pieceTmp;
		if (attakers) {
			int enemysquare = _tzcnt_u64(attakers);
			unsigned __int64 enemyTmp = ((RookMasks[enemysquare] & (board->allPieces ^ piece)) * RookMagic[enemysquare]) >> rookShift;
			enemyTmp = RookAttacks[enemysquare][enemyTmp];
			return (kingTmp & enemyTmp)|attakers;
		}
	}
	return FULL;
}

bool CheckEnPassantPin(Board* board, unsigned __int64 emptiedSquares)
{
	unsigned __int64 possibleAttackers = 0;
	unsigned __int64 king = 0;
	if (board->MoveWhite) {
		if (!(board->whiteKing & row5)) return true;
		possibleAttackers = (board->blackRook | board->blackQueen) & row5;
		king = board->whiteKing;
	}
	else
	{
		if (!(board->blackKing & row4)) return true;
		possibleAttackers = (board->whiteRook | board->whiteQueen) & row4;
		king = board->blackKing;
	}
	int kingsquare = _tzcnt_u64(king);
	unsigned __int64 tmp = RookMasks[kingsquare] & (board->allPieces ^ emptiedSquares);
	tmp = tmp * RookMagic[kingsquare] >> rookShift;
	tmp = RookAttacks[kingsquare][tmp];
	if(tmp&possibleAttackers) return false;
	return true;
}
void GenerateKnightMoves(Board* board, std::vector<Move>* moves,unsigned __int64 legalmoves,bool quietscence)
{
	unsigned __int64 knights;
	unsigned __int64 myPieces;
	unsigned __int64 enemyPieces;
	int enemykingsquare;
	if (board->MoveWhite) {
		knights = board->whiteKnight;
		myPieces = board->whitePieces;
		enemyPieces = board->blackPieces;
		enemykingsquare = _tzcnt_u64(board->blackKing);
	}
	else{
		knights = board->blackKnight;
		myPieces = board->blackPieces;
		enemyPieces = board->whitePieces;
		enemykingsquare = _tzcnt_u64(board->whiteKing);
	}
	unsigned __int64 possibleChecks = KnightAttacks[enemykingsquare];
	while (knights) {
		unsigned __int64 piece = knights & (0ULL -knights);
		unsigned __int64 cheks;

		unsigned __int64 allowedMoves = CheckSlidingPins(board, piece,board->MoveWhite)&legalmoves;
		if (allowedMoves == 0) {
			knights ^= piece;
			continue;
		}
		int square = _tzcnt_u64(piece);
		
		//unsigned __int64 uncoverline = CheckSlidingPins(board, piece, board->MoveWhite);
		//cheks = possibleChecks | (uncoverline^attacks);
		unsigned __int64 attacks = KnightAttacks[square] & (~myPieces) &allowedMoves;
		
		if (quietscence) attacks &= enemyPieces;
		while (attacks) {
			unsigned __int64 attack = attacks & (0ULL - attacks);
			int dest = _tzcnt_u64(attack);
			//unsigned __int 64check = attack & cheks;
			if (attack & enemyPieces) moves->push_back(Move(square, dest, 2, indentifyCapture(board,attack)));
			else moves->push_back(Move(square, dest, 2, 0));
			attacks ^= attack;
		}
		knights ^= piece;
	}
}

void GenerateKingMoves(Board* board, std::vector<Move>* moves, bool quietscence)
{
	unsigned __int64 attacks = 0;
	unsigned __int64 king = 0;
	unsigned __int64 enemyAttacks = 0;
	unsigned __int64 myPieces = 0;
	unsigned __int64 enemyPieces = 0;
	bool kingCastle = 0;
	bool queenCastle = 0;
	if (board->MoveWhite) {
		king = board->whiteKing;
		myPieces = board->whitePieces;
		enemyAttacks = board->blackAllAttacks;
		enemyPieces = board->blackPieces;
		kingCastle = board->whiteCastleKing;
		queenCastle = board->whiteCastleQueen;
	}
	else {
		king = board->blackKing;
		myPieces = board->blackPieces;
		enemyAttacks = board->whiteAllAttacks;
		enemyPieces = board->whitePieces;
		kingCastle = board->blackCastleKing;
		queenCastle = board->blackCastleQueen;
	}
	//unsigned __int64 uncoverline = CheckSlidingPins(board,king,!board->MoveWhite);
	//unsigned __int64 cheks = uncoverline ^ attacks;
	int square = _tzcnt_u64(king);
	attacks = KingAttacks[square] & ~(myPieces | enemyAttacks);
	if (quietscence) attacks &= enemyPieces;
	while (attacks) {
		unsigned __int64 attack = attacks & (0ULL -attacks);
		int dest = _tzcnt_u64(attack);
		//unsigned __int 64check = attack & cheks;
		if (attack & enemyPieces) moves->push_back(Move(square, dest, 6, indentifyCapture(board, attack)));
		else moves->push_back(Move(square, dest, 6, 0));
		attacks ^= attack;
	}

	if (board->MoveWhite) {
		if (kingCastle && !(board->allPieces & whiteCastleKingBetween) && !(board->blackAllAttacks & whiteCastleKingSafe)) moves->push_back(Move(square, 6, 6, 0, 0, 0, 1));
		if (queenCastle && !(board->allPieces & whiteCastleQueenBetween) && !(board->blackAllAttacks & whiteCastleQueenSafe)) moves->push_back(Move(square, 2, 6, 0, 0, 0, 2));
	}
	if (!board->MoveWhite) {
		if (kingCastle && !(board->allPieces & blackCastleKingBetween) && !(board->whiteAllAttacks & blackCastleKingSafe)) moves->push_back(Move(square, 62, 6, 0, 0, 0, 1));
		if (queenCastle && !(board->allPieces & blackCastleQueenBetween) && !(board->whiteAllAttacks & blackCastleQueenSafe)) moves->push_back(Move(square, 58, 6, 0, 0, 0, 2));
	}
}

void GenerateBishopMoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, int pieceType, bool quietscence)
{
	unsigned __int64 bishops = 0;
	unsigned __int64 enemyPieces = 0;
	unsigned __int64 myPieces = 0;
	int enemykingsquare = 0;
	if (board->MoveWhite) {
		if (pieceType == 3) bishops = board->whiteBishop;
		else bishops = board->whiteQueen;
		myPieces = board->whitePieces;
		enemyPieces = board->blackPieces;
		enemykingsquare = _tzcnt_u64(board->blackKing);
	}
	else {
		if (pieceType ==  3) bishops = board->blackBishop;
		else bishops = board->blackQueen;
		myPieces = board->blackPieces;
		enemyPieces = board->whitePieces;
		enemykingsquare = _tzcnt_u64(board->whiteKing);
	}
	unsigned __int64 possiblechecks = BishopMasks[enemykingsquare] & board->allPieces;
	possiblechecks = (possiblechecks * BishopMagic[enemykingsquare]) >> bishopShift;
	possiblechecks = BishopAttacks[enemykingsquare][possiblechecks];

	while (bishops) {
		unsigned __int64 bishop = bishops & (0ULL-bishops);
		int square = _tzcnt_u64(bishop);
		unsigned __int64 allowedMoves = CheckSlidingPins(board,bishop, board->MoveWhite)&legalmoves;
		unsigned __int64 uncoverline = CheckSlidingPins(board, bishop, !board->MoveWhite);
		unsigned __int64 checks = (uncoverline ^ bishop) | possiblechecks;
		if (allowedMoves == 0) {
			bishops ^= bishop;
			continue;
		}
		//unsigned __int64 uncoverline = CheckSlidingPins(board,king,!board->MoveWhite);
		//unsigned __int64 cheks = uncoverline ^ attacks;
		unsigned __int64 attacks = BishopMasks[square] & board->allPieces;
		attacks = (attacks * BishopMagic[square]) >> bishopShift;
		attacks = BishopAttacks[square][attacks] & (~myPieces) & allowedMoves;
		if (quietscence) attacks &= enemyPieces;
		while (attacks) {
			unsigned __int64 attack = attacks & (0ULL - attacks);
			int dest = _tzcnt_u64(attack);
			//unsigned __int 64check = attack & cheks;
			if (attack & enemyPieces) moves->push_back(Move(square, dest, pieceType, indentifyCapture(board, attack)));
			else moves->push_back(Move(square, dest, pieceType));
			attacks ^= attack;
		}
		bishops ^= bishop;
	}
}

void GenerateRookMoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, int pieceType, bool quietscence)
{
	unsigned __int64 rooks = 0;
	unsigned __int64 enemyPieces = 0;
	unsigned __int64 myPieces = 0;
	if (board->MoveWhite) {
		if(pieceType == 4) rooks = board->whiteRook;
		else rooks = board->whiteQueen;
		myPieces = board->whitePieces;
		enemyPieces = board->blackPieces;
	}
	else {
		if (pieceType == 4) rooks = board->blackRook;
		else rooks = board->blackQueen;
		myPieces = board->blackPieces;
		enemyPieces = board->whitePieces;
	}
	while (rooks) {
		unsigned __int64 rook = rooks & (0ULL - rooks);
		int square = _tzcnt_u64(rook);
		unsigned __int64 allowedMoves = CheckSlidingPins(board, rook, board->MoveWhite) & legalmoves;
		if (allowedMoves == 0) 
		{
			rooks ^= rook;
			continue;
		}
		//unsigned __int64 uncoverline = CheckSlidingPins(board,king,!board->MoveWhite);
		//unsigned __int64 cheks = uncoverline ^ attacks;
		unsigned __int64 attacks = RookMasks[square] & board->allPieces;
		attacks = (attacks * RookMagic[square]) >> rookShift;
		attacks = RookAttacks[square][attacks] & (~myPieces) & allowedMoves;
		if (quietscence) attacks &= enemyPieces;
		while (attacks) {
			unsigned __int64 attack = attacks & (0ULL - attacks);
			int dest = _tzcnt_u64(attack);
			//unsigned __int 64check = attack & cheks;
			if (attack & enemyPieces) moves->push_back(Move(square, dest, pieceType, indentifyCapture(board, attack)));
			else moves->push_back(Move(square, dest, pieceType));
			attacks ^= attack;
		}
		rooks ^= rook;
	}
}

void GenerateQueenMoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, bool quietscence)
{
	GenerateRookMoves(board, moves, legalmoves, 5, quietscence);
	GenerateBishopMoves(board, moves, legalmoves, 5, quietscence);
}

void GenerateWhitePawnmoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, bool quietscence)
{
	unsigned __int64 pawns = board->whitePawn;
	while (pawns)
	{
		unsigned __int64 pawn = pawns & (0ULL - pawns);
		unsigned __int64 allowedMoves = CheckSlidingPins(board, pawn, board->MoveWhite) & legalmoves;
		if (allowedMoves == 0) {
			pawns ^= pawn;
			continue;
		}
		int square = _tzcnt_u64(pawn);
		if (!quietscence) {
			if (!((pawn << 8) & board->allPieces)) {
				unsigned __int64 tmp = pawn << 16;
				int dest = _tzcnt_u64(tmp);
				if ((pawn & row2) && (!(tmp & board->allPieces)) && (tmp & allowedMoves)) moves->push_back(Move(square, dest, 1, 0, 0, 2));
				tmp = pawn << 8;
				dest = _tzcnt_u64(tmp);
				if (tmp & allowedMoves) {
					if (!(tmp & row8)) moves->push_back(Move(square, dest, 1));
					else
					{
						moves->push_back(Move(square, dest, 1, 0, 2));
						moves->push_back(Move(square, dest, 1, 0, 3));
						moves->push_back(Move(square, dest, 1, 0, 4));
						moves->push_back(Move(square, dest, 1, 0, 5));
					}
				}
			}
		}
		unsigned __int64 captures = WhitePawnAttacks[square] & (board->blackPieces | board->posibleEnPassant) & allowedMoves;
		while (captures)
		{
			unsigned __int64 capture = captures & (0ULL - captures);
			if (capture & board->posibleEnPassant) {
				if (CheckEnPassantPin(board, pawn | (capture >> 8))) moves->push_back(Move(square, _tzcnt_u64(capture), 1, 1, 0, 1));
			}
			else if (!(capture & row8) && (capture & board->blackPieces))moves->push_back(Move(square, _tzcnt_u64(capture), 1, indentifyCapture(board, capture)));
			else if (capture & board->blackPieces){
				int takenPiece  = indentifyCapture(board, capture);
				int dest = _tzcnt_u64(capture);
				moves->push_back(Move(square, dest, 1, takenPiece, 2, 0));
				moves->push_back(Move(square, dest, 1, takenPiece, 3, 0));
				moves->push_back(Move(square, dest, 1, takenPiece, 4, 0));
				moves->push_back(Move(square, dest, 1, takenPiece, 5, 0));
			}
			captures ^= capture;
		}
		pawns ^= pawn;
	}
}

void GenerateBlackPawnmoves(Board* board, std::vector<Move>* moves, unsigned __int64 legalmoves, bool quietscence)
{
	unsigned __int64 pawns = board->blackPawn;
	while (pawns)
	{
		unsigned __int64 pawn = pawns & (0ULL - pawns);
		unsigned __int64 allowedMoves = CheckSlidingPins(board, pawn, board->MoveWhite) & legalmoves;
		if (allowedMoves == 0) {
			pawns ^= pawn;
			continue;
		}
		int square = _tzcnt_u64(pawn);
		if (!quietscence) {
			if (!((pawn >> 8) & board->allPieces)) {
				unsigned __int64 tmp = pawn >> 16;
				int dest = _tzcnt_u64(tmp);
				if ((pawn & row7) && (!(tmp & board->allPieces)) && (tmp & allowedMoves)) moves->push_back(Move(square, dest, 1, 0, 0, 2));
				tmp = pawn >> 8;
				dest = _tzcnt_u64(tmp);
				if (tmp & allowedMoves) {
					if (!(tmp & row1)) moves->push_back(Move(square, dest, 1));
					else
					{
						moves->push_back(Move(square, dest, 1, 0, 2));
						moves->push_back(Move(square, dest, 1, 0, 3));
						moves->push_back(Move(square, dest, 1, 0, 4));
						moves->push_back(Move(square, dest, 1, 0, 5));
					}
				}
			}
		}
		unsigned __int64 captures = BlackPawnAttacks[square] & (board->whitePieces|board->posibleEnPassant) & allowedMoves;
		while (captures)
		{
			unsigned __int64 capture = captures & (0ULL - captures);
			if (capture & board->posibleEnPassant) {
				if (CheckEnPassantPin(board, (pawn | (capture << 8)))) moves->push_back(Move(square, _tzcnt_u64(capture), 1, 1, 0, 1));
			}
			else if (!(capture & row1) && (capture & board->whitePieces))moves->push_back(Move(square, _tzcnt_u64(capture), 1, indentifyCapture(board, capture), 0, 0));
			else if (capture&board->whitePieces){
				int takenPiece = indentifyCapture(board, capture);
				int dest = _tzcnt_u64(capture);
				moves->push_back(Move(square, dest, 1, takenPiece, 2, 0));
				moves->push_back(Move(square, dest, 1, takenPiece, 3, 0));
				moves->push_back(Move(square, dest, 1, takenPiece, 4, 0));
				moves->push_back(Move(square, dest, 1, takenPiece, 5, 0));
			}
			captures ^= capture;
		}
		pawns ^= pawn;
	}
}

void GenerateMoves(Board* board, std::vector<Move>* moves)
{	
	unsigned __int64 legalmoves = CheckCheks(board);
	GenerateKingMoves(board, moves);
	if (!legalmoves) return;
	if (board->MoveWhite) {
		GenerateWhitePawnmoves(board, moves,legalmoves);
	}
	else {
		GenerateBlackPawnmoves(board, moves, legalmoves);
	}
	GenerateKnightMoves(board, moves, legalmoves);
	GenerateBishopMoves(board, moves, legalmoves);
	GenerateRookMoves(board, moves, legalmoves);
	GenerateQueenMoves(board, moves, legalmoves);
	
}

void GenerateCaptures(Board* board, std::vector<Move>* moves)
{
	unsigned __int64 legalmoves = CheckCheks(board);
	if (board->MoveWhite) {
		GenerateWhitePawnmoves(board, moves, legalmoves,true);
	}
	else {
		GenerateBlackPawnmoves(board, moves, legalmoves, true);
	}
	GenerateKnightMoves(board, moves, legalmoves,true);
	GenerateBishopMoves(board, moves, legalmoves, true);
	GenerateRookMoves(board, moves, legalmoves, true);
	GenerateQueenMoves(board, moves, legalmoves, true);
	GenerateKingMoves(board, moves, true);
}

