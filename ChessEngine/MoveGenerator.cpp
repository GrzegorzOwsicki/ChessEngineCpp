#include "Magic.h"

void GenerateBitboards()
{
	GenerateBishopBitboards();
	GenerateRookBitboards();
	GenerateKnightBitboards();
	GenerateKingBitboards();
	GeneratetWhitePawnBitboards();
	GenerateBlackPawnBitboards();
}