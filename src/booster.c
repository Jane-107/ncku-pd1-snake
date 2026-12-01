#include "game.h"

void spawn_item(GameState *state, CellType type) {
    // TODO (組員 B): 使用 rand() 找一個 CELL_EMPTY 且不在蛇身上的座標，放入 type（食物/障礙物/道具）
}

void apply_random_booster(GameState *state) {
    // TODO (組員 B): 使用 rand() % 3 隨機觸發以下三種效果之一：
    // 0: Speed Booster（暫時加快移動速度）
    // 1: Size Reducer（縮短蛇身 2~3 格，最低保留 2 格）
    // 2: Extra Life（state->extra_lives++）
}

void update_booster_timers(GameState *state, float dt) {
    // TODO (組員 B): 倒數 speed_boost_timer，歸零時恢復原本速度
}