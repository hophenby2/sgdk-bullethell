#include "stage.h"

#include "enemies.h"
#include "bullets.h"
#include "boss.h"

void stage_start(ShmupState *state)
{
    state->stageTimer = 0;
    state->scrollY = 0;
    state->warningTimer = 0;
}

static void spawn_wave(ShmupState *state)
{
    switch (state->stageTimer)
    {
        case 120:
            enemies_spawn(state, ENEMY_FAIRY_STRAIGHT, 64, -16, 0, FIX(1), 16, 0);
            enemies_spawn(state, ENEMY_FAIRY_STRAIGHT, 120, -24, 0, FIX(1), 16, 0);
            enemies_spawn(state, ENEMY_FAIRY_STRAIGHT, 176, -16, 0, FIX(1), 16, 0);
            break;

        case 260:
            enemies_spawn(state, ENEMY_FAIRY_AIMED, -16, 40, FIX(1), FIX(1), 20, 0);
            enemies_spawn(state, ENEMY_FAIRY_AIMED, 256, 40, FIX(-1), FIX(1), 20, 0);
            break;

        case 430:
            enemies_spawn(state, ENEMY_FAIRY_RING, 40, -16, 0, FIX(1), 24, 0);
            enemies_spawn(state, ENEMY_FAIRY_RING, 80, -24, 0, FIX(1), 24, 0);
            enemies_spawn(state, ENEMY_FAIRY_RING, 120, -32, 0, FIX(1), 24, 0);
            enemies_spawn(state, ENEMY_FAIRY_RING, 160, -24, 0, FIX(1), 24, 0);
            enemies_spawn(state, ENEMY_FAIRY_RING, 200, -16, 0, FIX(1), 24, 0);
            break;

        case 660:
            enemies_clear(state);
            bullets_clear_enemy(state);
            enemies_spawn(state, ENEMY_MIDBOSS, 120, -32, 0, 0, 220, 0);
            break;

        case 1140:
            enemies_clear(state);
            bullets_clear_enemy(state);
            state->mode = GAME_MODE_BOSS_WARNING;
            state->warningTimer = 120;
            break;
    }
}

void stage_update(ShmupState *state)
{
    if (state->mode == GAME_MODE_STAGE)
    {
        state->stageTimer++;
        spawn_wave(state);
    }
    else if (state->mode == GAME_MODE_BOSS_WARNING)
    {
        if (state->warningTimer > 0)
        {
            state->warningTimer--;
        }
        else
        {
            boss_start(state);
            state->mode = GAME_MODE_BOSS;
        }
    }
}
