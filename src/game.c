#include "game.h"

#include <genesis.h>
#include "input.h"
#include "render.h"
#include "player.h"
#include "bullets.h"
#include "enemies.h"
#include "boss.h"
#include "stage.h"
#include "collision.h"

static ShmupState state;
static ShmupInput input;

static void reset_run(void)
{
    state.frame = 0;
    state.score = 0;
    state.lives = 3;
    state.bombs = 3;
    state.power = 0;
    stage_start(&state);
    player_init(&state);
    bullets_init(&state);
    enemies_init(&state);
    boss_init(&state);
}

void game_init(void)
{
    SYS_disableInts();
    input_init();
    reset_run();
    state.mode = GAME_MODE_TITLE;
    render_init(&state);
    SYS_enableInts();
}

void game_update(void)
{
    input_read(&input);

    if (state.mode == GAME_MODE_TITLE)
    {
        if (input.start_pressed || input.shoot_held)
        {
            reset_run();
            state.mode = GAME_MODE_STAGE;
        }
        render_draw(&state);
        return;
    }

    if (state.mode == GAME_MODE_CLEAR || state.mode == GAME_MODE_GAME_OVER)
    {
        if (input.start_pressed)
        {
            reset_run();
            state.mode = GAME_MODE_STAGE;
        }
        render_draw(&state);
        return;
    }

    if (input.start_pressed)
    {
        if (state.mode == GAME_MODE_PAUSED)
        {
            state.mode = state.previousMode;
        }
        else
        {
            state.previousMode = state.mode;
            state.mode = GAME_MODE_PAUSED;
        }
    }

    if (state.mode != GAME_MODE_PAUSED)
    {
        state.frame++;
        state.scrollY++;

        if (state.mode == GAME_MODE_STAGE || state.mode == GAME_MODE_BOSS_WARNING)
        {
            stage_update(&state);
        }

        player_update(&state, &input);
        enemies_update(&state);
        boss_update(&state);
        bullets_update(&state);
        collision_update(&state);
    }

    render_draw(&state);
}
