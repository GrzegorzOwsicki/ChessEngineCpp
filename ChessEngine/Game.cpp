#include "Game.h"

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
			if (dest & (board->blackPawn | board->posibleEnPassant)) {
				move->capture = 1;
				if (!move->enPassant) board->blackPawn ^= dest;
				else if (move->enPassant == 1) board->blackPawn ^= dest >> 8;
			}
			else if (dest & board->blackKnight) {
				move->capture = 2;
				board->blackKnight ^= dest;
			}
			else if (dest & board->blackBishop) {
				move->capture = 3;
				board->blackBishop ^= dest;
			}
			else if (dest & board->blackRook) {
				move->capture = 4;
				if (move->to == 56) board->blackCastleQueen = false;
				if (move->to == 63) board->blackCastleKing = false;
				board->blackRook ^= dest;
			}
			else if (dest & board->blackQueen) {
				move->capture = 5;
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
				if (move->enPassant == 2) newEnPassant =  pos >> 8;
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
			if (dest & (board->whitePawn | board->posibleEnPassant)) {
				move->capture = 1;
				if (!move->enPassant) board->whitePawn ^= dest;
				else if (move->enPassant == 1) board->whitePawn ^= dest << 8;
			}
			else if (dest & board->whiteKnight) {
				move->capture = 2;
				board->whiteKnight ^= dest;
			}
			else if (dest & board->whiteBishop) {
				move->capture = 3;
				board->whiteBishop ^= dest;
			}
			else if (dest & board->whiteRook) {
				move->capture = 4;
				board->whiteRook ^= dest;
				if (move->to == 7) board->whiteCastleKing = false;
				if (move->to == 0) board->whiteCastleQueen = false;
			}
			else if (dest & board->whiteQueen) {
				move->capture = 5;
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



