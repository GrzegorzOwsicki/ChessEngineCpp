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
	board->moves += 1;
	if (move->piece == 1 || move->capture) board->halfmoves = 1;
	else board->halfmoves += 1;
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
	unsigned __int64 hash = ZobristHash(board);
	short int repetition = 0;
	for (int i = board->repetitionMoves.size() - 1; i >= board->ireversibleIndex; i--) {
		if (hash == board->repetitionMoves[i]) 
		{
			repetition += 1;
			if (repetition >= 3) return 0;
		}
	}

	std::vector<Move> moves;
	GenerateMoves(board, &moves);
	if (board->halfmoves > 100) return 0;
	if (moves.size() == 0) {
		if (CheckCheks(board) != FULL) return -MATE + ply;
		else return 0;
	}
	if (depth <= 0) return quiescence(board, alfa, beta, 2, ply);
	mvv_lva(&moves);
	int originalAlpha = alfa;
	Move bestMove(0, 0, 0);
	int tteval;
	
	if (TTprobe(hash, depth, alfa, beta, tteval, bestMove)) return tteval;
	
	auto it = std::find(moves.begin(), moves.end(), bestMove);
	if (it != moves.end()) std::swap(moves[0], *it);

	
	int stack[6] = { board->whiteCastleKing,board->whiteCastleQueen,board->blackCastleKing,board->blackCastleQueen,board->halfmoves,board->ireversibleIndex};
	unsigned __int64 enpassantstack = board->posibleEnPassant;
	for (int i = 0; i < moves.size(); i++) {
		makeMove(board, &moves[i]);
		unsigned __int64 newhash = ZobristHash(board);
		board->repetitionMoves.push_back(newhash);
		if (moves[i].capture || moves[i].piece == 1) board->ireversibleIndex = board->repetitionMoves.size() - 1;
		int eval = -negaMax(board, depth - 1, -beta, -alfa, ply +1);
		board->repetitionMoves.pop_back();
		unMove(board, &moves[i]);
		board->whiteCastleKing = stack[0];
		board->whiteCastleQueen = stack[1];
		board->blackCastleKing = stack[2];
		board->blackCastleQueen = stack[3];
		board->halfmoves = stack[4];
		board->ireversibleIndex = stack[5];
		board->posibleEnPassant = enpassantstack;
		if (eval > alfa) 
		{
			alfa = eval;
			bestMove = moves[i];
		}
		if (alfa >= beta) break;
	}
	nodeTypes nodeType;
	if (alfa <= originalAlpha) nodeType = upper;
	else if (alfa >= beta) nodeType = lower;
	else nodeType = exact;
	TTStore(hash, depth, alfa, nodeType, bestMove);
	return alfa;
}

Move movePicker(Board* board, int depth)
{

	unsigned __int64 hash = ZobristHash(board);
	short int repetition = 0;
	for (int i = board->repetitionMoves.size() - 1; i >= board->ireversibleIndex; i--) {
		if (hash == board->repetitionMoves[i])
		{
			repetition += 1;
			if (repetition >= 3) return Move(0,0,0);
		}
	}
	if (board->halfmoves > 100) return Move(0, 0, 0);
	std::vector<Move> moves;
	int max = -MATE;
	GenerateMoves(board, &moves);
	if (moves.size() == 0) return Move(0, 0, 0);
	mvv_lva(&moves);

	Move ttMove(0, 0, 0);
	int tteval;
	if (TTprobe(hash, depth, -MATE,MATE, tteval, ttMove)) return ttMove;
	
	auto it = std::find(moves.begin(), moves.end(), ttMove);
	if (it != moves.end()) std::swap(moves[0], *it);
	
	int stack[6] = { board->whiteCastleKing,board->whiteCastleQueen,board->blackCastleKing,board->blackCastleQueen,board->halfmoves,board->ireversibleIndex };
	unsigned __int64 enpassantstack = board->posibleEnPassant;
	Move bestmove = moves[0];
	for (int i = 0; i < moves.size(); i++) {
		makeMove(board, &moves[i]);
		unsigned __int64 newhash = ZobristHash(board);
		board->repetitionMoves.push_back(newhash);
		if (moves[i].capture || moves[i].piece == 1) board->ireversibleIndex = board->repetitionMoves.size() - 1;
		int eval = -negaMax(board, depth - 1, -MATE, -max,1);
		board->repetitionMoves.pop_back();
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
		board->halfmoves = stack[4];
		board->ireversibleIndex = stack[5];
		board->posibleEnPassant = enpassantstack;
	}
	TTStore(hash,depth,max,exact,bestmove);
	return bestmove;
}

