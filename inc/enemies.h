#ifndef ENEMIES_H
#define ENEMIES_H

#include "shmup.h"

void enemies_init(ShmupState *state);
void enemies_update(ShmupState *state);
void enemies_spawn(ShmupState *state, EnemyType type, s16 x, s16 y, s16 vx, s16 vy, s16 hp, u8 pattern);
void enemies_clear(ShmupState *state);
u8 enemies_count(const ShmupState *state);

#endif
