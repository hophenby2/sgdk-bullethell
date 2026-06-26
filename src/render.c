#include "render.h"

#include "resources.h"
#include "bullets.h"

#define SPRITE_OFFSCREEN_X -32
#define SPRITE_OFFSCREEN_Y -32
#define TILE_BG_BASE TILE_USER_INDEX
#define TILE_PLAYER (TILE_BG_BASE + 3)
#define TILE_ENEMY (TILE_BG_BASE + 4)
#define TILE_BOSS (TILE_BG_BASE + 5)
#define TILE_PLAYER_SHOT (TILE_BG_BASE + 6)
#define TILE_ENEMY_BULLET (TILE_BG_BASE + 7)
#define TILE_MIDBOSS (TILE_BG_BASE + 8)
#define TILE_HP_FILL (TILE_BG_BASE + 10)
#define TILE_HP_FRAME (TILE_BG_BASE + 11)
#define BOSS_HP_X 6
#define BOSS_HP_Y 1
#define BOSS_HP_W 25
#define SPR_COUNT (1 + 1 + MAX_ENEMIES + MAX_PLAYER_SHOTS + MAX_ENEMY_BULLETS)

static char textBuffer[16];

static void set_sprite(u8 index, s16 x, s16 y, u16 tile)
{
    VDP_setSprite(index, x, y, SPRITE_SIZE(1, 1), TILE_ATTR_FULL(PAL0, TRUE, FALSE, FALSE, tile));
}

static void hide_sprite(u8 index)
{
    set_sprite(index, SPRITE_OFFSCREEN_X, SPRITE_OFFSCREEN_Y, TILE_PLAYER);
}

static u8 enemy_sprite_index(u8 i)
{
    return 2 + i;
}

static u8 player_shot_sprite_index(u8 i)
{
    return 2 + MAX_ENEMIES + i;
}

static u8 enemy_bullet_sprite_index(u8 i)
{
    return 2 + MAX_ENEMIES + MAX_PLAYER_SHOTS + i;
}

static void draw_number(u16 x, u16 y, u32 value, u8 minSize)
{
    intToStr(value, textBuffer, minSize);
    VDP_drawText(textBuffer, x, y);
}

static void draw_static_hud(void)
{
    VDP_drawText("SHRINE", HUD_X, 1);
    VDP_drawText("NIGHT", HUD_X, 2);
    VDP_drawText("SCORE", HUD_X, 4);
    VDP_drawText("LIFE", HUD_X, 7);
    VDP_drawText("BOMB", HUD_X, 9);
    VDP_drawText("BUL", HUD_X, 11);
}

static void draw_background(void)
{
    u16 x, y;
    u16 attr1 = TILE_ATTR_FULL(PAL2, FALSE, FALSE, FALSE, TILE_BG_BASE + 1);
    u16 attr2 = TILE_ATTR_FULL(PAL2, FALSE, FALSE, FALSE, TILE_BG_BASE + 2);

    VDP_clearPlane(BG_B, TRUE);
    VDP_fillTileMapRect(BG_A, TILE_ATTR_FULL(PAL2, FALSE, FALSE, FALSE, TILE_BG_BASE), 0, 0, 40, 28);

    for (y = 0; y < 28; y++)
    {
        for (x = 0; x < 32; x++)
        {
            if (((x * 3 + y * 5) & 15) == 0)
            {
                VDP_setTileMapXY(BG_B, attr1, x, y);
            }
            else if (((x * 7 + y * 2) & 31) == 0)
            {
                VDP_setTileMapXY(BG_B, attr2, x, y);
            }
        }
    }

    VDP_fillTileMapRect(BG_A, TILE_ATTR_FULL(PAL2, FALSE, FALSE, FALSE, TILE_BG_BASE), 32, 0, 8, 28);
}

void render_init(ShmupState *state)
{
    u8 i;

    VDP_setScreenWidth320();
    VDP_setPlaneSize(64, 32, TRUE);
    VDP_setBackgroundColor(0);
    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);
    VDP_setTextPalette(PAL0);

    PAL_setPalette(PAL0, PAL_Game.data, CPU);
    PAL_setPalette(PAL2, PAL_Game.data, CPU);
    VDP_loadTileSet(&TS_Game, TILE_BG_BASE, DMA);
    VDP_setSpriteLink(0, 1);
    for (i = 1; i < SPR_COUNT - 1; i++)
    {
        VDP_setSpriteLink(i, i + 1);
    }
    VDP_setSpriteLink(SPR_COUNT - 1, 0);

    for (i = 0; i < SPR_COUNT; i++)
    {
        hide_sprite(i);
    }

    draw_background();
    draw_static_hud();
}

