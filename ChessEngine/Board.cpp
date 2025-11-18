#include "Board.h"
#include "Utils.h"
Board::Board(std::string fen)
{
	this->setBoard(fen);
}

Board::~Board()
{
}

void Board::setBoard(std::string fen)
{
	this->reinit();
	int n = 0;
	std::string parts[6];
	for (int i = 0; i < 6; i++) {
		int pos = fen.find(' ');
		parts[i] = fen.substr(0, pos);
		fen.erase(0,parts[i].length()+1);
	}
	std::string rows[8];
	for (int i = 7; i >= 0; i--) {
		int pos = parts[0].find('/');
		rows[i] = parts[0].substr(0, pos);
		parts[0].erase(0, rows[i].length() + 1);
	}
	for (int i = 0; i < 8; i++) {
		for (int x = 0; x < rows[i].size(); x++) {
			switch (rows[i][x])
			{
			case 'P':
				this->whitePawn |= 1ULL << n;
				break;
			case 'N':
				this->whiteKnight |= 1ULL << n;
				break;
			case 'B':
				this->whiteBishop |= 1ULL << n;
				break;
			case 'R':
				this->whiteRook |= 1ULL << n;
				break;
			case 'Q':
				this->whiteQueen |= 1ULL << n;
				break;
			case 'K':
				this->whiteKing |= 1ULL << n;
				break;
			case 'p':
				this->blackPawn |= 1ULL << n;
				break;
			case 'n':
				this->blackKnight |= 1ULL << n;
				break;
			case 'b':
				this->blackBishop |= 1ULL << n;
				break;
			case 'r':
				this->blackRook |= 1ULL << n;
				break;
			case 'q':
				this->blackQueen |= 1ULL << n;
				break;
			case 'k':
				this->blackKing |= 1ULL << n;
				break;
			default:
				n += rows[i][x] - '0';
				continue;
			}
			n++;
		}
	}
	this->updateBoard();

	if (parts[1] == "w") this->MoveWhite = true;
	else this->MoveWhite = false;

	if (parts[2] != "-") {
		for (int i = 0; i < parts[2].size(); i++) {
			switch (parts[2][i]) {
			case 'K':
				this->whiteCastleKing = true;
				break;
			case 'Q':
				this->whiteCastleQueen = true;
				break;
			case 'k':
				this->blackCastleKing = true;
				break;
			case 'q':
				this->blackCastleQueen = true;
				break;
			}
		}
	}

	if (parts[3] != "-") {
		this->posibleEnPassant = 1ULL << (columnsToInt[parts[3][0]]) + ((parts[3][1] - '1')*8);
	}
	else posibleEnPassant = 0;

	this->halfmoves = std::stoi(parts[4]);
	this->moves = std::stoi(parts[5]);
}

void Board::reinit()
{
	this->whitePawn = 0;
	this->whiteKnight = 0;
	this->whiteBishop = 0;
	this->whiteRook = 0;
	this->whiteQueen = 0;
	this->whiteKing = 0;
	this->whitePieces = 0;
	this->whiteSlidingAttacks = 0;
	this->whiteAllAttacks = 0;

	this->blackPawn = 0;
	this->blackKnight = 0;
	this->blackBishop = 0;
	this->blackRook = 0;
	this->blackQueen = 0;
	this->blackKing = 0;
	this->blackPieces = 0;
	this->blackSlidingAttacks = 0;
	this->blackAllAttacks = 0;

	this->allPieces = 0;

	this->posibleEnPassant = 0;

	this->whiteCastleQueen = false;
	this->whiteCastleKing = false;
	this->blackCastleQueen = false;
	this->blackCastleKing = false;

	this->MoveWhite = true;

	this->halfmoves = 0;
	this->moves = 0;

	for (int i = 0; i < 64; i++)this->boardtable[i] = '.';
}

