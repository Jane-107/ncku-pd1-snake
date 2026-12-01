#include "audio.h"

void init_audio(void) {
    InitAudioDevice();
    // TODO (組員 B): 在 assets/ 放入音效檔後使用 LoadSound("assets/eat.wav") 載入
}

void update_audio(GameState *state) {
    // 檢查組員 A 是否觸發了音效事件，播放後重置旗標
    if (state->pending_sfx != SFX_NONE) {
        // TODO (組員 B): 根據 SFX_EAT / SFX_BOOSTER / SFX_GAMEOVER 呼叫 PlaySound(...)
        state->pending_sfx = SFX_NONE;
    }
}

void unload_audio(void) {
    // TODO (組員 B): 呼叫 UnloadSound(...) 釋放音效記憶體
    CloseAudioDevice();
}