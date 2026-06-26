#include "player.h"

#include "bullets.h"

#define PLAYER_START_X 120
#define PLAYER_START_Y 184
#define PLAYER_SPEED FIX(2)
#define PLAYER_FOCUS_SPEED FIX(1)
#define PLAYER_SHOT_INTERVAL 6

void player_init(ShmupState *state)
{
    state->player.x = FIX(PLAYER_START_X);
    state->player.y = FIX(PLAYER_START_Y);
    state->player.invulnerable = 120;
    state->player.respawnTimer = 0;
    state->player.shotTimer = 0;
}

static void clamp_player(Player *player)
{
    if (UNFIX(player->x) < PLAYFIELD_LEFT) player->x = FIX(PLAYFIELD_LEFT);
    if (UNFIX(player->x) > PLAYFIELD_RIGHT) player->x = FIX(PLAYFIELD_RIGHT);
    if (UNFIX(player->y) < PLAYFIELD_TOP) player->y = FIX(PLAYFIELD_TOP);
    if (UNFIX(player->y) > PLAYFIELD_BOTTOM) player->y = FIX(PLAYFIELD_BOTTOM);
}

void player_update(ShmupState *state, const ShmupInput *input)
{
    s16 speed;

    if (state->mode != GAME_MODE_STAGE && state->mode != GAME_MODE_BOSS && state->mode != GAME_MODE_BOSS_WARNING)
    {
        return;
    }

    if (state->player.respawnTimer > 0)
    {
        state->player.respawnTimer--;
        if (state->player.respawnTimer == 0)
        {
            state->player.x = FIX(PLAYER_START_X);
            state->player.y = FIX(PLAYER_START_Y);
            state->player.invulnerable = 120;
            state->bombs = 3;
        }
        return;
    }

    speed = input->focus_held ? PLAYER_FOCUS_SPEED : PLAYER_SPEED;

    if (input->left_held && !input->right_held) state->player.x -= speed;
    if (input->right_held && !input->left_held) state->player.x += speed;
    if (input->up_held && !input->down_held) state->player.y -= speed;
    if (input->down_held && !input->up_held) state->player.y += speed;

    clamp_player(&state->player);

    if (state->player.invulnerable > 0)
    {
        state->player.invulnerable--;
    }

    if (state->player.shotTimer > 0)
    {
        state->player.shotTimer--;
    }

    if (input->shoot_held && state->player.shotTimer == 0)
    {
        s16 x = UNFIX(state->player.x);
        s16 y = UNFIX(state->player.y);
        bullets_spawn_player(state, x - 5, y - 10);
        bullets_spawn_player(state, x + 5, y - 10);
        state->player.shotTimer = PLAYER_SHOT_INTERVAL;
    }

    if (input->bomb_pressed && state->bombs > 0)
    {
        state->bombs--;
        state->player.invulnerable = 120;
        bullets_clear_enemy(state);
        if (state->boss.active && !state->boss.invulnerable)
        {
            if (state->boss.hp > 50) state->boss.hp -= 50;
            else state->boss.hp = 0;
        }
    }
}

void player_hit(ShmupState *state)
{
    if (state->player.invulnerable || state->player.respawnTimer || state->mode == GAME_MODE_CLEAR)
    {
        return;
    }

    bullets_clear_enemy(state);

    if (state->lives > 0)
    {
        state->lives--;
    }

    if (state->lives == 0)
    {
        state->mode = GAME_MODE_GAME_OVER;
    }
    else
    {
        state->player.respawnTimer = 60;
    }
}
