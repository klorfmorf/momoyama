#ifndef ENEMY_TLB_SHUGYO2_H
#define ENEMY_TLB_SHUGYO2_H

#include "common.h"
#include "task.h"
#include "sys/yamamoto.h"

#define SHUGYO2_DIGIT_TEX(tex, column) \
    image = (tex);                     \
    t = (column);                      \
    break

typedef struct BlindSpot {
    /* 0x0 */ short x;
    /* 0x2 */ short z;
} BlindSpot;  // size = 0x4

typedef struct Shugyo2TinfoWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ Gfx *dl;
    /* 0x20 */ ObjSolid *model;
    /* 0x24 */ int time;
    /* 0x28 */ int number;
    /* 0x2C */ int icons;
    /* 0x30 */ int sprite;
    /* 0x34 */ int frame_sprite;
} Shugyo2TinfoWork;  // size = 0x38

#define SHUGYO2_TINFO_WORK(task) ((Shugyo2TinfoWork *)(task)->work.words)

typedef struct Shugyo2ManjuuWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char sounded;
} Shugyo2ManjuuWork;  // size = 0x4

#define SHUGYO2_MANJUU_WORK(task) ((Shugyo2ManjuuWork *)&(task)->work.E.buf[0])

typedef struct Shugyo2DoorWork {
    /* 0x00 */ Task *shadow;
    /* 0x04 */ unsigned char state;
    /* 0x05 */ unsigned char shaking;
    /* 0x06 */ unsigned char unk_06[2];
    /* 0x08 */ float target;
    /* 0x0C */ float speed;
    /* 0x10 */ Task *light;
} Shugyo2DoorWork;  // size = 0x14

#define SHUGYO2_DOOR_WORK(task) ((Shugyo2DoorWork *)&(task)->work.E.buf[0])

typedef struct Shugyo2OyakataWork {
    /* 0x00 */ Task *door;
    /* 0x04 */ Task *cam;
    /* 0x08 */ Task *hud;
    /* 0x0C */ unsigned char state;
    /* 0x0D */ unsigned char unk_0d[1];
    /* 0x0E */ short timer;
    /* 0x10 */ short frames;
    /* 0x12 */ short next;
} Shugyo2OyakataWork;  // size = 0x14

#define SHUGYO2_OYAKATA_WORK(task) ((Shugyo2OyakataWork *)&(task)->work.E.buf[0])

typedef struct Shugyo2WhiteScreenWork {
    /* 0x00 */ Gwords dl[4];
} Shugyo2WhiteScreenWork;  // size = 0x0

#define SHUGYO2_WHITE_SCREEN_WORK(task) ((Shugyo2WhiteScreenWork *)(task)->work.words)

typedef struct Shugyo2BlastWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[1];
    /* 0x02 */ short alpha;
    /* 0x04 */ unsigned char unk_04[20];
    /* 0x18 */ int kind;
} Shugyo2BlastWork;  // size = 0x1C

#define SHUGYO2_BLAST_WORK(task) ((Shugyo2BlastWork *)&(task)->work.E.buf[0])

typedef struct Shugyo2TargetWork {
    /* 0x00 */ unsigned char state;
} Shugyo2TargetWork;  // size = 0x4

#define SHUGYO2_TARGET_WORK(task) ((Shugyo2TargetWork *)&(task)->work.E.buf[0])

typedef struct Shugyo2ShadowWork {
    /* 0x00 */ unsigned char state;
} Shugyo2ShadowWork;  // size = 0x4

#define SHUGYO2_SHADOW_WORK(task) ((Shugyo2ShadowWork *)&(task)->work.E.buf[0])

void shugyo2_nop(void);
void shugyo2_load_waves(void);
void shugyo2_tinfo_load_sprites(void);
void shugyo2_tinfo_free_sprites(void);
int shugyo2_count_kind_tasks(unsigned char category, unsigned short model);
void enemy_splash(unsigned char category);
void shugyo2_nop_2(void);
void shugyo2_white_screen_draw(Task *task, ObjSolid *obj);
void shugyo2_nop_3(void);
void shugyo2_tinfo_draw_number(int sprite, int x, int y, int value, int place);
void shugyo2_tinfo_task(Task *task, ObjSolid *obj);
void shugyo2_tinfo_delete(Task *task);
void shugyo2_tinfo_set_time(Task *task, int seconds);
int shugyo2_tinfo_get_time(Task *task);
void shugyo2_tinfo_set_icons(Task *task, int icons);
void shugyo2_tinfo_set_number(Task *task, int number);
Task *shugyo2_tinfo_create(Task *parent, int x, int y, int draw_list);
void shugyo2_blast(Task *task, ObjSolid *obj);
void shugyo2_bomb(Task *task, ObjSolid *obj);
void shugyo2_manjuu(Task *task, ObjSolid *obj);
void shugyo2_mizuya_shadow(Task *task, ObjSolid *obj);
void shugyo2_mizuya_shadow_open(Task *task);
void shugyo2_mizuya_shadow_close(Task *task);
void shugyo2_door(Task *task, ObjSolid *obj);
void shugyo2_door_open(Task *task);
void shugyo2_door_close(Task *task);
void shugyo2_door_shake_start(Task *task);
void shugyo2_door_shake_stop(Task *task);
int shugyo2_door_is_sliding(Task *task);
int shugyo2_find_blind_spot(float x, float y, float z);
void shugyo2_oyakata(Task *task, ObjSolid *model);

#endif  // ENEMY_TLB_SHUGYO2_H
