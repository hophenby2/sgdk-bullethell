#include "boss.h"

#include "bullets.h"

static void set_phase(Boss *boss, BossPhase phase, s16 hp)
{
    boss->phase = phase;
    boss->hp = hp;
    boss->maxHp = hp;
    boss->phaseTimer = 0;
    boss->invulnerable = 45;
}

void boss_init(ShmupState *state)
{
    state->boss.active = FALSE;
    state->boss.phase = BOSS_PHASE_NONE;
    state->boss.x = FIX(120);
    state->boss.y = FIX(-48);
    state->boss.hp = 0;
    state->boss.maxHp = 0;
    state->boss.timer = 0;
    state->boss.phaseTimer = 0;
    state->boss.invulnerable = 0;
    state->boss.angle = 0;
}

void boss_start(ShmupState *state)
{
    boss_init(state);
    state->boss.active = TRUE;
    state->boss.phase = BOSS_PHASE_ENTER;
    state->boss.hp = 1;
    state->boss.maxHp = 1;
    state->boss.invulnerable = 120;
    bullets_clear_enemy(state);
}

static void boss_next_phase(ShmupState *state)
{
    bullets_clear_enemy(state);

    switch (state->boss.phase)
    {
        case BOSS_PHASE_ENTER:
            set_phase(&state->boss, BOSS_PHASE_NON1, 300);
            break;
        case BOSS_PHASE_NON1:
            set_phase(&state->boss, BOSS_PHASE_SPELL1, 450);
            break;
        case BOSS_PHASE_SPELL1:
            set_phase(&state->boss, BOSS_PHASE_NON2, 350);
            break;
        case BOSS_PHASE_NON2:
            set_phase(&state->boss, BOSS_PHASE_FINAL, 600);
            break;
        case BOSS_PHASE_FINAL:
            state->boss.phase = BOSS_PHASE_DEATH;
            state->boss.phaseTimer = 0;
            state->boss.invulnerable = 255;
            break;
        default:
            break;
    }
}

static void boss_move_idle(Boss *boss)
{
    if ((boss->phaseTimer & 127) < 64)
    {
        boss->x += FIX(1);
    }
    else
    {
        boss->x -= FIX(1);
    }

    if (UNFIX(boss->x) < 72) boss->x = FIX(72);
    if (UNFIX(boss->x) > 176) boss->x = FIX(176);
}

static void boss_fire_non1(ShmupState *state)
{
    Boss *boss = &state->boss;
    s16 x = UNFIX(boss->x);
    s16 y = UNFIX(boss->y) + 12;
    s16 px = UNFIX(state->player.x);
    s16 py = UNFIX(state->player.y);

    if ((boss->phaseTimer % 54) == 10)
    {
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), -12);
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), -6);
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), 0);
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), 6);
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), 12);
    }

    if ((boss->phaseTimer % 96) == 40)
    {
        bullets_spawn_ring(state, x, y, 12, boss->angle, FIX(2));
        boss->angle++;
    }
}

static void boss_fire_spell1(ShmupState *state)
{
    Boss *boss = &state->boss;
    s16 x = UNFIX(boss->x);
    s16 y = UNFIX(boss->y) + 10;
    u8 a = boss->angle & 15;

    if ((boss->phaseTimer % 7) == 0)
    {
        bullets_spawn_ring(state, x, y, 4, a, FIX(2));
        bullets_spawn_ring(state, x, y, 4, a + 8, FIX(3));
        boss->angle++;
    }
}

static void boss_fire_non2(ShmupState *state)
{
    Boss *boss = &state->boss;
    s16 x = UNFIX(boss->x) + (((boss->phaseTimer / 45) & 1) ? 18 : -18);
    s16 y = UNFIX(boss->y) + 14;
    s16 px = UNFIX(state->player.x);
    s16 py = UNFIX(state->player.y);

    if ((boss->phaseTimer % 36) == 6)
    {
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), -16);
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), -8);
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), 0);
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), 8);
        bullets_spawn_aimed(state, x, y, px, py, FIX(3), 16);
    }
}

static void boss_fire_final(ShmupState *state)
{
    Boss *boss = &state->boss;
    s16 x = UNFIX(boss->x);
    s16 y = UNFIX(boss->y) + 12;
    s16 px = UNFIX(state->player.x);
    s16 py = UNFIX(state->player.y);

    if ((boss->phaseTimer % 6) == 0)
    {
        bullets_spawn_ring(state, x, y, 5, boss->angle, FIX(2));
        boss->angle += 2;
    }

    if ((boss->phaseTimer % 90) == 30)
    {
        bullets_spawn_aimed(state, x, y, px, py, FIX(4), -10);
        bullets_spawn_aimed(state, x, y, px, py, FIX(4), 0);
        bullets_spawn_aimed(state, x, y, px, py, FIX(4), 10);
    }
}

void boss_update(ShmupState *state)
{
    Boss *boss = &state->boss;

    if (!boss->active)
    {
        return;
    }

    boss->timer++;
    boss->phaseTimer++;
    if (boss->invulnerable > 0) boss->invulnerable--;

    if (boss->phase == BOSS_PHASE_ENTER)
    {
        if (UNFIX(boss->y) < 48)
        {
            boss->y += FIX(1);
        }
        else if (boss->phaseTimer > 120)
        {
            boss_next_phase(state);
        }
        return;
    }

    if (boss->hp <= 0)
    {
        boss_next_phase(state);
        return;
    }

    if (boss->phase == BOSS_PHASE_DEATH)
    {
        if ((boss->phaseTimer % 12) == 0)
        {
            bullets_clear_enemy(state);
        }
        if (boss->phaseTimer > 150)
        {
            boss->active = FALSE;
            state->mode = GAME_MODE_CLEAR;
            state->score += 50000;
        }
        return;
    }

    boss_move_idle(boss);

    if (boss->phase == BOSS_PHASE_NON1)
    {
        boss_fire_non1(state);
        if (boss->phaseTimer > 1800) boss_next_phase(state);
    }
    else if (boss->phase == BOSS_PHASE_SPELL1)
    {
        boss_fire_spell1(state);
        if (boss->phaseTimer > 2400) boss_next_phase(state);
    }
    else if (boss->phase == BOSS_PHASE_NON2)
    {
        boss_fire_non2(state);
        if (boss->phaseTimer > 1800) boss_next_phase(state);
    }
    else if (boss->phase == BOSS_PHASE_FINAL)
    {
        boss_fire_final(state);
        if (boss->phaseTimer > 2700) boss_next_phase(state);
    }
}

void boss_damage(ShmupState *state, s16 damage)
{
    if (state->boss.active && !state->boss.invulnerable && state->boss.hp > 0)
    {
        if (state->boss.hp > damage) state->boss.hp -= damage;
        else state->boss.hp = 0;
    }
}
