#include "perft.h"
int perft(Board* board, int depth, int divide)
{
	int nodes = 0;
	int totalNodes = 0;
	if (depth == 0) 
	{	
		return 1;
	}
	std::vector<Move> moves;
	GenerateMoves(board, &moves);
	int stack[4] = { board->whiteCastleKing,board->whiteCastleQueen,board->blackCastleKing,board->blackCastleQueen };
	unsigned __int64 enpassantstack = board->posibleEnPassant;
	for (int i = 0; i < moves.size(); i++) {
		
		//std::cout << '\n';
		//board->display();
		//std::cout << '\n';
		makeMove(board, &moves[i]);
		//board->display();
		//std::cout << '\n';
		int n = perft(board, depth - 1);
		nodes += n;
		if (divide) {
			std::cout << moves[i].piece << ';' << moves[i].toString() << ';' << nodes << std::endl;
			if (divide ==2) std::cout << '\n';
			totalNodes += nodes;
			nodes = 0;
		}
		unMove(board, &moves[i]);
		board->whiteCastleKing = stack[0];
		board->whiteCastleQueen = stack[1];
		board->blackCastleKing = stack[2];
		board->blackCastleQueen = stack[3];
		board->posibleEnPassant = enpassantstack;
		
	}
	if (divide) {
		std::cout << "moves: " << moves.size() << std::endl;
		return totalNodes;
	}
	return nodes;
}

int readfile()
{
	Board board = Board();
	std::ifstream perftfile("perftsuite.txt");
	std::string line = "_";
	int n = 0;
	unsigned long long int total = 0;
	unsigned long long int expectedtotal = 0;
	if (perftfile.is_open()) {
		while (std::getline(perftfile, line))
		{
			int i = 0;
			std::vector<std::string> parts;
			std::string linecopy = line;
			while (!line.empty()) {
				int pos = line.find(" ;");
				parts.push_back(line.substr(0, pos));
				line.erase(0, parts[i].length() + 2);
				i++;
			}
			i--;
			board.setBoard(parts[0]);
			parts[i] = parts[i].erase(0, 3);
			long long int expectedNumber = stoll(parts[i]);
			long long int nodes;
			nodes = perft(&board, parts.size()-1);
			total += nodes;
			expectedtotal += expectedNumber;
			if (expectedNumber == nodes) std::cout << "Pozycja: " << parts[0] << " liczba wezlow : " << expectedNumber<<"/" << nodes << '\n';
			else {
				std::cout << "Bl¹d na pozycji: " << parts[0] << " liczba wezlow: " << expectedNumber << "/" << nodes << '\n';
				n++;
			}
		}
		std::cout << "Liczba bledow: " << n << std::endl;;
		std::cout << "Znalezione wezlow: " << total << "/" << expectedtotal << std::endl;
	}
	return 0;
}
