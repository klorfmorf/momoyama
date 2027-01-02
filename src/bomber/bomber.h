#ifndef BOMBER_BOMBER_H
#define BOMBER_BOMBER_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/anime.h"

#define BOMBER_GAME_COURSE_MOVES      0x0001
#define BOMBER_GAME_FIXED_SPEED       0x0002
#define BOMBER_GAME_BEFORE_GOAL       0x0004
#define BOMBER_GAME_SHAKING           0x0008
#define BOMBER_GAME_PL_HITS           0x0040
#define BOMBER_GAME_PL_SAFE           0x0080
#define BOMBER_GAME_READY             0x0100
#define BOMBER_GAME_CAN_ATK           0x0200
#define BOMBER_GAME_PIPE_SWING        0x0400
#define BOMBER_GAME_IN_GOAL           0x2000
#define BOMBER_GAME_GOAL_DONE         0x4000
#define BOMBER_GAME_GOAL_REACHED      0x8000

#define BOMBER_PL_FLAG_ON_GROUND      0x01
#define BOMBER_PL_FLAG_OVER_HOLE      0x02
#define BOMBER_PL_FLAG_SWING_AGAIN    0x04
#define BOMBER_PL_FLAG_JUMP_AGAIN     0x08
#define BOMBER_PL_FLAG_BURST          0x10
#define BOMBER_PL_FLAG_TRIP           0x20
#define BOMBER_PL_FLAG_KEEP_ON_GROUND 0x40
#define BOMBER_PL_FLAG_SHOWN          0x80

#define BOMBER_HIT_AXIS               0x03
#define BOMBER_HIT_AXIS_X             0
#define BOMBER_HIT_AXIS_Y             1
#define BOMBER_HIT_AXIS_Z             2
#define BOMBER_HIT_AXIS_Y_SLIDE       3
#define BOMBER_HIT_DEPTH              0x04
#define BOMBER_HIT_WALL               0x08
#define BOMBER_HIT_BY_PL              0x10
#define BOMBER_HIT_BY_ATK             0x20
#define BOMBER_HIT_DONE               0x80

#define BOMBER_SE_BURST               0x01
#define BOMBER_SE_BIG_BURST           0x02
#define BOMBER_SE_WARSHIP             0x04
#define BOMBER_SE_FALL                0x08
#define BOMBER_SE_TATUGURUMA          0x10

#define BOMBER_RAND_SPREAD(value) \
    (value) = okutani_rand(8);    \
    (value) *= 0.05;              \
    (value) += 0.3

typedef enum BomberRoom {
    BOMBER_ROOM_HILLS = 0,
    BOMBER_ROOM_WATER = 1,
    BOMBER_ROOM_HANGAR = 2,
    BOMBER_ROOM_DEMO = 3
} BomberRoom;

typedef struct BomberGame BomberGame;
typedef unsigned char (*BomberHitFunc)();
typedef unsigned char (*BomberSweepFunc)(Task *, Task *, float *, float *, float *, float *,
                                         float *, float *, float);

typedef struct BomberAmbient {
    /* 0x00 */ unsigned char color[4];
} BomberAmbient;  // size = 0x4

typedef struct BomberLight {
    /* 0x00 */ signed char dir[3];
    /* 0x03 */ unsigned char color[3];
} BomberLight;  // size = 0x6

