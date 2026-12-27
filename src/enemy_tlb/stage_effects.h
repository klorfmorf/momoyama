#ifndef ENEMY_TLB_STAGE_EFFECTS_H
#define ENEMY_TLB_STAGE_EFFECTS_H

#include "common.h"
#include "math_types.h"
#include "task.h"

typedef struct StageEffectsWatersSpawn {
    /* 0x00 */ signed char speed_x;
    /* 0x01 */ signed char speed_y;
    /* 0x02 */ signed char speed_x2;
    /* 0x03 */ unsigned char speed_y2;
    /* 0x04 */ unsigned short kind;
    /* 0x06 */ unsigned short flags;
    /* 0x08 */ unsigned int model;
} StageEffectsWatersSpawn;  // size = 0xC

#define WATERS_SPAWN(task) ((StageEffectsWatersSpawn *)&(task)->work.E.buf[0])

typedef struct StageEffectsWatersWork {
    /* 0x00 */ float flow_x;
    /* 0x04 */ float flow_y;
    /* 0x08 */ float flow_z;
    /* 0x0C */ unsigned char unk_0c[8];
    /* 0x14 */ unsigned char r;
    /* 0x15 */ unsigned char g;
    /* 0x16 */ unsigned char b;
    /* 0x17 */ unsigned char unk_17;
    /* 0x18 */ unsigned short kind;
    /* 0x1A */ unsigned char unk_1a[2];
    /* 0x1C */ unsigned int image;
    /* 0x20 */ unsigned char unk_20[0x1C];
    /* 0x3C */ Gfx *dl;
    /* 0x40 */ unsigned char speed_x;
    /* 0x41 */ unsigned char speed_y;
    /* 0x42 */ unsigned char speed_x2;
    /* 0x43 */ unsigned char speed_y2;
    /* 0x44 */ unsigned char width;
    /* 0x45 */ unsigned char height;
    /* 0x46 */ unsigned char wrap_s;
    /* 0x47 */ unsigned char wrap_t;
    /* 0x48 */ unsigned short angle;
    /* 0x4A */ unsigned char mask_s;
    /* 0x4B */ unsigned char mask_t;
    /* 0x4C */ unsigned char scroll_x;
    /* 0x4D */ unsigned char scroll_y;
    /* 0x4E */ unsigned char scroll_x2;
    /* 0x4F */ unsigned char scroll_y2;
    /* 0x50 */ unsigned char tmem;
    /* 0x51 */ unsigned char unk_51;
    /* 0x52 */ unsigned short flags;
    /* 0x54 */ unsigned char interval;
    /* 0x55 */ unsigned char alpha;
    /* 0x56 */ unsigned char cm_s;
    /* 0x57 */ unsigned char cm_t;
} StageEffectsWatersWork;  // size = 0x58

#define WATERS_WORK(task) ((StageEffectsWatersWork *)&(task)->work.words[15])

typedef struct StageEffectsWaterfallSoundSpawn {
    /* 0x00 */ unsigned int range;
    /* 0x04 */ unsigned int mode;
    /* 0x08 */ unsigned char unk_08[2];
    /* 0x0A */ unsigned short sound;
} StageEffectsWaterfallSoundSpawn;  // size = 0xC

#define STAGE_EFFECTS_WATERFALL_SOUND_SPAWN(task) \
    ((StageEffectsWaterfallSoundSpawn *)&(task)->work.E.buf[0])

typedef struct StageEffectsSakuraSpawn {
    /* 0x00 */ unsigned short count;
    /* 0x02 */ unsigned short set;
    /* 0x04 */ unsigned short drift;
} StageEffectsSakuraSpawn;  // size = 0x8

#define STAGE_EFFECTS_SAKURA_SPAWN(task) ((StageEffectsSakuraSpawn *)&(task)->work.E.buf[0])

typedef struct StageEffectsSnowFlake {
    /* 0x00 */ int timer;
    /* 0x04 */ unsigned char r;
    /* 0x05 */ unsigned char unk_05[1];
    /* 0x06 */ unsigned short dir;
} StageEffectsSnowFlake;  // size = 0x8