static void draw_boss_hp_bar(const ShmupState *state)
{
    u8 i;
    u8 bars = 0;
    u16 emptyAttr = TILE_ATTR_FULL(PAL2, TRUE, FALSE, FALSE, TILE_HP_FRAME);
    u16 fillAttr = TILE_ATTR_FULL(PAL2, TRUE, FALSE, FALSE, TILE_HP_FILL);

    if (state->boss.active && state->boss.maxHp > 1 && state->boss.phase != BOSS_PHASE_ENTER && state->boss.phase != BOSS_PHASE_DEATH)
    {
        VDP_drawText("BOSS", 1, BOSS_HP_Y);
        bars = (state->boss.hp > 0) ? ((u32)state->boss.hp * BOSS_HP_W) / state->boss.maxHp : 0;

        for (i = 0; i < BOSS_HP_W; i++)
        {
            VDP_setTileMapXY(BG_A, i < bars ? fillAttr : emptyAttr, BOSS_HP_X + i, BOSS_HP_Y);
        }
    }
    else
    {
        VDP_drawText("    ", 1, BOSS_HP_Y);
        VDP_fillTileMapRect(BG_A, TILE_ATTR_FULL(PAL2, TRUE, FALSE, FALSE, TILE_BG_BASE), BOSS_HP_X, BOSS_HP_Y, BOSS_HP_W, 1);
    }
}

static void draw_hud(const ShmupState *state)
{
    VDP_drawText("        ", HUD_X, 5);
    draw_number(HUD_X, 5, state->score, 1);

    VDP_drawText("   ", HUD_X, 8);
    draw_number(HUD_X, 8, state->lives, 1);

    VDP_drawText("   ", HUD_X, 10);
    draw_number(HUD_X, 10, state->bombs, 1);

    VDP_drawText("   ", HUD_X, 12);
    draw_number(HUD_X, 12, bullets_count_enemy(state), 1);

    draw_boss_hp_bar(state);

    if (state->mode == GAME_MODE_TITLE)
    {
        VDP_drawText("SHRINE NIGHTFALL", 8, 9);
        VDP_drawText("PRESS START", 10, 13);
    }
    else if (state->mode == GAME_MODE_BOSS_WARNING)
    {
        VDP_drawText("!! WARNING !!", 9, 10);
    }
    else if (state->mode == GAME_MODE_PAUSED)
    {
        VDP_drawText("PAUSE", 13, 10);
    }
    else if (state->mode == GAME_MODE_CLEAR)
    {
        VDP_drawText("STAGE CLEAR", 10, 10);
        VDP_drawText("START RETRY", 10, 13);
    }
    else if (state->mode == GAME_MODE_GAME_OVER)
    {
        VDP_drawText("GAME OVER", 11, 10);
        VDP_drawText("START RETRY", 10, 13);
    }
    else
    {
        VDP_drawText("                ", 8, 9);
        VDP_drawText("            ", 9, 10);
        VDP_drawText("            ", 10, 13);
    }
}

void render_draw(ShmupState *state)
{
    u8 i;

    VDP_setVerticalScroll(BG_B, state->scrollY);

    if (state->player.respawnTimer == 0 && state->mode != GAME_MODE_TITLE)
    {
        set_sprite(0, UNFIX(state->player.x) - 4, UNFIX(state->player.y) - 4, TILE_PLAYER);
    }
    else
    {
        hide_sprite(0);
    }

    if (state->boss.active)
    {
        set_sprite(1, UNFIX(state->boss.x) - 4, UNFIX(state->boss.y) - 4, TILE_BOSS);
    }
    else
    {
        hide_sprite(1);
    }

    for (i = 0; i < MAX_ENEMIES; i++)
    {
        if (state->enemies[i].active)
        {
            set_sprite(enemy_sprite_index(i), UNFIX(state->enemies[i].x) - 4, UNFIX(state->enemies[i].y) - 4,
                       state->enemies[i].type == ENEMY_MIDBOSS ? TILE_MIDBOSS : TILE_ENEMY);
        }
        else
        {
            hide_sprite(enemy_sprite_index(i));
        }
    }

    for (i = 0; i < MAX_PLAYER_SHOTS; i++)
    {
        if (state->playerShots[i].active)
        {
            set_sprite(player_shot_sprite_index(i), UNFIX(state->playerShots[i].x) - 4, UNFIX(state->playerShots[i].y) - 4, TILE_PLAYER_SHOT);
        }
        else
        {
            hide_sprite(player_shot_sprite_index(i));
        }
    }

    for (i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (state->enemyBullets[i].active)
        {
            set_sprite(enemy_bullet_sprite_index(i), UNFIX(state->enemyBullets[i].x) - 4, UNFIX(state->enemyBullets[i].y) - 4, TILE_ENEMY_BULLET);
        }
        else
        {
            hide_sprite(enemy_bullet_sprite_index(i));
        }
    }

    draw_hud(state);
    VDP_updateSprites(SPR_COUNT, DMA);
}
