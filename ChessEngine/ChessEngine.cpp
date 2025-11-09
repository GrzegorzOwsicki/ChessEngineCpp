// ChessEngine.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include "Board.h"
#include "Magic.h"
int main()
{
    //std::cout << "Hello World!\n";
    Board board = Board("8/8/8/8/8/8/8/8 w KQkq - 0 1 ");
    GenerateBishopBitboards();
    for (int i = 0; i < 64; i++) {
        
        int n = __popcnt64(BishopMasks[i]);
        n = 1ULL << n;
        unsigned __int64 RookBloker;
        for (int x = 0; x < n; x++) {
            RookBloker = GenerateBlocker(BishopMasks[i], x);
            int index = ((RookBloker * BishopMagic[i]) & FULL) >> 54;
            unsigned __int64 attack = BishopAttacks[i][index];
            board.whiteRook = 1ULL << i;
            board.blackBishop = attack;
            board.whiteKing = RookBloker;
            board.updateBoard();
            board.display();
            std::cout << "\n";
        }
        
        
    }
    freeMemory();
    //GenerateRookBitboards();
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
