#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include "Board.h"
#include "Move.h"
#include "Game.h"
#include "perft.h"
#include "Transposition.h"
#include <chrono>

void uciLoop();


Move strToMove(Board* board,std::string input);