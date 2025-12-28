#include "Game.h"
#include "Transposition.h"
void makeMove(Board* board, Move* move)
{
	unsigned __int64 pos = 1ULL << move->from;
	unsigned __int64 dest = 1ULL << move->to;
	unsigned __int64 newEnPassant = 0;
	if (board->MoveWhite) {
		switch (move->piece)
		{
		case 1:
			board->whitePawn ^= pos;
			switch (move->promotion)
			{
			case 0:
				board->whitePawn ^= dest;
				if (move->enPassant == 2) newEnPassant = pos << 8;
				break;
			case 2:
				board->whiteKnight ^= dest;
				break;
			case 3:
				board->whiteBishop ^= dest;
				break;
			case 4:
				board->whiteRook ^= dest;
				break;
			case 5:
				board->whiteQueen ^= dest;
				break;
			default:
				break;
			}
			break;
		case 2:
			board->whiteKnight ^= (pos | dest);
			break;
		case 3:
			board->whiteBishop ^= (pos | dest);
			break;
		case 4:
			board->whiteRook ^= (pos | dest);
			if (move->from == 7) board->whiteCastleKing = false;
			else if (move->from == 0) board->whiteCastleQueen = false;
			break;
		case 5:
			board->whiteQueen ^= (pos | dest);
			break;
		case 6:
			board->whiteKing ^= (pos | dest);
			if (move->castle == 1) board->whiteRook ^= whiteCastleKingMask;
			else if (move->castle == 2) board->whiteRook ^= whiteCastleQueenMask;;
			board->whiteCastleKing = false;
			board->whiteCastleQueen = false;
			break;
		default:
			break;
		}


		if (move->capture) {
			if (move->capture == 1) {
				if (!move->enPassant) board->blackPawn ^= dest;
				else if (move->enPassant == 1) board->blackPawn ^= dest >> 8;
			}
			else if (move->capture == 2) {
				board->blackKnight ^= dest;
			}
			else if (move->capture == 3) {
				board->blackBishop ^= dest;
			}
			else if (move->capture == 4) {
				if (move->to == 56) board->blackCastleQueen = false;
				if (move->to == 63) board->blackCastleKing = false;
				board->blackRook ^= dest;
			}
			else if (move->capture == 5) {
				board->blackQueen ^= dest;
			}
			//board->blackPieces ^= dest;
		}
		//board->whitePieces ^= pos | dest;
	}
	else
	{
		switch (move->piece)
		{
		case 1:
			board->blackPawn ^= pos;
			switch (move->promotion)
			{
			case 0:
				board->blackPawn ^= dest;
				if (move->enPassant == 2) newEnPassant = pos >> 8;
				break;
			case 2:
				board->blackKnight ^= dest;
				break;
			case 3:
				board->blackBishop ^= dest;
				break;
			case 4:
				board->blackRook ^= dest;
				break;
			case 5:
				board->blackQueen ^= dest;
				break;
			default:
				break;
			}
			break;
		case 2:
			board->blackKnight ^= (pos | dest);
			break;
		case 3:
			board->blackBishop ^= (pos | dest);
			break;
		case 4:
			board->blackRook ^= (pos | dest);
			if (move->from == 63) board->blackCastleKing = false;
			else if (move->from == 56) board->blackCastleQueen = false;
			break;
		case 5:
			board->blackQueen ^= (pos | dest);
			break;
		case 6:
			board->blackKing ^= (pos | dest);
			if (move->castle == 1) board->blackRook ^= blackCastleKingMask;
			else if (move->castle == 2) board->blackRook ^= blackCastleQueenMask;;
			board->blackCastleKing = false;
			board->blackCastleQueen = false;
			break;
		default:
			break;
		}


		if (move->capture) {
			if (move->capture == 1) {
				if (!move->enPassant) board->whitePawn ^= dest;
				else if (move->enPassant == 1) board->whitePawn ^= dest << 8;
			}
			else if (move->capture == 2) {
				board->whiteKnight ^= dest;
			}
			else if (move->capture == 3) {
				board->whiteBishop ^= dest;
			}
			else if (move->capture == 4) {
				board->whiteRook ^= dest;
				if (move->to == 7) board->whiteCastleKing = false;
				if (move->to == 0) board->whiteCastleQueen = false;
			}
			else if (move->capture == 5) {
				board->whiteQueen ^= dest;
			}
			//board->whitePieces ^= dest;
		}
		//board->blackPieces ^= pos | dest;
	}
	board->MoveWhite = !board->MoveWhite;
	//board->allPieces = board->whitePieces | board->blackPieces;
	board->posibleEnPassant = newEnPassant;
	//board->updateAttackTables();
	board->updateBoard();
}

