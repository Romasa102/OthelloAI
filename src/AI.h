#pragma once
#include "Board.h"

class AI {
public:
    virtual int getBestMove(othelloBoard b, Cell color) = 0;
    virtual ~AI() = default;
};

class MinimaxAI : public AI {
public:
    int getBestMove(othelloBoard b, Cell color) override;
private:
    int evaluate(othelloBoard b, Cell myColor);
    int minimax(othelloBoard b, int depth, bool isMaximizing, Cell myColor);
};