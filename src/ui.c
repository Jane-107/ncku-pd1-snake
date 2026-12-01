#include "ui.h"

void init_ui(void) {
    // TODO (組員 B): 之後若要載入自製圖片 (LoadTexture) 或字型 (LoadFont) 寫在這裡
}

void unload_ui(void) {
    // TODO (組員 B): 程式結束前呼叫 UnloadTexture / UnloadFont 釋放資源
}

void update_ui_input(GameState *state) {
    // TODO (組員 B): 實作開始按鈕點擊、按 Enter 開始、按 P 暫停、Game Over 時按 R 重開
    if (state->current_screen == SCREEN_TITLE && IsKeyPressed(KEY_ENTER)) {
        state->current_screen = SCREEN_PLAYING;
    }
}

void draw_game_screen(const GameState *state, int cell_size) {
    ClearBackground(BLACK);

    if (state->current_screen == SCREEN_TITLE) {
        // TODO (組員 B): 美化標題畫面、加入遊戲規則與道具圖例說明
        DrawText("NCKU PD1 SNAKE", 120, 140, 40, LIME);
        DrawText("Press ENTER to Start", 160, 220, 20, RAYWHITE);
        return;
    }

    // 1. 畫地圖格子（組員 B 可將色塊升級為圓角矩形、漸層或貼圖）
    for (int y = 0; y < state->height; y++) {
        for (int x = 0; x < state->width; x++) {
            Rectangle rect = {
                (float)(x * cell_size),
                (float)(y * cell_size),
                (float)cell_size - 1,
                (float)cell_size - 1
            };
            if (state->grid[y][x] == CELL_WALL) DrawRectangleRec(rect, DARKGRAY);
            else if (state->grid[y][x] == CELL_FOOD) DrawRectangleRec(rect, RED);
            else if (state->grid[y][x] == CELL_OBSTACLE) DrawRectangleRec(rect, BROWN);
            else if (state->grid[y][x] == CELL_BOOSTER) DrawRectangleRec(rect, GOLD);
        }
    }

    // 2. 畫蛇身（組員 B 可幫蛇頭加上眼睛、舌頭或方向貼圖）
    for (int i = 0; i < state->snake_len; i++) {
        Color c = (i == 0) ? LIME : GREEN;
        DrawRectangle(
            state->snake_x[i] * cell_size,
            state->snake_y[i] * cell_size,
            cell_size - 1,
            cell_size - 1,
            c
        );
    }

    // 3. 畫底部狀態列與結束覆蓋面板
    DrawText(
        TextFormat("Score: %d   Lives: %d", state->score, state->extra_lives),
        10,
        state->height * cell_size + 15,
        20,
        RAYWHITE
    );

    if (state->current_screen == SCREEN_GAMEOVER) {
        DrawRectangle(0, 0, state->width * cell_size, state->height * cell_size, Fade(BLACK, 0.7f));
        DrawText("GAME OVER", 180, 180, 40, RED);
    }
}