void unMove(Board* board, Move* move)
{
	board->MoveWhite = !board->MoveWhite;
	unsigned __int64 pos = 1ULL << move->from;
	unsigned __int64 dest = 1ULL << move->to;
	if (board->MoveWhite) {
		switch (move->piece)
		{
		case 1:
			board->whitePawn ^= pos;
			switch (move->promotion)
			{
			case 0:
				board->whitePawn ^= dest;
				break;
			case 2:
				board->whiteKnight ^= dest;
				break;
			case 3:
				board->whiteBishop ^= dest;
				break;
			case 4:
				board->whiteRook ^= dest;
				break;
			case 5:
				board->whiteQueen ^= dest;
				break;
			default:
				break;
			}
			break;
		case 2:
			board->whiteKnight ^= (pos | dest);
			break;
		case 3:
			board->whiteBishop ^= (pos | dest);
			break;
		case 4:
			board->whiteRook ^= (pos | dest);
			break;
		case 5:
			board->whiteQueen ^= (pos | dest);
			break;
		case 6:
			board->whiteKing ^= (pos | dest);
			if (move->castle == 1) board->whiteRook ^= whiteCastleKingMask;
			else if (move->castle == 2) board->whiteRook ^= whiteCastleQueenMask;
			break;
		default:
			break;
		}


		switch (move->capture)
		{
		case 1:
			if (!move->enPassant) board->blackPawn ^= dest;
			else if (move->enPassant == 1) board->blackPawn ^= dest >> 8;
			break;
		case 2:
			board->blackKnight ^= dest;
			break;
		case 3:
			board->blackBishop ^= dest;
			break;
		case 4:
			board->blackRook ^= dest;
			break;
		case 5:
			board->blackQueen ^= dest;
			break;
		default:
			break;
		}
	}
	else

	{
		switch (move->piece)
		{
		case 1:
			board->blackPawn ^= pos;
			switch (move->promotion)
			{
			case 0:
				board->blackPawn ^= dest;
				break;
			case 2:
				board->blackKnight ^= dest;
				break;
			case 3:
				board->blackBishop ^= dest;
				break;
			case 4:
				board->blackRook ^= dest;
				break;
			case 5:
				board->blackQueen ^= dest;
				break;
			default:
				break;
			}
			break;
		case 2:
			board->blackKnight ^= (pos | dest);
			break;
		case 3:
			board->blackBishop ^= (pos | dest);
			break;
		case 4:
			board->blackRook ^= (pos | dest);
			break;
		case 5:
			board->blackQueen ^= (pos | dest);
			break;
		case 6:
			board->blackKing ^= (pos | dest);
			if (move->castle == 1) board->blackRook ^= blackCastleKingMask;
			else if (move->castle == 2) board->blackRook ^= blackCastleQueenMask;
			break;
		default:
			break;
		}

		switch (move->capture)
		{
		case 1:
			if (!move->enPassant) board->whitePawn ^= dest;
			else if (move->enPassant == 1) board->whitePawn ^= dest << 8;
			break;
		case 2:
			board->whiteKnight ^= dest;
			break;
		case 3:
			board->whiteBishop ^= dest;
			break;
		case 4:
			board->whiteRook ^= dest;
			break;
		case 5:
			board->whiteQueen ^= dest;
			break;
		default:
			break;
		}

	}
	board->updateBoard();
}

int negaMax(Board* board, int depth, int alfa, int beta, int ply)
{
	if (depth == 0) return quiescence(board, alfa, beta,2,ply);
	std::vector<Move> moves;
	GenerateMoves(board, &moves);
	mvv_lva(&moves);
	int originalAlpha = alfa;
	Move ttMove(0, 0, 0);
	int tteval;
	unsigned __int64 hash = ZobristHash(board);
	if (TTprobe(hash, depth, alfa, beta, tteval, ttMove)) return tteval;
	
	auto it = std::find(moves.begin(), moves.end(), ttMove);
	if (it != moves.end()) std::swap(moves[0], *it);

	if (moves.size() == 0) {
		if (CheckCheks(board) != FULL) return -MATE + ply;
		else return 0;
	}
	int stack[4] = { board->whiteCastleKing,board->whiteCastleQueen,board->blackCastleKing,board->blackCastleQueen };
	unsigned __int64 enpassantstack = board->posibleEnPassant;
	for (int i = 0; i < moves.size(); i++) {
		makeMove(board, &moves[i]);
		int eval = -negaMax(board, depth - 1, -beta, -alfa, ply +1);

		unMove(board, &moves[i]);
		board->whiteCastleKing = stack[0];
		board->whiteCastleQueen = stack[1];
		board->blackCastleKing = stack[2];
		board->blackCastleQueen = stack[3];
		board->posibleEnPassant = enpassantstack;
		if (eval > alfa) 
		{
			alfa = eval;
			ttMove = moves[i];
		}
		if (alfa >= beta) break;
	}
	nodeTypes nodeType;
	if (alfa <= originalAlpha) nodeType = upper;
	else if (alfa >= beta) nodeType = lower;
	else nodeType = exact;
	TTStore(hash, depth, alfa, nodeType, ttMove);
	return alfa;
}

