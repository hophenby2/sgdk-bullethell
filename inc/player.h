#ifndef PLAYER_H
#define PLAYER_H

#include "shmup.h"
#include "input.h"

void player_init(ShmupState *state);
void player_update(ShmupState *state, const ShmupInput *input);
void player_hit(ShmupState *state);

#endif
