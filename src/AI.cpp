#include "AI.h"
#include <algorithm>
#include <climits>

extern int xs[8];
extern int ys[8];

int pos_score[8][8] = {
    { 5,-1, 2, 2, 2, 2,-1, 5},
    {-1,-2, 0, 0, 0, 0,-2,-1},
    { 2, 0, 0, 0, 0, 0, 0, 2},
    { 2, 0, 0, 0, 0, 0, 0, 2},
    { 2, 0, 0, 0, 0, 0, 0, 2},
    { 2, 0, 0, 0, 0, 0, 0, 2},
    {-1,-2, 0, 0, 0, 0,-2,-1},
    { 5,-1, 2, 2, 2, 2,-1, 5},
};

int MinimaxAI::evaluate(othelloBoard b, Cell myColor) {
    Cell opColor = get_opposite_Color(myColor);
    int score = 0;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (b.board[r][c] == myColor)       score += 1 + pos_score[r][c];
            else if (b.board[r][c] == opColor)  score -= 1 + pos_score[r][c];
        }
    }
    return score;
}

int MinimaxAI::minimax(othelloBoard b, int depth, bool isMaximizing, Cell myColor) {
    if (depth == 0 || is_game_over(b)) return evaluate(b, myColor);

    Cell current = isMaximizing ? myColor : get_opposite_Color(myColor);

    if (!has_valid_move(current, b)) {
        return minimax(b, depth - 1, !isMaximizing, myColor);
    }

    int best = isMaximizing ? INT_MIN : INT_MAX;

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (!valid_move(r, c, current, b)) continue;
            othelloBoard next = b;
            apply_move(r, c, current, next);
            int score = minimax(next, depth - 1, !isMaximizing, myColor);
            if (isMaximizing) best = std::max(best, score);
            else              best = std::min(best, score);
        }
    }
    return best;
}

int MinimaxAI::getBestMove(othelloBoard b, Cell color) {
    int bestScore = INT_MIN;
    int bestR = -1, bestC = -1;

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (!valid_move(r, c, color, b)) continue;
            othelloBoard next = b;
            apply_move(r, c, color, next);
            int score = minimax(next, 2, false, color);
            if (score > bestScore) {
                bestScore = score;
                bestR = r; bestC = c;
            }
        }
    }
    return bestR * 8 + bestC;
}