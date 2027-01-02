#ifndef ENEMY_TLB_DEMO_WACT6_H
#define ENEMY_TLB_DEMO_WACT6_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct DemoWact6Work {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ Task *player;
    /* 0x0C */ Task *charas[3];
    /* 0x18 */ Task *quake;
    /* 0x1C */ Task *alarm;
    /* 0x20 */ Task *camera;
    /* 0x24 */ unsigned char unk_24[4];
    /* 0x28 */ AnimeCamera *key;
    /* 0x2C */ unsigned char unk_2c[0xC];
} DemoWact6Work;  // size = 0x38

typedef struct DemoWact6CharaWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ int turn_frames;
    /* 0x08 */ int unk_08;
    /* 0x0C */ unsigned char unk_0c[0x14];
    /* 0x20 */ float turn_step;
    /* 0x24 */ float angle;
    /* 0x28 */ int turn_left;
    /* 0x2C */ unsigned char unk_2c[4];
} DemoWact6CharaWork;  // size = 0x30

typedef struct DemoQuakeWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ int unk_04;
    /* 0x08 */ Task *camera;
    /* 0x0C */ float x;
    /* 0x10 */ float y;
    /* 0x14 */ float z;
    /* 0x18 */ int left;
    /* 0x1C */ int frames;
} DemoQuakeWork;  // size = 0x20

#define DEMO_QUAKE_WORK(task) ((DemoQuakeWork *)(task)->work.words)

void demo193_init(Task *task, ObjSolid *obj);
void demo193_main(Task *task, ObjSolid *obj);
void demo_wact6_pl_main(Task *task, ObjSolid *obj);
Task *demo_wact6_pl_create(Task *parent);
void demo_wact6_pl_delete(Task *task);
void demo_wact6_pl_walk(Task *task, int path);
int demo_wact6_pl_is_walking(Task *task);
void demo_wact6_nop(void);
void demo_wact6_pl_set_pos(Task *task, float x, float y, float z);
void demo_wact6_nop_2(void);
void demo_wact6_chara_main(Task *task, ObjSolid *obj);
Task *demo_wact6_chara_create(Task *parent, int kind);
void demo_wact6_chara_set_pos(Task *task, float x, float y, float z, unsigned short rot_y);
void demo_wact6_chara_turn_to(Task *task, unsigned short angle);
void demo_wact6_nop_3(void);
void demo_wact6_chara_set_turn_frames(Task *task, int frames);
void demo_wact6_chara_set_anim(Task *task, int anim, float scale, int loop);
void quake_tsk(Task *task, ObjSolid *obj);
Task *quake_create(Task *parent, Task *camera);
void demo_wact6_nop_4(void);
void demo_wact6_nop_5(void);
void quake_set(Task *task, float x, float y, float z);
void demo_wact6_nop_6(void);
void demo_wact6_alarm_main(Task *task, ObjSolid *obj);
Task *demo_wact6_alarm_create(Task *parent);
void demo_wact6_flash_main(Task *task, ObjSolid *obj);
Task *demo_wact6_flash_create(Task *parent, int r, int g, int b, int alpha, int in_frames,
                              int hold_frames, int out_frames);
int demo_wact6_flash_is_active(Task *task);
void demo_wact6_flash_delete(Task *task);

#endif  // ENEMY_TLB_DEMO_WACT6_H
