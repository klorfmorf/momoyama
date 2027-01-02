#ifndef ENEMY_TLB_BENKEI_H
#define ENEMY_TLB_BENKEI_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/yamamoto.h"

typedef struct BenkeiEbenkeiSubWork {
    /* 0x00 */ unsigned int last_held;
    /* 0x04 */ unsigned short held_frames;
    /* 0x06 */ short timer;
    /* 0x08 */ unsigned char state;
    /* 0x09 */ unsigned char unk_09[1];
    /* 0x0A */ signed char warnings;
    /* 0x0B */ unsigned char unk_0b[1];
    /* 0x0C */ Vec3f pos;
    /* 0x18 */ Vec3f vel;
    /* 0x24 */ Task *cam;
    /* 0x28 */ Task *hud;
    /* 0x2C */ Task *benkei;

    /* 0x30 */ Task *koro[1];
    /* 0x34 */ Task *atari;
} BenkeiEbenkeiSubWork;  // size = 0x38

typedef struct BenkeiTinfoWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ Gfx *dl;
    /* 0x20 */ ObjSolid *model;
    /* 0x24 */ int icons;
    /* 0x28 */ int time;
    /* 0x2C */ int sprite;
    /* 0x30 */ int frame_sprite;
} BenkeiTinfoWork;  // size = 0x34

#define BENKEI_TINFO_WORK(task) ((BenkeiTinfoWork *)(task)->work.words)

typedef struct BenkeiScriptObjectWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ signed char state;
} BenkeiScriptObjectWork;  // size = 0x4

#define BENKEI_SCRIPT_OBJECT_WORK(task) ((BenkeiScriptObjectWork *)&(task)->work.E.buf[0])

typedef struct BenkeiScriptCharaWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char next_step;
    /* 0x02 */ signed char state;
    /* 0x03 */ signed char icons_left;
    /* 0x04 */ short timer;
    /* 0x06 */ unsigned char unk_06[2];
    /* 0x08 */ Task *sasuke;
} BenkeiScriptCharaWork;  // size = 0xC

#define BENKEI_SCRIPT_CHARA_WORK(task) ((BenkeiScriptCharaWork *)&(task)->work.E.buf[0])

typedef struct BenkeiEbenkeiWork {
    /* 0x00 */ BenkeiEbenkeiSubWork *work;
} BenkeiEbenkeiWork;  // size = 0x4

#define BENKEI_EBENKEI_WORK(task) ((BenkeiEbenkeiWork *)&(task)->work.E.buf[0])

Task *benkei_start_task(Task *parent, TaskFunc func, unsigned char category,
                        unsigned short wave_no);
void benkei_load_waves(void);
void benkei_tinfo_load_sprites(void);
void benkei_tinfo_free_sprites(void);
void benkei_tinfo_task(Task *task, ObjSolid *obj);
void benkei_tinfo_delete(Task *task);
void benkei_tinfo_set_time(Task *task, int seconds);
int benkei_tinfo_get_time(Task *task);
void benkei_tinfo_set_icons(Task *task, int icons);
Task *benkei_tinfo_create(Task *parent, int x, int y, int draw_list);
void benkei_talker_setup(Task *task, unsigned int flags);
void benkei_talker_main(Task *task, ObjSolid *obj);
void benkei_talker_init(Task *task, ObjSolid *obj);
void benkei_idle(Task *task, ObjSolid *obj);
void benkei_koro_main(Task *task, ObjSolid *obj);
signed char benkei_koro_get_state(Task *task);
void benkei_koro_set_pos(Task *task, float x, float y, float z);
void benkei_atari_main(Task *task, ObjSolid *obj);
void benkei_sasuke_main(Task *task, ObjSolid *obj);
void benkei_chara_main(Task *task, ObjSolid *obj);
int benkei_chara_is_done(Task *task);
void benkei_chara_restart(Task *task);
void benkei_get_pos(Task *task, float *x, float *y, float *z);
void benkei_chara_set_state(Task *task, int state);
signed char benkei_chara_get_icons_left(Task *task);
void benkei_bowling_main(Task *header, ObjSolid *model);
void Ebenkei(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_BENKEI_H
