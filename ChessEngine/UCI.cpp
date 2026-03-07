#include "UCI.h"



void uciLoop()
{
	std::string input;
	Board board = Board();
	board.repetitionMoves.push_back(ZobristHash(&board));
	
	while (std::getline(std::cin, input)) {
		try{
			if (input == "uci") {
				std::cout << "id name Chess Engine" << std::endl;
				std::cout << "id author Grzegorz Owsicki" << std::endl;
				std::cout << "uciok" << std::endl;
				std::cout.flush();
			}
			else if (input == "isready") {
				std::cout << "readyok" << std::endl;
				std::cout.flush();

			}
			else if (input == "ucinewgame") {
				board.setBoard("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
				board.repetitionMoves.push_back(ZobristHash(&board));
			}
			else if (input.rfind("position", 0) == 0) {
				// position startpos
				// position fen
				// position startpos moves <moves>
				// position fen <fen> moves <moves>
				std::stringstream ss(input);
				std::string part;
				std::vector<Move> moves;
				ss >> part;
				ss >> part;
				if (part == "startpos") {
					board.setBoard("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
					board.repetitionMoves.push_back(ZobristHash(&board));
					if (ss >> part && part == "moves") {
						while (ss >> part)
						{
							Move move = strToMove(&board, part);
							if (move == Move(-1, -1, -1)) {
								std::cout << "info bad move" << std::endl;
								break;
							}
							makeMove(&board, &move);
							board.repetitionMoves.push_back(ZobristHash(&board));
							if (move.piece == 1 || move.capture) board.ireversibleIndex = board.repetitionMoves.size() - 1;
						}
					}
				}
				else if (part == "fen")
				{
					std::string fen;
					for (int i = 0; i < 6; i++)
					{
						ss >> part;
						fen += part + " ";
					}
					board.setBoard(fen);
					board.repetitionMoves.push_back(ZobristHash(&board));
					if (ss >> part && part == "moves") {
						while (ss >> part)
						{
							Move move = strToMove(&board, part);
							if (move == Move(-1, -1, -1)) {
								std::cout << "info bad move" << std::endl;
								break;
							}
							makeMove(&board, &move);
							board.repetitionMoves.push_back(ZobristHash(&board));
							if (move.piece == 1 || move.capture) board.ireversibleIndex = board.repetitionMoves.size() - 1;
						}
					}
				}

			}
			else if (input.rfind("go", 0) == 0) {
				std::stringstream ss(input);
				std::string part;
				int depth = -1;
				ss >> part;
				ss >> part;
				if (part == "depth") ss >> depth;
				else continue;

				Move move = interativeDeepening(&board, depth);
				if (move == Move(0, 0, 0)) {
					std::cout << "bestmove 0000" << std::endl;
					std::cout.flush();
					continue;
				}
				std::cout << "bestmove " << move.toString() << std::endl;
				std::cout.flush();

			}
			else if (input == "display") {
				board.display();
			}
			else if (input == "quit")
			{
				return;
			}
			else if (input.rfind("perft", 0) == 0) {
				std::stringstream ss(input);
				std::string _;
				int n;
				ss >> _;
				ss >> n;
				auto start = std::chrono::high_resolution_clock::now();
				long long int nodes = perft(&board, n, 0);
				std::cout << nodes << std::endl;;
				auto end = std::chrono::high_resolution_clock::now();
				std::chrono::duration<double, std::milli> elapsed = end - start;
				std::cout << "Elapsed time: " << elapsed.count() << " ms\n";
				std::cout << long long int(1000 * (nodes / elapsed.count())) << " pozycji na sekunde" << std::endl;
			}
			else if (input == "test") readfile();
			else if (input == "evaluate") std::cout << evaluate(&board) << std::endl;
		}

		catch (...) {
			std::cout << "info: comand error" << std::endl;
			std::cout.flush();
		}
	}
	

}


Move strToMove(Board* board, std::string input)
{
	//this->posibleEnPassant = 1ULL << (columnsToInt[parts[3][0]]) + ((parts[3][1] - '1') * 8);

	unsigned __int64 from = 1ULL << (columnsToInt[input[0]] + (input[1] - '1') * 8);
	unsigned __int64 to = 1ULL << (columnsToInt[input[2]] + (input[3] - '1') * 8);



	int promotion = 0;
	int piece = 0;
	int capture = 0;
	int enpassant = 0;
	int castle = 0;
	if (input.size() == 5) {
		switch (input[4]) {
		case 'n':
			promotion = 2;
			break;
		case 'b':
			promotion = 3;
			break;
		case 'r':
			promotion = 4;
			break;
		case 'q':
			promotion = 5;
			break;
		default:
			return Move(-1, -1, -1);
		}

	}
	if (board->MoveWhite) {
		if (from & board->whitePawn) {
			piece = 1;
			if (to & board->posibleEnPassant)
			{
				enpassant = 1;
				capture = 1;
			}
			else if (to == from << 16) enpassant = 2;
		}
		else if (from & board->whiteKnight) piece = 2;
		else if (from & board->whiteBishop) piece = 3;
		else if (from & board->whiteRook) piece = 4;
		else if (from & board->whiteQueen) piece = 5;
		else if (from & board->whiteKing)
		{
			if (from & 1ULL << 4 && to & to & 1ULL << 6) {
				if (!(board->allPieces & whiteCastleKingBetween) && !(board->blackAllAttacks & whiteCastleKingSafe) && board->whiteCastleKing) castle = 1;
				else return Move(-1, -1, -1);
			}
			else if (from & 1ULL << 4 && to & to & 1ULL << 2) {
				if (!(board->allPieces & whiteCastleQueenBetween) && !(board->blackAllAttacks & whiteCastleQueenSafe) && board->whiteCastleQueen) castle = 2;
				else return Move(-1, -1, -1);

			}
			piece = 6;
		}
		else return Move(-1, -1, -1);
		if (to & board->blackPieces) capture = indentifyCapture(board,to);
	}
	else {
		if (from & board->blackPawn)
		{
			piece = 1;
			if (to & board->posibleEnPassant)
			{
				enpassant = 1;
				capture = 1;
			}
			else if (to == from >> 16) enpassant = 2;
		}
		else if (from & board->blackKnight) piece = 2;
		else if (from & board->blackBishop) piece = 3;
		else if (from & board->blackRook) piece = 4;
		else if (from & board->blackQueen) piece = 5;
		else if (from & board->blackKing)
		{
			if (from & 1ULL << 60 && to & to & 1ULL << 62) {
				if (!(board->allPieces & blackCastleKingBetween) && !(board->whiteAllAttacks & blackCastleKingSafe) && board->blackCastleKing) castle = 1;
				else return Move(-1, -1, -1);
			}
			else if (from & 1ULL << 60 && to & to & 1ULL << 58) {
				if (!(board->allPieces & blackCastleQueenBetween) && !(board->whiteAllAttacks & blackCastleQueenSafe) && board->blackCastleQueen) castle = 2;
				else return Move(-1, -1, -1);
				 
			}
			piece = 6;
		}
		if (to & board->whitePieces) capture = indentifyCapture(board, to);
	}

	from = _tzcnt_u64(from);
	to = _tzcnt_u64(to);

	return Move(from,to,piece,capture,promotion,enpassant,castle);
}





