#pragma once
#include "Utils.h"
#include <memory>
#include <random>
unsigned __int64 MoveNorth(unsigned __int64 pos);
unsigned __int64 MoveSouth(unsigned __int64 pos);
unsigned __int64 MoveEast(unsigned __int64 pos);
unsigned __int64 MoveWest(unsigned __int64 pos);
unsigned __int64 MoveNorthEast(unsigned __int64 pos);
unsigned __int64 MoveSouthEast(unsigned __int64 pos);
unsigned __int64 MoveSouthWest(unsigned __int64 pos);
unsigned __int64 MoveNorthWest(unsigned __int64 pos);
unsigned __int64 GetBishopMask(unsigned __int64 pos);
unsigned __int64 GetBishopAttack(int square, unsigned __int64 bloker);
unsigned __int64 GetRookMask(unsigned __int64 pos);
unsigned __int64 GetRookAttack(int square,unsigned __int64 bloker);
unsigned __int64 GenerateBlocker(unsigned __int64 mask,int index);

void freeMemory();

extern unsigned __int64* RookMasks;
extern unsigned __int64* RookMagic;
extern unsigned __int64* RookAttacks[64];

extern unsigned __int64* BishopMasks;
extern unsigned __int64* BishopMagic;
extern unsigned __int64* BishopAttacks[64];

extern unsigned __int64* KnightAttacks;
extern unsigned __int64* KingAttacks;
extern unsigned __int64* WhitePawnAttacks;
extern unsigned __int64* BlackPawnAttacks;
extern unsigned __int64* between[64];

void GenerateRookBitboards();
void GenerateBishopBitboards();
void GenerateKnightBitboards();
void GenerateKingBitboards();
void GeneratetWhitePawnBitboards();
void GenerateBlackPawnBitboards();
void GenerateBitboards();

void GenerateBetweenTables();