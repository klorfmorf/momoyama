#ifndef GLOGO_GLOGO_H
#define GLOGO_GLOGO_H

#include "common.h"
#include "task.h"
#include "sys/obj.h"

typedef struct GlogoWork {
    /* 0x00 */ int timer;
    /* 0x04 */ int state;
    /* 0x08 */ int alpha;
    /* 0x0C */ Task *model_task;
    /* 0x10 */ Task *back_task;
    /* 0x14 */ Task *front_task;
    /* 0x18 */ Task *camera_task;
    /* 0x1C */ Task *light_task;
    /* 0x20 */ int running;
} GlogoWork;  // size = 0x24

#define GLOGO_WORK(task) ((GlogoWork *)(task)->work.words)

typedef struct GlogoModelWork {
    /* 0x00 */ unsigned char unk_00[0x4];
    /* 0x04 */ unsigned short rot_y;
    /* 0x06 */ unsigned char unk_06[0x2];
    /* 0x08 */ float x;
    /* 0x0C */ float y;
    /* 0x10 */ float z;
    /* 0x14 */ int loop;
    /* 0x18 */ float speed;
} GlogoModelWork;  // size = 0x1C

#define GLOGO_MODEL_WORK(task) ((GlogoModelWork *)(task)->work.words)

typedef struct GlogoTexWork {
    /* 0x00 */ ObjGbg *image;
} GlogoTexWork;  // size = 0x4

#define GLOGO_TEX_WORK(task) ((GlogoTexWork *)(task)->work.words)

void glogo_main(Task *task, ObjSolid *obj);
Task *glogo_new(void);
int glogo_delete(Task *task);
int glogo_is_running(Task *task);
void glogo_model_main(Task *task, ObjSolid *obj);
Task *glogo_model_new(Task *task);
void glogo_nop(void);
void glogo_nop_2(void);
int glogo_model_is_playing(Task *task);
void glogo_tex_main(Task *task, ObjSolid *obj);
Task *glogo_tex_new(Task *task);
void glogo_tex_delete(void);
void glogo_tex_set_image(Task *task, unsigned char *image, int width, int height);
void glogo_tex_set_blend(Task *task, int flags, int alpha);
void glogo_tex_set_pos(Task *task, int x, int y);
void glogo_nop_3(void);

#endif  // GLOGO_GLOGO_H
