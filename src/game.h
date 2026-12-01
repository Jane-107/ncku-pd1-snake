#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SNAKE_LEN 1000

// 當前畫面狀態（由組員 B 根據此狀態決定要畫哪一頁 UI）
typedef enum {
    SCREEN_TITLE = 0,   // 開始主選單
    SCREEN_PLAYING,     // 遊戲進行中
    SCREEN_PAUSED,      // 暫停畫面
    SCREEN_GAMEOVER,    // 失敗結算
    SCREEN_WIN          // 過關結算
} ScreenState;

typedef enum {
    CELL_EMPTY = 0,
    CELL_WALL,
    CELL_FOOD,
    CELL_OBSTACLE,
    CELL_BOOSTER
} CellType;

// 音效觸發事件（組員 A 設旗標，組員 B 播音效，兩邊不打架）
typedef enum {
    SFX_NONE = 0,
    SFX_EAT,
    SFX_BOOSTER,
    SFX_HIT,
    SFX_GAMEOVER
} SoundEvent;

typedef struct {
    int width;
    int height;
    int **grid;                 // 動態配置二維地圖 (malloc)
    
    int snake_x[MAX_SNAKE_LEN];
    int snake_y[MAX_SNAKE_LEN];
    int snake_len;
    char direction;
    char next_direction;

    int score;
    int high_score;
    int level;
    int target_score;
    int extra_lives;
    float move_interval;
    float speed_boost_timer;

    ScreenState current_screen;
    SoundEvent pending_sfx;     // 待播放音效
} GameState;

// --- 組員 A 負責 (src/logic.c & src/booster.c) ---
void init_map(GameState *state, int width, int height);
void free_map(GameState *state);
void init_snake(GameState *state);
void handle_input(GameState *state);
void update_snake(GameState *state);

void spawn_item(GameState *state, CellType type);
void apply_random_booster(GameState *state);
void update_booster_timers(GameState *state, float dt);

#endif