typedef struct StageEffectsSnowGenSpawn {
    /* 0x00 */ unsigned int top;
    /* 0x04 */ unsigned int bottom;
} StageEffectsSnowGenSpawn;  // size = 0x8

#define STAGE_EFFECTS_SNOW_GEN_SPAWN(task) ((StageEffectsSnowGenSpawn *)&(task)->work.E.buf[0])

typedef struct StageEffectsSnowGenWork {
    /* 0x00 */ float top;
    /* 0x04 */ float bottom;
    /* 0x08 */ StageEffectsSnowFlake *flakes;
    /* 0x0C */ int life;
    /* 0x10 */ Vec3f center;
} StageEffectsSnowGenWork;  // size = 0x1C

#define STAGE_EFFECTS_SNOW_GEN_WORK(task) ((StageEffectsSnowGenWork *)&(task)->work.E.buf[0])

typedef struct StageEffectsWaterRing {
    /* 0x0 */ unsigned char alpha;
    /* 0x1 */ unsigned char unk_1[3];
    /* 0x4 */ float scale;
} StageEffectsWaterRing;  // size = 0x8

typedef struct StageEffectsWaterRingGenWork {
    /* 0x00 */ StageEffectsWaterRing *rings;
    /* 0x04 */ unsigned int rt;
    /* 0x08 */ float scale1;
    /* 0x0C */ float scale_ratio2;
} StageEffectsWaterRingGenWork;  // size = 0x10

#define STAGE_EFFECTS_WATER_RING_GEN_WORK(task) \
    ((StageEffectsWaterRingGenWork *)&(task)->work.E.buf[0])

#define Ewaterfall_sound_range      work.E.buf[0].fl
#define Ewaterfall_sound_mode       work.E.buf[1].hu0
#define Ewaterfall_sound_sound      work.E.buf[2].hu0
#define Ewaterfall_sound_min_volume work.E.buf[3].b0

#define Edrift_alpha                work.E.buf[7].b1

#define Esakura_count               work.E.buf[0].hu0
#define Esakura_set                 work.E.buf[0].hu1
#define Esakura_drift_x             work.E.buf[1].hu0
#define Esakura_drift_z             work.E.buf[1].hu1
#define Ewater_ef_model             work.E.buf[2].i

#define WATERS_TASK                 g_ene_mgr.buf01.task

#define Ewater_smoke_parent         work.E.buf[0].task
#define Ewater_smoke_alpha          work.E.buf[7].b1

#define Ewater_smoke_gen_way        work.E.buf[0].b0

#define Eswing_back                 work.E.buf[4].b0

