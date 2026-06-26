#include "bullets.h"

#define OFFSCREEN_MARGIN 16
#define AIM_TABLE_COUNT 8

typedef struct
{
    s16 x;
    s16 y;
} Vec2;

static const Vec2 ring16[16] = {
    { 0, -16 }, { 6, -15 }, { 11, -11 }, { 15, -6 },
    { 16, 0 }, { 15, 6 }, { 11, 11 }, { 6, 15 },
    { 0, 16 }, { -6, 15 }, { -11, 11 }, { -15, 6 },
    { -16, 0 }, { -15, -6 }, { -11, -11 }, { -6, -15 }
};

static Bullet *find_free(Bullet *pool, u8 count)
{
    u8 i;
    for (i = 0; i < count; i++)
    {
        if (!pool[i].active)
        {
            return &pool[i];
        }
    }
    return NULL;
}

void bullets_init(ShmupState *state)
{
    u8 i;
    for (i = 0; i < MAX_PLAYER_SHOTS; i++)
    {
        state->playerShots[i].active = FALSE;
        state->playerShots[i].type = BULLET_PLAYER;
    }
    for (i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        state->enemyBullets[i].active = FALSE;
        state->enemyBullets[i].type = BULLET_ENEMY;
    }
}

void bullets_clear_enemy(ShmupState *state)
{
    u8 i;
    for (i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        state->enemyBullets[i].active = FALSE;
    }
}

void bullets_clear_all(ShmupState *state)
{
    u8 i;
    bullets_clear_enemy(state);
    for (i = 0; i < MAX_PLAYER_SHOTS; i++)
    {
        state->playerShots[i].active = FALSE;
    }
}

void bullets_spawn_player(ShmupState *state, s16 x, s16 y)
{
    Bullet *b = find_free(state->playerShots, MAX_PLAYER_SHOTS);
    if (b != NULL)
    {
        b->active = TRUE;
        b->type = BULLET_PLAYER;
        b->x = FIX(x);
        b->y = FIX(y);
        b->vx = 0;
        b->vy = FIX(-5);
        b->radius = 3;
        b->timer = 0;
    }
}

void bullets_spawn_enemy(ShmupState *state, s16 x, s16 y, s16 vx, s16 vy, u8 radius)
{
    Bullet *b = find_free(state->enemyBullets, MAX_ENEMY_BULLETS);
    if (b != NULL)
    {
        b->active = TRUE;
        b->type = BULLET_ENEMY;
        b->x = FIX(x);
        b->y = FIX(y);
        b->vx = vx;
        b->vy = vy;
        b->radius = radius;
        b->timer = 0;
    }
}

void bullets_spawn_ring(ShmupState *state, s16 x, s16 y, u8 count, u8 angleOffset, s16 speed)
{
    u8 i;
    for (i = 0; i < count; i++)
    {
        u8 idx = (angleOffset + ((u16)i * 16) / count) & 15;
        bullets_spawn_enemy(state, x, y, (ring16[idx].x * speed) >> 4, (ring16[idx].y * speed) >> 4, 4);
    }
}

void bullets_spawn_aimed(ShmupState *state, s16 x, s16 y, s16 targetX, s16 targetY, s16 speed, s8 spread)
{
    s16 dx = targetX - x;
    s16 dy = targetY - y;
    s16 vx;
    s16 vy;
    s16 mag = abs(dx) + abs(dy);

    if (mag < 1)
    {
        mag = 1;
    }

    vx = (dx * speed) / mag;
    vy = (dy * speed) / mag;

    bullets_spawn_enemy(state, x, y, vx + spread, vy, 4);
}

void bullets_update(ShmupState *state)
{
    u8 i;
    Bullet *b;

    for (i = 0; i < MAX_PLAYER_SHOTS; i++)
    {
        b = &state->playerShots[i];
        if (b->active)
        {
            b->x += b->vx;
            b->y += b->vy;
            b->timer++;
            if (UNFIX(b->y) < -OFFSCREEN_MARGIN)
            {
                b->active = FALSE;
            }
        }
    }

    for (i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        b = &state->enemyBullets[i];
        if (b->active)
        {
            b->x += b->vx;
            b->y += b->vy;
            b->timer++;
            if (UNFIX(b->x) < -OFFSCREEN_MARGIN || UNFIX(b->x) > SCREEN_W + OFFSCREEN_MARGIN ||
                UNFIX(b->y) < -OFFSCREEN_MARGIN || UNFIX(b->y) > SCREEN_H + OFFSCREEN_MARGIN)
            {
                b->active = FALSE;
            }
        }
    }
}

u8 bullets_count_enemy(const ShmupState *state)
{
    u8 i, count = 0;
    for (i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (state->enemyBullets[i].active) count++;
    }
    return count;
}

u8 bullets_count_player(const ShmupState *state)
{
    u8 i, count = 0;
    for (i = 0; i < MAX_PLAYER_SHOTS; i++)
    {
        if (state->playerShots[i].active) count++;
    }
    return count;
}
