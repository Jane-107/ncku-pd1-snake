#include "game.h"
#include "ui.h"
#include "audio.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    srand((unsigned int)time(NULL));

    int map_w = 20, map_h = 15;
    printf("Enter map width and height (min 5, e.g., 20 15): ");
    if (scanf("%d %d", &map_w, &map_h) != 2 || map_w < 5 || map_h < 5) {
        map_w = 20;
        map_h = 15;
    }

    GameState state = {0};
    state.current_screen = SCREEN_TITLE;
    init_map(&state, map_w, map_h);
    init_snake(&state);

    const int cell_size = 30;
    InitWindow(map_w * cell_size, map_h * cell_size + 50, "NCKU PD1 Snake");
    SetTargetFPS(60);

    init_ui();
    init_audio();

    float move_timer = 0.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        update_ui_input(&state);

        if (state.current_screen == SCREEN_PLAYING) {
            handle_input(&state);
            update_booster_timers(&state, dt);

            move_timer += dt;
            if (move_timer >= state.move_interval) {
                move_timer = 0.0f;
                update_snake(&state);
            }
        }

        update_audio(&state);

        BeginDrawing();
        draw_game_screen(&state, cell_size);
        EndDrawing();
    }

    unload_audio();
    unload_ui();
    free_map(&state);
    CloseWindow();
    return 0;
}