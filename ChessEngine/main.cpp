// ChessEngine.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include "Magic.h"
#include "UCI.h"
#include "Transposition.h"
int main()
{
    GenerateHashTabels();
    GenerateBitboards();
    uciLoop();
    freeMemory();
}
