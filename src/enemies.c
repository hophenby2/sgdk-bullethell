#include "enemies.h"

#include "bullets.h"

void enemies_init(ShmupState *state)
{
    u8 i;
    for (i = 0; i < MAX_ENEMIES; i++)
    {
        state->enemies[i].active = FALSE;
        state->enemies[i].type = ENEMY_NONE;
        state->enemies[i].timer = 0;
    }
}

void enemies_clear(ShmupState *state)
{
    u8 i;
    for (i = 0; i < MAX_ENEMIES; i++)
    {
        state->enemies[i].active = FALSE;
    }
}

void enemies_spawn(ShmupState *state, EnemyType type, s16 x, s16 y, s16 vx, s16 vy, s16 hp, u8 pattern)
{
    u8 i;
    for (i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *enemy = &state->enemies[i];
        if (!enemy->active)
        {
            enemy->active = TRUE;
            enemy->type = type;
            enemy->x = FIX(x);
            enemy->y = FIX(y);
            enemy->vx = vx;
            enemy->vy = vy;
            enemy->hp = hp;
            enemy->timer = 0;
            enemy->pattern = pattern;
            return;
        }
    }
}

static void update_enemy_fire(ShmupState *state, Enemy *enemy)
{
    s16 x = UNFIX(enemy->x);
    s16 y = UNFIX(enemy->y);
    s16 px = UNFIX(state->player.x);
    s16 py = UNFIX(state->player.y);

    if (enemy->type == ENEMY_FAIRY_STRAIGHT)
    {
        if (enemy->timer == 36 || enemy->timer == 72)
        {
            bullets_spawn_enemy(state, x, y + 8, 0, FIX(2), 4);
        }
    }
    else if (enemy->type == ENEMY_FAIRY_AIMED)
    {
        if ((enemy->timer % 55) == 20)
        {
            bullets_spawn_aimed(state, x, y, px, py, FIX(3), 0);
        }
    }
    else if (enemy->type == ENEMY_FAIRY_RING)
    {
        if ((enemy->timer % 75) == 30)
        {
            bullets_spawn_ring(state, x, y, 10, enemy->timer >> 4, FIX(2));
        }
    }
    else if (enemy->type == ENEMY_MIDBOSS)
    {
        if ((enemy->timer % 60) == 0)
        {
            bullets_spawn_ring(state, x, y, 12, enemy->timer >> 3, FIX(2));
        }
        if ((enemy->timer % 45) == 20)
        {
            bullets_spawn_aimed(state, x, y, px, py, FIX(3), -8);
            bullets_spawn_aimed(state, x, y, px, py, FIX(3), 0);
            bullets_spawn_aimed(state, x, y, px, py, FIX(3), 8);
        }
    }
}

void enemies_update(ShmupState *state)
{
    u8 i;
    for (i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *enemy = &state->enemies[i];
        if (!enemy->active)
        {
            continue;
        }

        enemy->timer++;

        if (enemy->type == ENEMY_MIDBOSS)
        {
            if (UNFIX(enemy->y) < 48)
            {
                enemy->y += FIX(1);
            }
            else if ((enemy->timer & 63) < 32)
            {
                enemy->x += FIX(1);
            }
            else
            {
                enemy->x -= FIX(1);
            }
        }
        else
        {
            enemy->x += enemy->vx;
            enemy->y += enemy->vy;
        }

        update_enemy_fire(state, enemy);

        if (enemy->hp <= 0)
        {
            enemy->active = FALSE;
            state->score += (enemy->type == ENEMY_MIDBOSS) ? 5000 : 500;
        }
        else if (UNFIX(enemy->x) < -24 || UNFIX(enemy->x) > SCREEN_W + 24 || UNFIX(enemy->y) > SCREEN_H + 24)
        {
            enemy->active = FALSE;
        }
    }
}

u8 enemies_count(const ShmupState *state)
{
    u8 i, count = 0;
    for (i = 0; i < MAX_ENEMIES; i++)
    {
        if (state->enemies[i].active) count++;
    }
    return count;
}
