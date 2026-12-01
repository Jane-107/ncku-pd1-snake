#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SNAKE_LEN 1000

// 地圖格子狀態
typedef enum {
    CELL_EMPTY = 0,
    CELL_WALL,
    CELL_FOOD,
    CELL_OBSTACLE,
    CELL_BOOSTER
} CellType;

// 核心遊戲狀態（嚴禁全域變數，全部透過指標傳遞）
typedef struct {
    int width;
    int height;
    int **grid;                 // 動態配置二維地圖 (malloc)
    
    int snake_x[MAX_SNAKE_LEN]; // 蛇身 X 座標
    int snake_y[MAX_SNAKE_LEN]; // 蛇身 Y 座標
    int snake_len;
    char direction;             // 'w', 'a', 's', 'd'
    char next_direction;        // 防止單幀內連續按鍵導致回頭撞自己

    int score;
    int level;
    int target_score;
    int extra_lives;
    float move_interval;        // 基礎移動間隔（拍 10 分鐘影片時可現場修改測試！）
    float speed_boost_timer;    // Speed Booster 剩餘秒數

    bool is_game_over;
    bool is_win;
} GameState;

// --- 組員 A 負責實作 (src/logic.c) ---
void init_map(GameState *state, int width, int height);
void free_map(GameState *state);
void init_snake(GameState *state);
void handle_input(GameState *state);
void update_snake(GameState *state);

// --- 組員 B 負責實作 (src/booster.c) ---
void spawn_item(GameState *state, CellType type);
void apply_random_booster(GameState *state);
void update_booster_timers(GameState *state, float dt);

#endif