Move movePicker(Board* board, int depth)
{
	std::vector<Move> moves;
	int max = -999999;
	GenerateMoves(board, &moves);
	mvv_lva(&moves);
	Move ttMove(0, 0, 0);
	int tteval;
	unsigned __int64 hash = ZobristHash(board);
	if (TTprobe(hash, depth, 999999,-999999, tteval, ttMove)) return ttMove;
	
	auto it = std::find(moves.begin(), moves.end(), ttMove);
	if (it != moves.end()) std::swap(moves[0], *it);
	
	int stack[4] = { board->whiteCastleKing,board->whiteCastleQueen,board->blackCastleKing,board->blackCastleQueen };
	unsigned __int64 enpassantstack = board->posibleEnPassant;
	if (moves.size() == 0) return Move(-1, -1, -1);

	Move bestmove = moves[0];
	for (int i = 0; i < moves.size(); i++) {
		makeMove(board, &moves[i]);
		int eval = -negaMax(board, depth - 1, -999999, 999999,1);
		if (eval > max)
		{
			max = eval;
			bestmove = moves[i];
		}
		unMove(board, &moves[i]);
		board->whiteCastleKing = stack[0];
		board->whiteCastleQueen = stack[1];
		board->blackCastleKing = stack[2];
		board->blackCastleQueen = stack[3];
		board->posibleEnPassant = enpassantstack;
	}
	TTStore(hash,depth,max,exact,bestmove);
	return bestmove;
}

int quiescence(Board* board, int alfa, int beta, int depth,int ply) {
	std::vector<Move> moves;
	GenerateCaptures(board, &moves);
	mvv_lva(&moves);
	if (moves.size() == 0 || depth == 0) return evaluate(board);
	int tteval = 0;
	Move ttMove = Move(0, 0, 0);
	unsigned int hash = ZobristHash(board);

	auto it = std::find(moves.begin(), moves.end(), ttMove);
	if (it != moves.end()) std::swap(moves[0], *it);

	if (TTprobe(hash, depth, alfa, beta, tteval, ttMove)) return tteval;
	int stack[4] = { board->whiteCastleKing,board->whiteCastleQueen,board->blackCastleKing,board->blackCastleQueen };
	unsigned __int64 enpassantstack = board->posibleEnPassant;
	for (int i = 0; i < moves.size(); i++) {
		makeMove(board, &moves[i]);
		int eval = -quiescence(board, -beta, -alfa, depth - 1,ply+ 1);
		unMove(board, &moves[i]);
		board->whiteCastleKing = stack[0];
		board->whiteCastleQueen = stack[1];
		board->blackCastleKing = stack[2];
		board->blackCastleQueen = stack[3];
		board->posibleEnPassant = enpassantstack;
		if (eval > alfa) alfa = eval;
		if (alfa >= beta) break;
	}
	return alfa;
}

int mvv_lvaTable[6][6] = {
	{0,0,0,0,0,0},
	{6,5,4,3,2,1},
	{12,11,10,9,8,7},
	{18,17,16,15,14,13},
	{24,23,22,21,20,19},
	{30,29,28,27,26,25},
};

void mvv_lva(std::vector<Move>* moves) {
	if (moves->size() == 0) return;
	int i = 1;
	int v = 5;
	int a = 1;
	std::vector<Move> newmoves;
	newmoves.push_back((*moves)[0]);
	while (i < moves->size())
	{
		int x = 0;
		int captureValue = mvv_lvaTable[(*moves)[i].capture][(*moves)[i].piece];
		bool flag = false;
		while (x < newmoves.size()) {
			if (captureValue > mvv_lvaTable[newmoves[x].capture][newmoves[x].piece])
			{
				newmoves.insert(newmoves.begin() + x, (*moves)[i]);
				flag = true;
				break;
			}

			else x++;
		}
		if (!flag) newmoves.push_back((*moves)[i]);
		i++;
	}
	(*moves) = newmoves;
}

Move interativeDeepening(Board* board, int depth) {
	Move bestMove  = Move(0,0,0);
	for (int i = 1; i <= depth; i++) {
		bestMove = movePicker(board, i);
	}
	return bestMove;
}