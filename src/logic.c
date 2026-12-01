#include "game.h"

void init_map(GameState *state, int width, int height) {
    state->width = width;
    state->height = height;

    // 動態配置二維陣列（直接符合 Pointers 10% 評分規定）
    state->grid = (int **)malloc(height * sizeof(int *));
    for (int y = 0; y < height; y++) {
        state->grid[y] = (int *)malloc(width * sizeof(int));
        for (int x = 0; x < width; x++) {
            // 四周設為牆壁，內部為空地
            if (x == 0 || x == width - 1 || y == 0 || y == height - 1) {
                state->grid[y][x] = CELL_WALL;
            } else {
                state->grid[y][x] = CELL_EMPTY;
            }
        }
    }
}

void free_map(GameState *state) {
    if (state->grid != NULL) {
        for (int y = 0; y < state->height; y++) {
            free(state->grid[y]);
        }
        free(state->grid);
        state->grid = NULL;
    }
}

void init_snake(GameState *state) {
    state->snake_len = 3;
    state->direction = 'd';
    state->next_direction = 'd';
    state->move_interval = 0.2f;
    state->is_game_over = false;
    state->is_win = false;

    for (int i = 0; i < state->snake_len; i++) {
        state->snake_x[i] = (state->width / 2) - i;
        state->snake_y[i] = state->height / 2;
    }
}

void handle_input(GameState *state) {
    // TODO (組員 A): 偵測 WASD 按鍵並更新 state->next_direction（注意防呆不能直接 180 度回頭）
}

void update_snake(GameState *state) {
    // TODO (組員 A): 更新蛇身座標陣列、檢查撞牆/撞障礙物/撞自己、檢查是否吃到食物或道具
}