struct BomberGame {
    /* 0x000 */ short flags;
    /* 0x002 */ unsigned char light_bits;
    /* 0x003 */ unsigned char controller;
    /* 0x004 */ short frame;
    /* 0x006 */ short end_timer;
    /* 0x008 */ Task *pl;
    /* 0x00C */ float joint_x[16];
    /* 0x04C */ float joint_y[16];
    /* 0x08C */ float joint_z[16];
    /* 0x0CC */ Task *shots;
    /* 0x0D0 */ Task *balls;
    /* 0x0D4 */ Task *effects;
    /* 0x0D8 */ float shake_size;
    /* 0x0DC */ unsigned short shake_timer;
    /* 0x0DE */ unsigned short shake_length;
    /* 0x0E0 */ unsigned short shake_count;
    /* 0x0E2 */ unsigned short se_flags;
    /* 0x0E4 */ unsigned short last_burst_se;
    /* 0x0E6 */ unsigned short last_big_burst_se;
    /* 0x0E8 */ unsigned short oil;
    /* 0x0EA */ unsigned short ryo;
    /* 0x0EC */ Vec3f pipe_points[3];
    /* 0x110 */ Task *enes[32];
    /* 0x190 */ Task *props[64];
    /* 0x290 */ Task *bigs[16];
    /* 0x2D0 */ Task *shot_list[6];
    /* 0x2E8 */ Task *ball_list[10];
    /* 0x310 */ short next_hit_id;
    /* 0x312 */ unsigned char ene_count;
    /* 0x313 */ unsigned char prop_count;
    /* 0x314 */ unsigned char big_count;
    /* 0x315 */ unsigned char shot_count;
    /* 0x316 */ unsigned char ball_count;
    /* 0x317 */ unsigned char tile;
    /* 0x318 */ int speed;
    /* 0x31C */ int distance;
    /* 0x320 */ float scroll_z;
    /* 0x324 */ float goal_z;
    /* 0x328 */ unsigned int *tile_models;
    /* 0x32C */ signed char *tile_kinds;
    /* 0x330 */ float water_y;
    /* 0x334 */ float cam_height;
    /* 0x338 */ float cam_dist;
    /* 0x33C */ unsigned short cam_yaw;
    /* 0x33E */ unsigned short cam_pitch;
    /* 0x340 */ float cam_range;
    /* 0x344 */ float eye_offset_x;
    /* 0x348 */ float eye_offset_y;
    /* 0x34C */ float eye_offset_z;
    /* 0x350 */ unsigned int slow_down_pitch;
    /* 0x354 */ unsigned int slow_down_pitch_step;
    /* 0x358 */ unsigned short pl_pitch;
    /* 0x35A */ unsigned short slope_pitch;
    /* 0x35C */ float cam_ground_y;
    /* 0x360 */ float cam_ground_z;
    /* 0x364 */ AnimeCamera camera;
    /* 0x3C4 */ BomberAmbient ambient;
    /* 0x3C8 */ BomberLight lights[4];
    /* 0x3E0 */ unsigned int dl_used[4];
    /* 0x3F0 */ Gfx dls[128][24];
};  // size = 0x63F0

typedef struct BomberSpawn {
    /* 0x00 */ signed char kind;
    /* 0x01 */ signed char variant;
    /* 0x04 */ float x;
    /* 0x08 */ float y;
    /* 0x0C */ float z;
} BomberSpawn;  // size = 0x10

typedef struct BomberGroundPoint {
    /* 0x00 */ float z;
    /* 0x04 */ float start_y;
    /* 0x08 */ float end_y;
} BomberGroundPoint;  // size = 0xC

typedef struct BomberWork {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;

    /* 0x0C */ Vec3f last;

    struct {
        /* 0x18 */ signed char flags;
        /* 0x19 */ unsigned char shape;
        /* 0x1A */ unsigned short id;
        /* 0x1C */ float size[3];
        /* 0x28 */ float offset[3];
        /* 0x34 */ float dir[3];
    } hit;

    /* 0x40 */ unsigned char state;
    /* 0x41 */ unsigned char step;
    /* 0x42 */ unsigned char sub_step;
    /* 0x43 */ signed char flags;
    /* 0x44 */ unsigned int kind[19];
    /* 0x90 */ BomberGame *game;
} BomberWork;  // size = 0x94

#define BOMBER_WORK(task) ((BomberWork *)(task)->work.words)

typedef struct BomberEffectWork {
    /* 0x00 */ Vec3f start;
    /* 0x0C */ unsigned char unk_0c;
    /* 0x0D */ unsigned char unk_0d;
    /* 0x0E */ unsigned char move;
    /* 0x0F */ signed char mode;
    /* 0x10 */ Task *owner;
    /* 0x14 */ short owner_id;
    /* 0x16 */ unsigned short owner_rx;
    /* 0x18 */ unsigned short owner_ry;
    /* 0x1A */ unsigned short owner_rz;
    /* 0x1C */ signed char held;
    /* 0x20 */ float x;
    /* 0x24 */ float y;
    /* 0x28 */ float z;
    /* 0x2C */ float offset_x;
    /* 0x30 */ float offset_y;
    /* 0x34 */ float offset_z;
} BomberEffectWork;  // size = 0x38

#define BOMBER_EFFECT_WORK(task) ((BomberEffectWork *)(task)->work.words)

