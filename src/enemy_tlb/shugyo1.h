#ifndef ENEMY_TLB_SHUGYO1_H
#define ENEMY_TLB_SHUGYO1_H

#include "common.h"
#include "task.h"
#include "sys/yamamoto.h"

typedef struct Shugyo1SubWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[1];
    /* 0x02 */ unsigned short angle;
    /* 0x04 */ short timer;
    /* 0x06 */ unsigned short held_frames;
    /* 0x08 */ unsigned int last_held;
    /* 0x0C */ Task *cam;
    /* 0x10 */ Task *light;
    /* 0x14 */ Task *hud;
    /* 0x18 */ Task *oyakatas[6];
    /* 0x30 */ Task *boxes[3];
} Shugyo1SubWork;  // size = 0x3C

typedef struct Shugyo1TinfoWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ Gfx *dl;
    /* 0x20 */ ObjSolid *model;
    /* 0x24 */ unsigned char unk_24[4];
    /* 0x28 */ int time;
    /* 0x2C */ int sprite;
    /* 0x30 */ int frame_sprite;
} Shugyo1TinfoWork;  // size = 0x34

#define SHUGYO1_TINFO_WORK(task) ((Shugyo1TinfoWork *)(task)->work.words)

typedef struct Shugyo1ScriptObjectWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ signed char state;
    /* 0x02 */ unsigned char unk_02[4];
    /* 0x06 */ short timer;
    /* 0x08 */ short next_rise;
    /* 0x0A */ short rise_time;
    /* 0x0C */ float y;
    /* 0x10 */ float target_y;
    /* 0x14 */ float speed;
    /* 0x18 */ Task *balloon;
} Shugyo1ScriptObjectWork;  // size = 0x1C

#define SHUGYO1_SCRIPT_OBJECT_WORK(task) ((Shugyo1ScriptObjectWork *)&(task)->work.E.buf[0])

typedef struct Shugyo1ExplosionWork {
    /* 0x00 */ unsigned char alpha;
} Shugyo1ExplosionWork;  // size = 0x4

#define SHUGYO1_EXPLOSION_WORK(task) ((Shugyo1ExplosionWork *)&(task)->work.E.buf[0])

typedef struct Shugyo1Work {
    /* 0x00 */ Shugyo1SubWork *work;
} Shugyo1Work;  // size = 0x4

#define SHUGYO1_WORK(task) ((Shugyo1Work *)&(task)->work.E.buf[0])

Task *shugyo1_start_task(Task *parent, TaskFunc func, unsigned char category,
                         unsigned short wave_no);
void shugyo1_load_waves(void);
void shugyo1_tinfo_load_sprites(void);
void shugyo1_tinfo_free_sprites(void);
void shugyo1_tfade_main(Task *task, ObjSolid *obj);
int shugyo1_tfade_delete(Task *task);
void shugyo1_nop(void);
void shugyo1_tfade_set_alpha(Task *task, float alpha);
void shugyo1_nop_2(void);
void shugyo1_tfade_start(Task *task, float target);
Task *shugyo1_tfade_create(Task *parent);
void shugyo1_nop_3(void);
void shugyo1_tinfo_task(Task *task, ObjSolid *obj);
void shugyo1_tinfo_delete(Task *task);
void shugyo1_tinfo_set_time(Task *task, int seconds);
int shugyo1_tinfo_get_time(Task *task);
void shugyo1_nop_4(void);
Task *shugyo1_tinfo_create(Task *parent, int x, int y, int draw_list);
void shugyo1_explosion_fade(Task *task, ObjSolid *obj);
void shugyo1_explosion_wait(Task *task, ObjSolid *obj);
void shugyo1_explosion_init(Task *task, ObjSolid *obj);
void shugyo1_box_main(Task *task, ObjSolid *obj);
signed char shugyo1_box_get_state(Task *task);
void shugyo1_set_pos(Task *task, float x, float y, float z);
void shugyo1_balloon_main(Task *task, ObjSolid *obj);
void shugyo1_balloon_pop(Task *task);
void shugyo1_oyakata_main(Task *task, ObjSolid *obj);
signed char shugyo1_oyakata_get_state(Task *task);
void shugyo1_oyakata_set_state(Task *task, int state);
void shugyo1_nop_5(void);
void shugyo1_nop_6(void);
void shugyo1_place_at_angle(Task *task, unsigned short angle);
void shugyo1_main(Task *task, ObjSolid *obj);
void Egoe_angry(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_SHUGYO1_H
