#include "collision.h"

#include "player.h"
#include "boss.h"

static u8 hit_test(s16 ax, s16 ay, u8 ar, s16 bx, s16 by, u8 br)
{
    s16 dx = ax - bx;
    s16 dy = ay - by;
    s16 r = ar + br;
    return (dx * dx + dy * dy) <= (r * r);
}

static void check_player_shots(ShmupState *state)
{
    u8 i, j;

    for (i = 0; i < MAX_PLAYER_SHOTS; i++)
    {
        Bullet *shot = &state->playerShots[i];
        if (!shot->active)
        {
            continue;
        }

        for (j = 0; j < MAX_ENEMIES; j++)
        {
            Enemy *enemy = &state->enemies[j];
            if (enemy->active && hit_test(UNFIX(shot->x), UNFIX(shot->y), shot->radius,
                                          UNFIX(enemy->x), UNFIX(enemy->y), enemy->type == ENEMY_MIDBOSS ? 18 : 8))
            {
                shot->active = FALSE;
                enemy->hp -= 8;
                state->score += 10;
                break;
            }
        }

        if (shot->active && state->boss.active && state->boss.phase != BOSS_PHASE_ENTER && state->boss.phase != BOSS_PHASE_DEATH)
        {
            if (hit_test(UNFIX(shot->x), UNFIX(shot->y), shot->radius, UNFIX(state->boss.x), UNFIX(state->boss.y), 22))
            {
                shot->active = FALSE;
                boss_damage(state, 6);
                state->score += 20;
            }
        }
    }
}

static void check_enemy_bullets(ShmupState *state)
{
    u8 i;
    s16 px;
    s16 py;

    if (state->player.respawnTimer || state->player.invulnerable || state->mode == GAME_MODE_CLEAR || state->mode == GAME_MODE_GAME_OVER)
    {
        return;
    }

    px = UNFIX(state->player.x);
    py = UNFIX(state->player.y);

    for (i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        Bullet *bullet = &state->enemyBullets[i];
        if (bullet->active && hit_test(px, py, PLAYER_RADIUS, UNFIX(bullet->x), UNFIX(bullet->y), bullet->radius))
        {
            bullet->active = FALSE;
            player_hit(state);
            return;
        }
    }
}

void collision_update(ShmupState *state)
{
    if (state->mode != GAME_MODE_STAGE && state->mode != GAME_MODE_BOSS && state->mode != GAME_MODE_BOSS_WARNING)
    {
        return;
    }

    check_player_shots(state);
    check_enemy_bullets(state);
}
