#ifndef AUDIO_H
#define AUDIO_H

#include "game.h"

void init_audio(void);
void update_audio(GameState *state);
void unload_audio(void);

#endif