#define WATERS_SET_SIZE(task)                                          \
    if (WATERS_WORK(task)->flags & 0x400) {                            \
        WATERS_WORK(task)->width = 64;                                 \
        WATERS_WORK(task)->height = 32;                                \
        WATERS_WORK(task)->wrap_s = WATERS_WORK(task)->width * 4 - 1;  \
        WATERS_WORK(task)->wrap_t = WATERS_WORK(task)->height * 4 - 1; \
        WATERS_WORK(task)->mask_s = 6;                                 \
        WATERS_WORK(task)->mask_t = 5;                                 \
        WATERS_WORK(task)->cm_s = 0;                                   \
        WATERS_WORK(task)->cm_t = 0;                                   \
        WATERS_WORK(task)->tmem = 0;                                   \
    } else if (WATERS_WORK(task)->flags & 0x800) {                     \
        WATERS_WORK(task)->width = 32;                                 \
        WATERS_WORK(task)->height = 64;                                \
        WATERS_WORK(task)->wrap_s = WATERS_WORK(task)->width * 4 - 1;  \
        WATERS_WORK(task)->wrap_t = WATERS_WORK(task)->height * 4 - 1; \
        WATERS_WORK(task)->mask_s = 5;                                 \
        WATERS_WORK(task)->mask_t = 5;                                 \
        WATERS_WORK(task)->cm_s = 0;                                   \
        WATERS_WORK(task)->cm_t = 0;                                   \
        WATERS_WORK(task)->tmem = 0;                                   \
    } else if (WATERS_WORK(task)->flags & 0x1000) {                    \
        WATERS_WORK(task)->width = 32;                                 \
        WATERS_WORK(task)->height = 64;                                \
        WATERS_WORK(task)->wrap_s = WATERS_WORK(task)->width * 4 - 1;  \
        WATERS_WORK(task)->wrap_t = WATERS_WORK(task)->height * 4 - 1; \
        WATERS_WORK(task)->mask_s = 5;                                 \
        WATERS_WORK(task)->mask_t = 6;                                 \
        WATERS_WORK(task)->cm_s = 0;                                   \
        WATERS_WORK(task)->cm_t = 0;                                   \
        WATERS_WORK(task)->tmem = 0;                                   \
    } else if (WATERS_WORK(task)->flags & 0x2000) {                    \
        WATERS_WORK(task)->width = 32;                                 \
        WATERS_WORK(task)->height = 64;                                \
        WATERS_WORK(task)->wrap_s = WATERS_WORK(task)->width * 4 - 1;  \
        WATERS_WORK(task)->wrap_t = WATERS_WORK(task)->height * 4 - 1; \
        WATERS_WORK(task)->mask_s = 5;                                 \
        WATERS_WORK(task)->mask_t = 5;                                 \
        WATERS_WORK(task)->cm_s = 0;                                   \
        WATERS_WORK(task)->cm_t = 0;                                   \
        WATERS_WORK(task)->tmem = 0;                                   \
    } else if (WATERS_WORK(task)->flags & 0x4000) {                    \
        WATERS_WORK(task)->width = 32;                                 \
        WATERS_WORK(task)->height = 64;                                \
        WATERS_WORK(task)->wrap_s = WATERS_WORK(task)->width * 4 - 1;  \
        WATERS_WORK(task)->wrap_t = WATERS_WORK(task)->width * 4 - 1;  \
        WATERS_WORK(task)->mask_s = 5;                                 \
        WATERS_WORK(task)->mask_t = 6;                                 \
        WATERS_WORK(task)->cm_s = 0;                                   \
        WATERS_WORK(task)->cm_t = 0;                                   \
        WATERS_WORK(task)->tmem = 0;                                   \
    } else if (WATERS_WORK(task)->kind & 4) {                          \
        WATERS_WORK(task)->width = 32;                                 \
        WATERS_WORK(task)->height = 64;                                \
        WATERS_WORK(task)->wrap_s = WATERS_WORK(task)->width * 4 - 1;  \
        WATERS_WORK(task)->wrap_t = WATERS_WORK(task)->width * 4 - 1;  \
        WATERS_WORK(task)->mask_s = 4;                                 \
        WATERS_WORK(task)->mask_t = 5;                                 \
        WATERS_WORK(task)->cm_s = 1;                                   \
        WATERS_WORK(task)->cm_t = 0;                                   \
        WATERS_WORK(task)->tmem = 0;                                   \
    } else {                                                           \
        WATERS_WORK(task)->width = 64;                                 \
        WATERS_WORK(task)->height = 32;                                \
        WATERS_WORK(task)->wrap_s = WATERS_WORK(task)->width * 4 - 1;  \
        WATERS_WORK(task)->wrap_t = WATERS_WORK(task)->height * 4 - 1; \
        WATERS_WORK(task)->mask_s = 6;                                 \
        WATERS_WORK(task)->mask_t = 5;                                 \
        WATERS_WORK(task)->cm_s = 0;                                   \
        WATERS_WORK(task)->cm_t = 0;                                   \
        WATERS_WORK(task)->tmem = 0;                                   \
    }

#define WATERS_SET_COLOR(task, red, green, blue, a) \
    WATERS_WORK(task)->r = (red);                   \
    WATERS_WORK(task)->g = (green);                 \
    WATERS_WORK(task)->b = (blue);                  \
    WATERS_WORK(task)->alpha = (a)

