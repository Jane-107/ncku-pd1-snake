#include "game.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    srand((unsigned int)time(NULL));

    // 1. 讓玩家在終端機輸入地圖大小（最小 5x5，符合 Basic Part 規定）
    int map_w = 20, map_h = 15;
    printf("Enter map width and height (min 5, e.g., 20 15): ");
    if (scanf("%d %d", &map_w, &map_h) != 2 || map_w < 5 || map_h < 5) {
        map_w = 20;
        map_h = 15;
    }

    // 2. 初始化遊戲狀態（局部變數，零全域變數！）
    GameState state = {0};
    init_map(&state, map_w, map_h);
    init_snake(&state);

    // 3. 開啟 Raylib 視窗並根據地圖格子動態計算視窗大小
    const int cell_size = 30;
    InitWindow(map_w * cell_size, map_h * cell_size + 50, "NCKU PD1 Snake");
    SetTargetFPS(60);

    float move_timer = 0.0f;

    // 4. 主遊戲迴圈
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (!state.is_game_over && !state.is_win) {
            handle_input(&state);
            update_booster_timers(&state, dt);

            move_timer += dt;
            if (move_timer >= state.move_interval) {
                move_timer = 0.0f;
                update_snake(&state);
            }
        }

        // 5. 畫面繪製
        BeginDrawing();
        ClearBackground(BLACK);

        // 畫地圖格子（牆壁、食物、障礙物、道具）
        for (int y = 0; y < state.height; y++) {
            for (int x = 0; x < state.width; x++) {
                Rectangle rect = {
                    (float)(x * cell_size),
                    (float)(y * cell_size),
                    (float)cell_size - 1,
                    (float)cell_size - 1
                };
                if (state.grid[y][x] == CELL_WALL) DrawRectangleRec(rect, DARKGRAY);
                else if (state.grid[y][x] == CELL_FOOD) DrawRectangleRec(rect, RED);
                else if (state.grid[y][x] == CELL_OBSTACLE) DrawRectangleRec(rect, BROWN);
                else if (state.grid[y][x] == CELL_BOOSTER) DrawRectangleRec(rect, GOLD);
            }
        }

        // 畫蛇身
        for (int i = 0; i < state.snake_len; i++) {
            Color c = (i == 0) ? LIME : GREEN;
            DrawRectangle(
                state.snake_x[i] * cell_size,
                state.snake_y[i] * cell_size,
                cell_size - 1,
                cell_size - 1,
                c
            );
        }

        // 畫底部狀態列
        DrawText(
            TextFormat("Score: %d   Lives: %d", state.score, state.extra_lives),
            10,
            map_h * cell_size + 15,
            20,
            RAYWHITE
        );

        EndDrawing();
    }

    // 6. 釋放動態記憶體並關閉視窗
    free_map(&state);
    CloseWindow();
    return 0;
}