int quiescence(Board* board, int alfa, int beta, int depth,int ply) {
	unsigned __int64 hash = ZobristHash(board);
	short int repetition = 0;
	for (int i = board->repetitionMoves.size() - 1; i >= board->ireversibleIndex; i--) {
		if (hash == board->repetitionMoves[i])
		{
			repetition += 1;
			if (repetition >= 3) return 0;
		}
	}
	std::vector<Move> moves;
	GenerateCaptures(board, &moves);
	if (board->halfmoves > 100) return 0;
	if (moves.size() == 0 || depth <= 0)
	{
		GenerateMoves(board, &moves);
		if (moves.size() == 0) {
			if (CheckCheks(board) != FULL) return -MATE + ply;
			else return 0;
		}
		else return evaluate(board);

	}
	mvv_lva(&moves);
	int tteval = 0;
	Move ttMove = Move(0, 0, 0);

	auto it = std::find(moves.begin(), moves.end(), ttMove);
	if (it != moves.end()) std::swap(moves[0], *it);

	if (TTprobe(hash, depth, alfa, beta, tteval, ttMove)) return tteval;
	int stack[5] = { board->whiteCastleKing,board->whiteCastleQueen,board->blackCastleKing,board->blackCastleQueen,board->halfmoves };
	unsigned __int64 enpassantstack = board->posibleEnPassant;
	for (int i = 0; i < moves.size(); i++) {
		makeMove(board, &moves[i]);
		int eval = -quiescence(board, -beta, -alfa, depth - 1,ply+ 1);
		unMove(board, &moves[i]);
		board->whiteCastleKing = stack[0];
		board->whiteCastleQueen = stack[1];
		board->blackCastleKing = stack[2];
		board->blackCastleQueen = stack[3];
		board->halfmoves = stack[4];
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
	std::vector<Move> newMoves;
	newMoves.push_back((*moves)[0]);
	while (i < moves->size())
	{
		int x = 0;
		int captureValue = mvv_lvaTable[(*moves)[i].capture][(*moves)[i].piece];
		bool flag = false;
		while (x < newMoves.size()) {
			if (captureValue > mvv_lvaTable[newMoves[x].capture][newMoves[x].piece])
			{
				newMoves.insert(newMoves.begin() + x, (*moves)[i]);
				flag = true;
				break;
			}

			else x++;
		}
		if (!flag) newMoves.push_back((*moves)[i]);
		i++;
	}
	(*moves) = newMoves;
}

Move interativeDeepening(Board* board, int depth) {
	Move bestMove  = Move(0,0,0);
	for (int i = 1; i <= depth; i++) {
		bestMove = movePicker(board, i);
	}
	int eval = negaMax(board, 1, -MATE, MATE, 1);
	if (bestMove == Move(0, 0, 0)) {
		if (CheckCheks(board) != FULL) {
			std::cout << "info score mate 0" << std::endl;
			return bestMove;
		}
		else {
			std::cout << "info score cp 0" << std::endl;
			return bestMove;
		}
	}
	if (abs(eval) >= MATE - 1000) {
		int mate = (MATE - abs(eval) + 1) / 2;
		if (eval > 0) std::cout << "info score mate " << mate << std::endl;
		else std::cout << "info score mate -" << mate << std::endl;
	}
	else {
		std::cout << "info score cp " << eval << std::endl;
	}

	return bestMove;
}