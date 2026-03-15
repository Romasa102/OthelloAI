#include "Board.h"
#include <algorithm>
#include <stdexcept>


int xs[8] = {0,0,-1,1,-1,-1,1,1};
int ys[8] = {1,-1,0,0,-1,1,-1,1};

Cell get_opposite_Color(Cell currentColor){
    if(currentColor == Cell::Black)return Cell::White; else return Cell::Black;
}
bool in_board(int x,int y){
    if(x >= 8 ||x<0 || y<0||y>= 8)return false;
    return true;
}
bool valid_dir(int x, int y,int xs, int ys, Cell currentColor, othelloBoard b){
    Cell oppositeColor = get_opposite_Color(currentColor);
    int nx = x + xs;
    int ny = y + ys;
    if(!in_board(nx,ny) || b.board[nx][ny]!=oppositeColor)return false;
    while(b.board[nx][ny]==oppositeColor){
        nx+=xs; ny+=ys;
        if(!in_board(nx,ny))break;
    }
    if(in_board(nx, ny) && b.board[nx][ny] == currentColor){
        return true;
    }
    return false;
}
bool valid_move(int x, int y,Cell currentColor, othelloBoard b){
    if(currentColor == Cell::Empty)throw std::invalid_argument("");
    if (b.board[x][y] != Cell::Empty) return false;
    
    Cell oppositeColor = get_opposite_Color(currentColor);
    for(int d = 0; d < 8; d++){
        if(valid_dir(x, y, xs[d], ys[d], currentColor, b))return true;;
    }
    return false;
}
bool apply_move(int x, int y, Cell currentColor, othelloBoard& b){
    if (!valid_move(x, y, currentColor, b)) return false;
    
    Cell oppositeColor = get_opposite_Color(currentColor);
    b.board[x][y]=currentColor;
    for(int d = 0; d < 8; d++){
        if(valid_dir(x, y, xs[d], ys[d], currentColor, b)){
            int nx = x+xs[d];
            int ny = y+ys[d];
            while(b.board[nx][ny]==oppositeColor){
                b.board[nx][ny] = currentColor;
                nx += xs[d];
                ny += ys[d];
            }
        }
    }
    return true;
}
bool has_valid_move(Cell color, othelloBoard b){
    for(int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            if(valid_move(i, j, color, b))return true;
        }
    }
    return false;
}
bool is_game_over(othelloBoard b){
    if(!has_valid_move(Cell::Black, b) && !has_valid_move(Cell::White, b))return true;
    return false;
}
int count_color(Cell color, othelloBoard b){
    int counter = 0;
    for(int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            if(b.board[i][j] == color)counter++;
        }
    }
    return counter;
}