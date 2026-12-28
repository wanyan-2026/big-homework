#include "../include/game.h"

void game_init(struct Game *g, int size)
{
    g->board_size = size;
    g->current_player = 1;
    g->state = 0;
    g->hoverRow = -1;
    g->hoverCol = -1;
}