typedef struct BomberPlWork {
    /* 0x00 */ unsigned char torso_state;
    /* 0x01 */ unsigned char unk_01[0x1];
    /* 0x02 */ signed char timer;
    /* 0x03 */ signed char safe_timer;
    /* 0x04 */ int far_z;
    /* 0x08 */ int far_y;
    /* 0x0C */ int speed;
    /* 0x10 */ int rise;
    /* 0x14 */ int legs_frame;
    /* 0x18 */ int torso_frame;
    /* 0x1C */ float legs_time;
    /* 0x20 */ float torso_time;
    /* 0x24 */ signed char legs_anim;
    /* 0x25 */ signed char torso_anim;
    /* 0x26 */ signed char legs_shown;
    /* 0x27 */ signed char torso_shown;
    /* 0x28 */ unsigned int spin;
    /* 0x2C */ unsigned int spin_step;
    /* 0x30 */ Task *spray;
    /* 0x34 */ float spray_x;
    /* 0x38 */ WorkBuf slot_38;
    /* 0x3C */ Task *head;
    /* 0x40 */ Task *torso;
    /* 0x44 */ Task *legs;
    /* 0x48 */ Task *pl;
} BomberPlWork;  // size = 0x4C

#define BOMBER_PL_WORK(task) ((BomberPlWork *)BOMBER_WORK(task)->kind)

typedef struct BomberCarWork {
    /* 0x00 */ int speed;
    /* 0x04 */ int accel;
    /* 0x08 */ short shoot_timer;
    /* 0x0A */ short frame;
    /* 0x0C */ unsigned char unk_0c[0x10];
    /* 0x1C */ int bob_speed;
    /* 0x20 */ int bob_accel;
    /* 0x24 */ Gwords dl[4];
} BomberCarWork;  // size = 0x44

#define BOMBER_CAR_WORK(task) ((BomberCarWork *)BOMBER_WORK(task)->kind)

typedef struct BomberSpawnerWork {
    /* 0x00 */ BomberSpawn *spawn;
    /* 0x04 */ unsigned short wave_no;
    /* 0x06 */ unsigned char unk_06[0x8A];
    /* 0x90 */ BomberGame *game;
} BomberSpawnerWork;  // size = 0x94

#define BOMBER_SPAWNER_WORK(task) ((BomberSpawnerWork *)(task)->work.words)

typedef struct BomberPuffSolidWork {
    /* 0x00 */ unsigned char unk_00[8];
    /* 0x08 */ float x;
    /* 0x0C */ float y;
    /* 0x10 */ float z;
} BomberPuffSolidWork;  // size = 0x14

#define BOMBER_PUFF_SOLID_WORK(obj) ((BomberPuffSolidWork *)(obj)->work)

#define BOMBER_PL_SPRAY_Z           slot_38.fl
#define BOMBER_PL_ANIM              slot_38.sb0

#define BOMBER_PLAY_BURST(task)                                   \
    if (!(BOMBER_WORK(task)->game->se_flags & BOMBER_SE_BURST)) { \
        if (BOMBER_WORK(task)->game->last_burst_se == 0x298) {    \
            SdSet(0x299);                                         \
            BOMBER_WORK(task)->game->last_burst_se = 0x299;       \
        } else {                                                  \
            SdSet(0x298);                                         \
            BOMBER_WORK(task)->game->last_burst_se = 0x298;       \
        }                                                         \
        BOMBER_WORK(task)->game->se_flags |= BOMBER_SE_BURST;     \
    }

#define BOMBER_PLAY_BIG_BURST(task, game)                         \
    (game) = BOMBER_WORK(task)->game;                             \
    if (!((game)->se_flags & BOMBER_SE_BIG_BURST)) {              \
        if ((game)->last_big_burst_se == 0x29A) {                 \
            SdSet(0x29B);                                         \
            BOMBER_WORK(task)->game->last_big_burst_se = 0x29B;   \
        } else {                                                  \
            SdSet(0x29A);                                         \
            BOMBER_WORK(task)->game->last_big_burst_se = 0x29A;   \
        }                                                         \
        BOMBER_WORK(task)->game->se_flags |= BOMBER_SE_BIG_BURST; \
    }

void bomber_main(void);
void bomber_init(void);
void bomber_run(void);
void bomber_end(void);
void Bomber_game(Task *task, ObjSolid *obj);
void bomber_wait_start(Task *task, ObjSolid *obj);
void bomber_wait_goal(Task *task, ObjSolid *obj);
void bomber_wait_finish(Task *task, ObjSolid *obj);
void bomber_save_results(Task *task, ObjSolid *obj);
void bomber_end_wait(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_H
