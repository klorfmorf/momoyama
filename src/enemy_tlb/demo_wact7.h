#ifndef ENEMY_TLB_DEMO_WACT7_H
#define ENEMY_TLB_DEMO_WACT7_H

#include "common.h"
#include "task.h"

typedef enum PolonPose {
    POLON_IDLE = 0,
    POLON_GESTURE = 1,
    POLON_SPIN_AWAY = 2,
    POLON_TURN_FRONT = 3,
    POLON_TURN_BACK = 4,
    POLON_FACE_BACK = 6
} PolonPose;

typedef enum RankoPose {
    RANKO_IDLE = 0,
    RANKO_GESTURE = 1,
    RANKO_TURN_TO_DANSHIN = 3,
    RANKO_HIT_DANSHIN = 5
} RankoPose;

typedef enum DanshinPose { DANSHIN_IDLE = 0, DANSHIN_GET_HIT = 5 } DanshinPose;

typedef struct DemoWact7PolonWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ unsigned char loop;
    /* 0x05 */ unsigned char unk_05[1];
    /* 0x06 */ short anim;
    /* 0x08 */ float scale;
} DemoWact7PolonWork;  // size = 0xC

#define DEMO_WACT7_POLON_WORK(task) ((DemoWact7PolonWork *)&(task)->work.E.buf[0])

typedef struct DemoWact7HologramWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char sounds;
    /* 0x02 */ short alpha;
    /* 0x04 */ short fade_left;
    /* 0x06 */ short alpha_step;
    /* 0x08 */ short frame;
    /* 0x0A */ short flicker_at;
    /* 0x0C */ unsigned char loop;
    /* 0x0D */ unsigned char unk_0d[1];
    /* 0x0E */ short anim;
    /* 0x10 */ float scale;
    /* 0x14 */ Gfx *dl;
} DemoWact7HologramWork;  // size = 0x18

#define DEMO_WACT7_HOLOGRAM_WORK(task) ((DemoWact7HologramWork *)&(task)->work.E.buf[0])

typedef struct DemoWact7Work {
    /* 0x00 */ short timer;
    /* 0x02 */ unsigned char step;
    /* 0x03 */ unsigned char unk_03[1];
    /* 0x04 */ Task *polon;
    /* 0x08 */ Task *danshin;
    /* 0x0C */ Task *ranko;
    /* 0x10 */ Task *cam;
    /* 0x14 */ Task *alarm;
} DemoWact7Work;  // size = 0x18

#define DEMO_WACT7_WORK(task) ((DemoWact7Work *)&(task)->work.E.buf[0])

Task *demo_wact7_create_child(Task *parent, TaskFunc func, unsigned char category,
                              unsigned short file_id);
void demo_wact7_flash_main(Task *task, ObjSolid *obj);
Task *demo_wact7_flash_create(Task *parent, int r, int g, int b, int alpha, int in_frames,
                              int hold_frames, int out_frames);
int demo_wact7_flash_is_active(Task *task);
void demo_wact7_flash_delete(Task *task);
void demo_wact7_alarm_main(Task *task, ObjSolid *obj);
Task *demo_wact7_alarm_create(Task *parent);
void demo_wact7_polon_main(Task *task, ObjSolid *obj);
Task *demo_wact7_polon_delete(Task *task);
void demo_wact7_nop(void);
void demo_wact7_polon_set_pose(Task *task, int pose);
Task *demo_wact7_polon_create(Task *parent, float x, float y, float z);
void demo_wact7_ranko_main(Task *task, ObjSolid *obj);
Task *demo_wact7_ranko_delete(Task *task);
void demo_wact7_nop_2(void);
void demo_wact7_ranko_fade_to(Task *task, unsigned char target);
void demo_wact7_ranko_set_pose(Task *task, int pose);
Task *demo_wact7_ranko_create(Task *parent, float x, float y, float z);
void demo_wact7_danshin_main(Task *task, ObjSolid *obj);
Task *demo_wact7_danshin_delete(Task *task);
void demo_wact7_nop_3(void);
void demo_wact7_nop_4(void);
void demo_wact7_danshin_set_pose(Task *task, int pose);
Task *demo_wact7_danshin_create(Task *parent, float x, float y, float z);
void demo_wact7_main(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_DEMO_WACT7_H
