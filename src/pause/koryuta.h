#ifndef PAUSE_KORYUTA_H
#define PAUSE_KORYUTA_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"
#include "sys/yamamoto.h"

typedef struct KoryutaBodyWork {
    /* 0x00 */ Link3DWork link;
    /* 0x30 */ Task *next;
} KoryutaBodyWork;  // size = 0x34

#define KORYUTA_BODY_WORK(task) ((KoryutaBodyWork *)(task)->work.words)

typedef struct KoryutaWork {
    /* 0x00 */ Link3DWork link;
    /* 0x30 */ Task *camera;
    /* 0x34 */ Task *head;
    /* 0x38 */ Task *body;
    /* 0x3C */ unsigned char unk_3c[0x4];
    /* 0x40 */ float from_x;
    /* 0x44 */ float from_y;
    /* 0x48 */ float from_z;
    /* 0x4C */ float to_x;
    /* 0x50 */ float to_y;
    /* 0x54 */ float to_z;
    /* 0x58 */ float pitch;
    /* 0x5C */ float yaw;
    /* 0x60 */ float roll;
    /* 0x64 */ float turn;
    /* 0x68 */ float start_yaw;
    /* 0x6C */ int frames;
    /* 0x70 */ int timer;
    /* 0x74 */ int state;
    /* 0x78 */ int done;
} KoryutaWork;  // size = 0x7C

#define KORYUTA_WORK(task) ((KoryutaWork *)(task)->work.words)

typedef struct DinfoWork {
    /* 0x00 */ Gfx *gfx;
    /* 0x04 */ int place;
    /* 0x08 */ int x;
    /* 0x0C */ int y;
} DinfoWork;  // size = 0x10

#define DINFO_WORK(task) ((DinfoWork *)(task)->work.words)

void koryuta_body_main(Task *body, ObjSolid *obj);
void koryuta_body_update_all(Task *body);
void koryuta_body_scale(Task *body, float scale);
Task *koryuta_body_create(Task *task, int segment);
void koryuta_head_main(Task *task, ObjSolid *obj);
void koryuta_head_scale(Task *task, float scale);
Task *koryuta_head_create(Task *task);
void koryuta_main(Task *koryuta, ObjSolid *obj);
int koryuta_is_done(Task *koryuta);
Task *koryuta_create(Task *task, float x, float y, float z, float to_x, float to_y, float to_z);
void dinfo_main(Task *dinfo, ObjSolid *obj);
void dinfo_delete(Task *dinfo);
void dinfo_set_place(Task *dinfo, int place);
Task *dinfo_create(Task *task, int x, int y, int draw_list);
void koryuta_fade_out(Task *atlas, ObjSolid *obj);
void koryuta_wait_flight(Task *atlas, ObjSolid *obj);
void koryuta_select_place(Task *atlas, ObjSolid *obj);
void koryuta_fly_to_place(Task *atlas, ObjSolid *obj);

#endif  // PAUSE_KORYUTA_H
