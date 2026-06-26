#ifndef BOSS_H
#define BOSS_H

#include "shmup.h"

void boss_init(ShmupState *state);
void boss_start(ShmupState *state);
void boss_update(ShmupState *state);
void boss_damage(ShmupState *state, s16 damage);

#endif
