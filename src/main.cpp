#include <iostream>
#include <stdexcept>
#include <ncurses.h>
#include "Board.h"
#include "AI.h"

void visualizeBoard(othelloBoard b){
    std::cout <<"  ";
    for(int c = 0; c < 8; c++)std::cout << c << " ";
    std::cout << std::endl;
    for(int r = 0; r < 8; r++){
        std::cout << r << " ";
        for(int c = 0; c < 8; c++){
            Cell cur = b.board[r][c];
            if(cur == Cell::White){
                std::cout << "O" << " ";
            }else if(cur == Cell::Black){
                std::cout << "X" << " ";
            }else{
                std::cout << "." << " ";
            }
        }
        std::cout << std::endl;
    }
}
int main(){
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);

    othelloBoard b;
    Cell aiColor = Cell::White;
    Cell current = Cell::Black;
    int cursorX = 0, cursorY = 0;
    MinimaxAI ai;

    while(true){
        clear();

        mvprintw(0, 0, "  0 1 2 3 4 5 6 7");
        for(int r = 0; r < 8; r++){
            mvprintw(r + 1, 0, "%d ", r);
            for(int c = 0; c < 8; c++){
                Cell cur = b.board[r][c];
                char ch = '.';
                if(cur == Cell::White) ch = 'O';
                else if(cur == Cell::Black) ch = 'X';
                mvprintw(r + 1, 2 + c * 2, "%c", ch);
            }
        }

        mvprintw(cursorX + 1, 2 + cursorY * 2, "*");

        mvprintw(10, 0, "%s's turn", current == Cell::Black ? "Black" : "White");
        mvprintw(11, 0, "Arrow keys: move  Enter: place  q: quit");

        refresh();

        if(is_game_over(b)){
            int black = count_color(Cell::Black, b);
            int white = count_color(Cell::White, b);
            mvprintw(12, 0, "Game Over! Black:%d White:%d", black, white);
            if(black > white) mvprintw(13, 0, "Black wins!");
            else if(white > black) mvprintw(13, 0, "White wins!");
            else mvprintw(13, 0, "Draw!");
            refresh();
            getch();
            break;
        }

        if(!has_valid_move(current, b)){
            mvprintw(12, 0, "No moves, skipping...");
            refresh();
            getch();
            current = get_opposite_Color(current);
            continue;
        }


        if(current == aiColor){
            mvprintw(10, 0, "AI thinking...");
            refresh();
            int move = ai.getBestMove(b, aiColor);
            int r = move / 8;
            int c = move % 8;
            apply_move(r, c, aiColor, b);
            current = get_opposite_Color(current);
            continue;
        }

        int key = getch();
        if(key == 'q') break;
        else if(key == KEY_UP)    cursorX = std::max(0, cursorX - 1);
        else if(key == KEY_DOWN)  cursorX = std::min(7, cursorX + 1);
        else if(key == KEY_LEFT)  cursorY = std::max(0, cursorY - 1);
        else if(key == KEY_RIGHT) cursorY = std::min(7, cursorY + 1);
        else if(key == '\n'){
            if(valid_move(cursorX, cursorY, current, b)){
                apply_move(cursorX, cursorY, current, b);
                current = get_opposite_Color(current);
            } else {
                mvprintw(12, 0, "Invalid move!");
                refresh();
            }
        }
    }

    endwin();
    return 0;
}
/*
int main(int, char**){
    std::cout << "Hello, from OthelloAI!\n";
    othelloBoard b;
    visualizeBoard(b);
    Cell current = Cell::Black;
    while(true){
        if(is_game_over(b)){
            int black = count_color(Cell::Black, b);
            int white = count_color(Cell::White, b);
            std::cout << "Game Over! Black: " << black << " White: " << white << std::endl;
            if(black > white) std::cout << "Black wins!" << std::endl;
            else if(white > black) std::cout << "White wins!" << std::endl;
            else std::cout << "Draw!" << std::endl;
            break;
        }

        if(!has_valid_move(current, b)){
            std::cout << "No valid moves, skipping turn." << std::endl;
            current = get_opposite_Color(current);
            continue;
        }

        std::cout << (current == Cell::Black ? "Black" : "White") << "'s turn" << std::endl;
        std::cout << "Where do u wanna place?" << std::endl;
        int x, y;
        std::cin >> x >> y;
        if(!valid_move(x, y, current, b)){
            std::cout << "Invalid move, try again." << std::endl;
        } else {
            apply_move(x, y, current, b);
            current = get_opposite_Color(current);
            visualizeBoard(b);
        }
    }
}
*/