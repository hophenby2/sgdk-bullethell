#ifndef BULLETS_H
#define BULLETS_H

#include "shmup.h"

void bullets_init(ShmupState *state);
void bullets_update(ShmupState *state);
void bullets_clear_enemy(ShmupState *state);
void bullets_clear_all(ShmupState *state);
void bullets_spawn_player(ShmupState *state, s16 x, s16 y);
void bullets_spawn_enemy(ShmupState *state, s16 x, s16 y, s16 vx, s16 vy, u8 radius);
void bullets_spawn_ring(ShmupState *state, s16 x, s16 y, u8 count, u8 angleOffset, s16 speed);
void bullets_spawn_aimed(ShmupState *state, s16 x, s16 y, s16 targetX, s16 targetY, s16 speed, s8 spread);
u8 bullets_count_enemy(const ShmupState *state);
u8 bullets_count_player(const ShmupState *state);

#endif