void Board::updateBoard()
{
	// used for display slows down engine heavily
	/*
	for (int i = 0; i < 64; i++) {
		unsigned __int64 pos = 1ULL << i;
		if (this->whitePawn & pos) this->boardtable[i] = 'P';
		else if (this->whiteKnight & pos) this->boardtable[i] = 'N';
		else if (this->whiteBishop & pos) this->boardtable[i] = 'B';
		else if (this->whiteRook & pos) this->boardtable[i] = 'R';
		else if (this->whiteQueen & pos) this->boardtable[i] = 'Q';
		else if (this->whiteKing & pos) this->boardtable[i] = 'K';
		else if (this->blackPawn & pos) this->boardtable[i] = 'p';
		else if (this->blackKnight & pos) this->boardtable[i] = 'n';
		else if (this->blackBishop & pos) this->boardtable[i] = 'b';
		else if (this->blackRook & pos) this->boardtable[i] = 'r';
		else if (this->blackQueen & pos) this->boardtable[i] = 'q';
		else if (this->blackKing & pos) this->boardtable[i] = 'k';
		else this->boardtable[i] = '.'
	}*/

	this->whitePieces = this->whitePawn | this->whiteKnight | this->whiteBishop | this->whiteRook | this->whiteQueen | this->whiteKing;
	this->blackPieces = this->blackPawn | this->blackKnight | this->blackBishop | this->blackRook | this->blackQueen | this->blackKing;
	this->allPieces = this->whitePieces | this->blackPieces;

	this->updateAttackTables();
}

void Board::display()
{
	for (int i = 0; i < 64; i++) {
		std::cout << this->boardtable[i] << ' ';
		if (i % 8 == 7) std::cout << '\n';
	}
}

void Board::updateAttackTables()
{
	
	unsigned __int64 piece = 0;
	unsigned __int64 attacktable = 0;
	int square = 0;
	
	unsigned __int64 pieces = (this->whiteBishop | this->whiteQueen);
	while (pieces)
	{
		piece = pieces & (0ULL - pieces);
		square = _tzcnt_u64(piece);
		unsigned __int64 index = (BishopMasks[square] & (this->allPieces^this->blackKing)) * BishopMagic[square] >> bishopShift;
		attacktable |= BishopAttacks[square][index];
		pieces ^= piece;
	}
	pieces = (this->whiteRook | this->whiteQueen);
	while (pieces)
	{
		piece = pieces & (0ULL - pieces);
		square = _tzcnt_u64(piece);
		unsigned __int64 index = (RookMasks[square] & (this->allPieces ^ this->blackKing)) * RookMagic[square] >> rookShift;
		unsigned __int64 at = RookAttacks[square][index];
		attacktable |= at;
		pieces ^= piece;
	}
	this->whiteSlidingAttacks = attacktable;
	pieces = this->whitePawn;
	while (pieces)
	{
		piece = pieces & (0ULL - pieces);
		square = _tzcnt_u64(piece);
		attacktable |= WhitePawnAttacks[square];
		pieces ^= piece;
	}
	pieces = this->whiteKnight;
	while (pieces)
	{
		piece = pieces & (0ULL - pieces);
		square = _tzcnt_u64(piece);
		attacktable |= KnightAttacks[square];
		pieces ^= piece;
	}
	if (this->whiteKing) {
		square = _tzcnt_u64(this->whiteKing);
		attacktable |= KingAttacks[square];
	}
	this->whiteAllAttacks = attacktable;
	
	
	attacktable = 0;
	pieces = (this->blackBishop | this->blackQueen);
	while (pieces)
	{
		piece = pieces & (0ULL - pieces);
		square = _tzcnt_u64(piece);
		unsigned __int64 index = (BishopMasks[square] & (this->allPieces ^ this->whiteKing)) * BishopMagic[square] >> bishopShift;
		attacktable |= BishopAttacks[square][index];
		pieces ^= piece;
	}
	pieces = (this->blackRook | this->blackQueen);
	while (pieces)
	{
		piece = pieces & (0ULL - pieces);
		square = _tzcnt_u64(piece);
		unsigned __int64 index = (RookMasks[square] & (this->allPieces^ this->whiteKing)) * RookMagic[square] >> rookShift;
		attacktable |= RookAttacks[square][index];
		pieces ^= piece;
	}
	this->blackSlidingAttacks = attacktable;
	pieces = this->blackPawn;
	while (pieces)
	{
		piece = pieces & (0ULL - pieces);
		square = _tzcnt_u64(piece);
		attacktable |= BlackPawnAttacks[square];
		pieces ^= piece;
	}
	pieces = this->blackKnight;
	while (pieces)
	{
		piece = pieces & (0ULL - pieces);
		square = _tzcnt_u64(piece);
		attacktable |= KnightAttacks[square];
		pieces ^= piece;
	}
	if (this->blackKing) {
		square = _tzcnt_u64(this->blackKing);
		attacktable |= KingAttacks[square];
	}
	this->blackAllAttacks = attacktable;
}
