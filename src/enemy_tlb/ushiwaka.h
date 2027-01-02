#ifndef ENEMY_TLB_USHIWAKA_H
#define ENEMY_TLB_USHIWAKA_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct UshiwakaSubWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ Task *koro;
    /* 0x08 */ Task *cam;
    /* 0x0C */ Task *light;
    /* 0x10 */ AnimeCamera *key;
} UshiwakaSubWork;  // size = 0x14

typedef struct UshiwakaWork {
    /* 0x00 */ UshiwakaSubWork *work;
} UshiwakaWork;  // size = 0x4

#define USHIWAKA_WORK(task) ((UshiwakaWork *)&(task)->work.E.buf[0])

typedef struct UshiwakaDaimonjiWork {
    /* 0x00 */ Task *light;
} UshiwakaDaimonjiWork;  // size = 0x4

#define USHIWAKA_DAIMONJI_WORK(task) ((UshiwakaDaimonjiWork *)&(task)->work.E.buf[0])

void ushiwaka_init(Task *task, ObjSolid *obj);
void ushiwaka_wait_talk(Task *task, ObjSolid *obj);
void ushiwaka_normal_talk_start(Task *task, ObjSolid *obj);
void ushiwaka_normal_talk(Task *task, ObjSolid *obj);
void ushiwaka_normal_talk_end(Task *task, ObjSolid *obj);
void ushiwaka_talk_result(Task *task, ObjSolid *obj);
void ushiwaka_fish_reset(Task *task, ObjSolid *obj);
void ushiwaka_koro_talk_start(Task *task, ObjSolid *obj);
void ushiwaka_koro_talk(Task *task, ObjSolid *obj);
void ushiwaka_koro_set(Task *task, ObjSolid *obj);
void ushiwaka_koro_hold(Task *task, ObjSolid *obj);
void ushiwaka_koro_give(Task *task, ObjSolid *obj);
void ushiwaka_koro_anim_end(Task *task, ObjSolid *obj);
void ushiwaka_koro_talk_end(Task *task, ObjSolid *obj);
void ushiwaka_koro_cam_back(Task *task, ObjSolid *obj);
void ushiwaka_koro_done(Task *task, ObjSolid *obj);
void ushiwaka_demo_talk_start(Task *task, ObjSolid *obj);
void ushiwaka_demo_talk(Task *task, ObjSolid *obj);
void ushiwaka_demo_leave(Task *task, ObjSolid *obj);
void ushiwaka_demo_kill(Task *task, ObjSolid *obj);
void ushiwaka_nop(void);
void ushiwaka_demo2_init(Task *task, ObjSolid *obj);
void ushiwaka_demo2_wait_talk(Task *task, ObjSolid *obj);
void ushiwaka_demo2_talk_start(Task *task, ObjSolid *obj);
void ushiwaka_demo2_talk(Task *task, ObjSolid *obj);
void ushiwaka_demo2_cam_back(Task *task, ObjSolid *obj);
void ushiwaka_demo2_talk_done(Task *task, ObjSolid *obj);
void ushiwaka_demo2_result_talk(Task *task, ObjSolid *obj);
void ushiwaka_go_to_tansu(Task *task, ObjSolid *obj);
int ushiwaka_talk_start(Task *task, int talk);
void ushiwaka_fish_flags_clear(void);
void ushiwaka_fish_flags_set(void);
void ushiwaka_fish_set(Task *task);
void ushiwaka_ikesu_fish_set(Task *task);
void ushiwaka_ikesu_flags_set(void);
void ushiwaka_ikesu_flags_clear(void);
void ushiwaka_koro_init(Task *task, ObjSolid *obj);
void ushiwaka_koro_idle(Task *task, ObjSolid *obj);
void ushiwaka_oshou2_init(Task *task, ObjSolid *obj);
void ushiwaka_oshou2_talk(Task *task, ObjSolid *obj);
void ushiwaka_daimonji_init(Task *task, ObjSolid *obj);
void ushiwaka_daimonji_flicker(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_USHIWAKA_H
