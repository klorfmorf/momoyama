#ifndef ENEMY_TLB_KIHACHI_DEMO_H
#define ENEMY_TLB_KIHACHI_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct KihachiDemoSubWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *kihachi;
    /* 0x08 */ Task *bubbles;
    /* 0x0C */ Task *mizuyura;
    /* 0x10 */ Task *light;
    /* 0x14 */ Task *cam;
    /* 0x18 */ AnimeCamera *key;
} KihachiDemoSubWork;  // size = 0x1C

typedef struct KihachiDemoWork {
    /* 0x00 */ KihachiDemoSubWork *work;
    /* 0x04 */ unsigned char unk_04[24];
    /* 0x1C */ unsigned short fov_angle;
} KihachiDemoWork;  // size = 0x20

#define KIHACHI_DEMO_WORK(task) ((KihachiDemoWork *)&(task)->work.E.buf[0])

#define Esisiodosi_state        work.E.buf[6].hu0
#define Eginneko_object         work.E.buf[7].task

void kihachi_demo_init(Task *task, ObjSolid *obj);
void kihachi_demo_wait_pl(Task *task, ObjSolid *obj);
void kihachi_demo_turn_pl(Task *task, ObjSolid *obj);
void kihachi_demo_set_cam(Task *task, ObjSolid *obj);
void kihachi_demo_first_contact(Task *task, ObjSolid *obj);
void kihachi_demo_second_contact(Task *task, ObjSolid *obj);
void kihachi_demo_end(Task *task, ObjSolid *obj);
void kihachi_demo_wait_again(Task *task, ObjSolid *obj);
void kihachi_demo_kihachi_init(Task *task, ObjSolid *obj);
void kihachi_demo_kihachi_hover(Task *task, ObjSolid *obj);
void kihachi_demo_mizupasha_init(Task *task, ObjSolid *obj);
void kihachi_demo_mizupasha_main(Task *task, ObjSolid *obj);
void kihachi_demo_mizuyura_init(Task *task, ObjSolid *obj);
void kihachi_demo_mizuyura_idle(Task *task, ObjSolid *obj);
void kihachi_demo_bubbles_init(Task *task, ObjSolid *obj);
void kihachi_demo_bubbles_main(Task *task, ObjSolid *obj);
void kihachi_demo_sisiodosi_init(Task *task, ObjSolid *obj);
void kihachi_demo_sisiodosi_wait_hit(Task *task, ObjSolid *obj);
void kihachi_demo_sisiodosi_tip(Task *task, ObjSolid *obj);
void kihachi_demo_sisiodosi_drop_ginneko(Task *task, ObjSolid *obj);
void kihachi_demo_sisiodosi_tip_back(Task *task, ObjSolid *obj);
void kihachi_demo_ginneko_init(Task *task, ObjSolid *obj);
void kihachi_demo_ginneko_fall(Task *task, ObjSolid *obj);
void kihachi_demo_wait_pl_near(Task *task, ObjSolid *obj);
void kihachi_demo_wait_pl_far(Task *task, ObjSolid *obj);
Gfx *kihachi_demo_env_color_dl(Task *task, int alpha, int r, int g, int b);

#endif  // ENEMY_TLB_KIHACHI_DEMO_H
