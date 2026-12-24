#ifndef GAMEOVER_GAMEOVER_H
#define GAMEOVER_GAMEOVER_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

#define LIGHT_DOWN(c, amount, done) \
    if ((c) > 32) {                 \
        (c) -= (amount);            \
        (done) = 0;                 \
    }

#define LIGHT_UP(c, step, amount, done) \
    if ((c) < 255 - (step)) {           \
        (c) += (amount);                \
        (done) = 0;                     \
    }

#define LIGHT_MID(c, step, amount, done) \
    if ((c) < 127 - (step)) {            \
        (c) += (amount);                 \
        (done) = 0;                      \
    } else if ((c) > (step) + 127) {     \
        (c) -= (amount);                 \
        (done) = 0;                      \
    }

typedef enum GameOverOption { GAMEOVER_TRY_AGAIN = 1, GAMEOVER_GOOD_BYE = 2 } GameOverOption;

typedef struct GameOverWork {
    /* 0x00 */ short phase;
    /* 0x02 */ short unk_02;
    /* 0x04 */ short option;
    /* 0x06 */ short state;
    /* 0x08 */ float spin_speed;
    /* 0x0C */ float turn_speed;
    /* 0x10 */ int nearer;
    /* 0x14 */ ObjSolid *red_oni_obj;
    /* 0x18 */ short red_oni_frames;
    /* 0x1A */ short red_oni_step;
    /* 0x1C */ unsigned char unk_1c[0x4];
    /* 0x20 */ short red_oni_hoop_frames;
    /* 0x22 */ short red_oni_hoop_step;
    /* 0x24 */ ObjSolid *blue_oni_obj;
    /* 0x28 */ short blue_oni_frames;
    /* 0x2A */ short blue_oni_step;
    /* 0x2C */ unsigned char unk_2c[0x4];
    /* 0x30 */ short blue_oni_hoop_frames;
    /* 0x32 */ short blue_oni_hoop_step;
    /* 0x34 */ unsigned char unk_34[0x4];
} GameOverWork;  // size = 0x38

typedef struct GameOverDynamic {
    /* 0x000 */ unsigned char unk_000[0x40];
    /* 0x040 */ Mtx look_at_mtx;
    /* 0x080 */ unsigned char unk_080[0xC0];
    /* 0x140 */ LookAt look_at;
    /* 0x160 */ unsigned char unk_160[0x40];
    /* 0x1A0 */ Gfx glist[2048];
} GameOverDynamic;  // size = 0x41A0

#define Gclimb      work.words[0].fl
#define Gswing      work.words[2].fl
#define Gangle      work.words[3].hu0
#define Gphase      work.words[4].sb0
#define Gnext_model work.words[4].sb1

void GAMEOVER_INIT_tsk(Task *task, ObjSolid *obj);
void gameover_main(Task *task, ObjSolid *obj);
void gameover_cam_still(Task *task, ObjSolid *obj);
void gameover_cam(Task *task, ObjSolid *obj);
void gameover_a_light(Task *task, ObjSolid *obj);
void gameover_a_light_2(Task *task, ObjSolid *obj);
void gameover_d_light(Task *task, ObjSolid *obj);
void gameover_d_light_2(Task *task, ObjSolid *obj);
void gameover_red_oni(Task *task, ObjSolid *obj);
void gameover_blue_oni(Task *task, ObjSolid *obj);
void gameover_red_oni_hoop(Task *task, ObjSolid *obj);
void gameover_blue_oni_hoop(Task *task, ObjSolid *obj);
void gameover_mirror_ball(Task *task, ObjSolid *obj);
void gameover_arrow(Task *task, ObjSolid *obj);
void gameover_floor_light(Task *task, ObjSolid *obj);
void gameover_spawn_spotlights(Task *task, ObjSolid *obj);
void gameover_spotlight(Task *task, ObjSolid *obj);
void gameover_bar(Task *task, ObjSolid *obj);
void gameover_flash(Task *task, ObjSolid *obj);
void create_sp_screen(Task *task);
int gameover_fade_light(AnimeLight *light, int mode, int step);
int gameover_loop_anim(Task *task, short length, short speed);

#endif  // GAMEOVER_GAMEOVER_H
