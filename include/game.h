#ifndef GAME_H
#define GAME_H

struct GridPos
{
    int row;
    int col;
};

struct Game
{
    int board_size;     // 对应官方 BOARD_SIZE
    int current_player; // 1 或 2
    int state;          // 0 进行中，1 结束
    int hoverRow;       // 悬停行，step2 用
    int hoverCol;
};

void game_init(struct Game *g, int size);

#endif
