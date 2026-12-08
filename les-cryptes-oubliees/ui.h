#ifndef UI_H
#define UI_H
#include "game.h"
void ui_init(void);
void ui_close(void);
int ui_read_key(void);
void ui_draw(Game *game);
void ui_message(const char *message);
void ui_inventory(const Game *game);
void ui_game_over(const Game *game);
#endif