void stage_effects_waters_init(Task *task, ObjSolid *obj);
void stage_effects_waters_main(Task *task, ObjSolid *obj);
void stage_effects_waters_build_list(Task *task, Gfx *gfx);
void stage_effects_waters_set_scroll_speed(Task *task, signed char speed_x, signed char speed_y,
                                           signed char speed_x2, signed char speed_y2);
void stage_effects_waters_scroll(Task *task);
void stage_effects_wfsnd_init(Task *task, ObjSolid *obj);
void stage_effects_wfsnd_wait_start(Task *task, ObjSolid *obj);
void stage_effects_wfsnd_play(Task *task, ObjSolid *obj);
void stage_effects_wfsnd_wait_cam(Task *task, ObjSolid *obj);
void stage_effects_wfsnd_pause(Task *task, ObjSolid *obj);
void stage_effects_wfsnd_volume_pan(Task *task, unsigned short sound, float range);
int stage_effects_wfsnd_is_cam_in_range(Task *task, float range);
void stage_effects_belcon_init(Task *task, ObjSolid *obj);
void stage_effects_belcon_main(Task *task, ObjSolid *obj);
void stage_effects_sand_gen_init(Task *task, ObjSolid *obj);
void stage_effects_sand_gen_wait(Task *task, ObjSolid *obj);
void stage_effects_sand_gen_wait_front(Task *task, ObjSolid *obj);
void stage_effects_sand_smoke_init(Task *task, ObjSolid *obj);
void stage_effects_sand_smoke_fall(Task *task, ObjSolid *obj);
void stage_effects_sand_smoke_land(Task *task, ObjSolid *obj);
void stage_effects_sand_smoke_grow(Task *task, ObjSolid *obj);
void stage_effects_sand_smoke_hold(Task *task, ObjSolid *obj);
void stage_effects_sand_smoke_grow_fast(Task *task, ObjSolid *obj);
void stage_effects_sand_smoke_slow(Task *task, ObjSolid *obj);
void stage_effects_sand_smoke_fade(Task *task, ObjSolid *obj);
void stage_effects_sand_smoke_idle(Task *task, ObjSolid *obj);
void stage_effects_snow_gen_init(Task *task, ObjSolid *obj);
void stage_effects_snow_gen_start(Task *task, ObjSolid *obj);
void stage_effects_snow_gen_fall(Task *task, ObjSolid *obj);
void stage_effects_snow_add_row(Task *task, int row);
void stage_effects_snow_place_flake(Task *task, ObjSolid *obj, int kind);
void stage_effects_snow_flake_circle(ObjSolid *obj, unsigned char radius, unsigned short angle);
void stage_effects_snow_centre(Task *task);
void stage_effects_cam_view_point(Vec3f *out, float dist);
void stage_effects_water_smoke_init(Task *task, ObjSolid *obj);
void stage_effects_water_smoke_idle(Task *task, ObjSolid *obj);
void stage_effects_water_smoke_puff(Task *task, ObjSolid *obj);
void stage_effects_water_ring_gen_init(Task *task, ObjSolid *obj);
void stage_effects_water_ring_gen_main(Task *task, ObjSolid *obj);
void stage_effects_sakura_init(Task *task, ObjSolid *obj);
void stage_effects_sakura_main(Task *task, ObjSolid *obj);
void stage_effects_sakura_run_out(Task *task, ObjSolid *obj);
void stage_effects_sakura_restart(Task *task, ObjSolid *obj);
void stage_effects_sakura_pick_place(Task *task);
void stage_effects_sakura_node_reset(Task *task, ObjSolid *obj, int i);
void stage_effects_sakura_node_drift(Task *task, ObjSolid *obj);
void stage_effects_water_ef_init(Task *task, ObjSolid *obj);
void stage_effects_water_ef_idle(Task *task, ObjSolid *obj);
void stage_effects_swing_head(Task *task, unsigned short max, unsigned short step);
void stage_effects_follow_view(Task *task, float dist, Vec3f *dir);
Task *stage_effects_obj_create(Task *task, TaskFunc func);
void stage_effects_idle(Task *task, ObjSolid *obj);
void stage_effects_nop(void);

#endif  // ENEMY_TLB_STAGE_EFFECTS_H
