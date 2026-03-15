#pragma once

enum class Cell { Empty, Black, White };

class othelloBoard{
    public:
        Cell board[8][8];
        othelloBoard(){
            for(int i = 0;i<8;i++)for(int j = 0;j < 8;j++)board[i][j] = Cell::Empty;
            board[3][3] = Cell::White;
            board[3][4] = Cell::Black;
            board[4][3] = Cell::Black;
            board[4][4] = Cell::White;
        }
};

extern int xs[8];
extern int ys[8];

Cell get_opposite_Color(Cell color);
bool in_board(int x, int y);
bool valid_dir(int x, int y, int xs, int ys, Cell color, othelloBoard b);
bool valid_move(int x, int y, Cell color, othelloBoard b);
bool apply_move(int x, int y, Cell color, othelloBoard& b);
bool has_valid_move(Cell color, othelloBoard b);
bool is_game_over(othelloBoard b);
int count_color(Cell color, othelloBoard b);