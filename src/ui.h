#ifndef UI_H
#define UI_H

#include "game.h"

void init_ui(void);
void unload_ui(void);
void update_ui_input(GameState *state);              // 處理主選單按鈕點擊、P 鍵暫停、R 鍵重開
void draw_game_screen(const GameState *state, int cell_size); // 負責畫出所有畫面與美編

#endif