// ChessEngine.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include "Board.h"
#include "Magic.h"
#include "MoveGenerator.h"
#include <chrono>
int main()
{
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    GenerateBitboards();
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::cout << "Time difference = " << std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count() << "[ms]" << std::endl;
    //std::cout << "Hello World!\n";
    Board board = Board("8/8/8/8/8/8/8/8 w KQkq - 0 1 ");
    

    
    
    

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
