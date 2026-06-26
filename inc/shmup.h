#ifndef SHMUP_H
#define SHMUP_H

#include <genesis.h>

#define SCREEN_W 320
#define SCREEN_H 224

#define PLAYFIELD_LEFT 8
#define PLAYFIELD_TOP 8
#define PLAYFIELD_RIGHT 247
#define PLAYFIELD_BOTTOM 215
#define HUD_X 33

#define FIX_SHIFT 4
#define FIX(x) ((x) << FIX_SHIFT)
#define UNFIX(x) ((x) >> FIX_SHIFT)

#define MAX_PLAYER_SHOTS 12
#define MAX_ENEMY_BULLETS 40
#define MAX_ENEMIES 6

#define PLAYER_RADIUS 3
#define PLAYER_GRAZE_RADIUS 9

typedef enum
{
    GAME_MODE_TITLE,
    GAME_MODE_STAGE,
    GAME_MODE_BOSS_WARNING,
    GAME_MODE_BOSS,
    GAME_MODE_CLEAR,
    GAME_MODE_GAME_OVER,
    GAME_MODE_PAUSED
} GameMode;

typedef enum
{
    ENEMY_NONE,
    ENEMY_FAIRY_STRAIGHT,
    ENEMY_FAIRY_AIMED,
    ENEMY_FAIRY_RING,
    ENEMY_MIDBOSS
} EnemyType;

typedef enum
{
    BOSS_PHASE_NONE,
    BOSS_PHASE_ENTER,
    BOSS_PHASE_NON1,
    BOSS_PHASE_SPELL1,
    BOSS_PHASE_NON2,
    BOSS_PHASE_FINAL,
    BOSS_PHASE_DEATH
} BossPhase;

typedef enum
{
    BULLET_NONE,
    BULLET_PLAYER,
    BULLET_ENEMY
} BulletType;

typedef struct
{
    u8 active;
    BulletType type;
    s16 x, y;
    s16 vx, vy;
    u8 radius;
    u16 timer;
} Bullet;

typedef struct
{
    u8 active;
    EnemyType type;
    s16 x, y;
    s16 vx, vy;
    s16 hp;
    u16 timer;
    u8 pattern;
} Enemy;

typedef struct
{
    u8 active;
    BossPhase phase;
    s16 x, y;
    s16 hp, maxHp;
    u16 timer;
    u16 phaseTimer;
    u8 invulnerable;
    u8 angle;
} Boss;

typedef struct
{
    s16 x, y;
    u8 invulnerable;
    u8 respawnTimer;
    u8 shotTimer;
} Player;

typedef struct
{
    GameMode mode;
    GameMode previousMode;
    u32 frame;
    u16 stageTimer;
    u16 scrollY;
    u8 warningTimer;

    Player player;
    Enemy enemies[MAX_ENEMIES];
    Boss boss;
    Bullet playerShots[MAX_PLAYER_SHOTS];
    Bullet enemyBullets[MAX_ENEMY_BULLETS];

    u32 score;
    u8 lives;
    u8 bombs;
    u8 power;
} ShmupState;

#endif
