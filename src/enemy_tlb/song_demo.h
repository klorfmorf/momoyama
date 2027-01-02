#ifndef ENEMY_TLB_SONG_DEMO_H
#define ENEMY_TLB_SONG_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct SongDemoWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *danshin;
    /* 0x08 */ Task *ranko;
    /* 0x0C */ Task *colon;
    /* 0x10 */ Task *baron;
    /* 0x14 */ Task *shalon;
    /* 0x18 */ Task *polon;
    /* 0x1C */ Task *otukitai[8];
    /* 0x3C */ Task *spotlights[2];
    /* 0x44 */ Task *yellow_light;
    /* 0x48 */ Task *stairs;
    /* 0x4C */ Task *butai_lights[2];
    /* 0x54 */ Task *curtain;
    /* 0x58 */ Task *decoration;
    /* 0x5C */ Task *light;
    /* 0x60 */ AnimeCamera *key;
    /* 0x64 */ Vp *viewport;
} SongDemoWork;  // size = 0x68

#define Ebutai_light_idx      work.E.buf[0].b0
#define Ebutai_light_dl       work.E.buf[2].gfx
#define Ebutai_light_scroll_s work.E.buf[3].b0
#define Ebutai_light_scroll_t work.E.buf[3].b1
#define Espotlight_side       work.E.buf[2].b0

void song_demo_init(Task *task, ObjSolid *obj);
void song_demo_set_stairs(Task *task, ObjSolid *obj);
void song_demo_wait(Task *task, ObjSolid *obj);
void song_demo_setup(Task *task, ObjSolid *obj);
void song_demo_main(Task *task, ObjSolid *obj);
void song_demo_stairs_init(Task *task, ObjSolid *obj);
void song_demo_stairs_wait(Task *task, ObjSolid *obj);
void song_demo_spotlight_init(Task *task, ObjSolid *obj);
void song_demo_spotlight_idle(Task *task, ObjSolid *obj);
void song_demo_butai_light_init(Task *task, ObjSolid *obj);
void song_demo_butai_light_main(Task *task, ObjSolid *obj);
void song_demo_yellow_light_init(Task *task, ObjSolid *obj);
void song_demo_nop(void);
void song_demo_curtain_init(Task *task, ObjSolid *obj);
void song_demo_curtain_idle(Task *task, ObjSolid *obj);
void song_demo_decoration_init(Task *task, ObjSolid *obj);
void song_demo_decoration_idle(Task *task, ObjSolid *obj);
void song_demo_danshin_init(Task *task, ObjSolid *obj);
void song_demo_danshin_idle(Task *task, ObjSolid *obj);
void song_demo_ranko_init(Task *task, ObjSolid *obj);
void song_demo_ranko_idle(Task *task, ObjSolid *obj);
void song_demo_colon_init(Task *task, ObjSolid *obj);
void song_demo_colon_idle(Task *task, ObjSolid *obj);
void song_demo_baron_init(Task *task, ObjSolid *obj);
void song_demo_baron_idle(Task *task, ObjSolid *obj);
void song_demo_shalon_init(Task *task, ObjSolid *obj);
void song_demo_shalon_idle(Task *task, ObjSolid *obj);
void song_demo_polon_init(Task *task, ObjSolid *obj);
void song_demo_polon_idle(Task *task, ObjSolid *obj);
void song_demo_otukitai_init(Task *task, ObjSolid *obj);
void song_demo_otukitai_idle(Task *task, ObjSolid *obj);
void song_demo_butai_light_scroll_by(Task *task, int scroll);
void song_demo_load_waves(void);
void song_demo_clear_waves(void);

#endif  // ENEMY_TLB_SONG_DEMO_H
