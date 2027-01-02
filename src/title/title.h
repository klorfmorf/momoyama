#ifndef TITLE_TITLE_H
#define TITLE_TITLE_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"
#include "sys/obj.h"

typedef enum TitleImpactAnim {
    TITLE_IMPACT_RAISE_HEAD = 5,
    TITLE_IMPACT_HEAD_RAISED = 6
} TitleImpactAnim;

typedef enum TitleMenu { TITLE_MENU_START = 0, TITLE_MENU_OPTION = 1 } TitleMenu;

typedef enum EplType {
    EPL_GOEMON = 0,
    EPL_EBISUMARU = 1,
    EPL_SASUKE = 2,
    EPL_YAE = 3,
    EPL_IMPACT = 4,
    EPL_KASHIWAGI = 5
} EplType;

typedef enum EplAnim {
    EPL_ANIM_GOEMON_POSE = 0,
    EPL_ANIM_GOEMON_WEAPON = 1,
    EPL_ANIM_GOEMON_FALL = 2,
    EPL_ANIM_GOEMON_RUN = 3,
    EPL_ANIM_GOEMON_FINAL = 4,
    EPL_ANIM_EBISUMARU_EAT = 5,
    EPL_ANIM_EBISUMARU_WEAPON = 6,
    EPL_ANIM_EBISUMARU_RUN = 7,
    EPL_ANIM_EBISUMARU_FINAL = 8,
    EPL_ANIM_SASUKE_RUN = 9,
    EPL_ANIM_SASUKE_JUMP = 10,
    EPL_ANIM_SASUKE_FALL = 11,
    EPL_ANIM_SASUKE_LAND = 12,
    EPL_ANIM_SASUKE_WEAPON = 13,
    EPL_ANIM_SASUKE_FINAL = 14,
    EPL_ANIM_YAE_HOLD_SPIRE = 15,
    EPL_ANIM_YAE_WEAPON = 16,
    EPL_ANIM_YAE_RUN = 17,
    EPL_ANIM_YAE_FINAL = 18,
    EPL_ANIM_IMPACT_FIGHT = 19,
    EPL_ANIM_KASHIWAGI_FIGHT = 20
} EplAnim;

typedef struct TitleFadeWork {
    /* 0x00 */ int phase;
    /* 0x04 */ int rise_frames;
    /* 0x08 */ int hold_frames;
    /* 0x0C */ int fall_frames;
    /* 0x10 */ int hold_count;
    /* 0x14 */ int running;
    /* 0x18 */ int target;
    /* 0x1C */ int destroy;
    /* 0x20 */ float level;
    /* 0x24 */ float step;
} TitleFadeWork;  // size = 0x28

#define TITLE_FADE_WORK(task) ((TitleFadeWork *)(task)->work.words)

typedef struct TitleLogoWork {
    /* 0x00 */ int fade_frames;
    /* 0x04 */ float x;
    /* 0x08 */ float y;
    /* 0x0C */ float z;
    /* 0x10 */ float vel_x;
    /* 0x14 */ float vel_y;
    /* 0x18 */ float vel_z;
    /* 0x1C */ int target_alpha;
    /* 0x20 */ int fade_count;
    /* 0x24 */ float alpha;
    /* 0x28 */ float alpha_step;
    /* 0x2C */ float zoom_speed;
    /* 0x30 */ float zoom_target;
    /* 0x34 */ unsigned char unk_34[0x4];
    /* 0x38 */ Gwords dl[4];
} TitleLogoWork;  // size = 0x58

#define TITLE_LOGO_WORK(task) ((TitleLogoWork *)(task)->work.words)

typedef struct TitleFootWork {
    /* 0x00 */ float frames;
    /* 0x04 */ unsigned char unk_04;
    /* 0x05 */ unsigned char loop;
    /* 0x06 */ unsigned char unk_06[0x2];
    /* 0x08 */ float anim_speed;
    /* 0x0C */ float x;
    /* 0x10 */ float y;
    /* 0x14 */ float z;
    /* 0x18 */ float target_y;
    /* 0x1C */ float rise_speed;
    /* 0x20 */ ObjSolid *model;
    /* 0x24 */ int scroll;
    /* 0x28 */ Gwords dl[10];
} TitleFootWork;  // size = 0x78

#define TITLE_FOOT_WORK(task) ((TitleFootWork *)(task)->work.words)

typedef struct TitleArmWork {
    /* 0x00 */ unsigned char unk_00[0x5];
    /* 0x05 */ unsigned char loop;
    /* 0x06 */ unsigned char unk_06[0x2];
    /* 0x08 */ float anim_speed;
    /* 0x0C */ unsigned char unk_0c[0x14];
    /* 0x20 */ ObjSolid *models[5];
    /* 0x34 */ int scroll;
    /* 0x38 */ Gwords dl[10];
} TitleArmWork;  // size = 0x88

#define TITLE_ARM_WORK(task) ((TitleArmWork *)(task)->work.words)

typedef struct TitleBodyWork {
    /* 0x00 */ float frames;
    /* 0x04 */ unsigned char unk_04;
    /* 0x05 */ unsigned char loop;
    /* 0x06 */ unsigned char unk_06[0x2];
    /* 0x08 */ float anim_speed;
    /* 0x0C */ float alpha;
    /* 0x10 */ float target_alpha;
    /* 0x14 */ float alpha_speed;
    /* 0x18 */ unsigned char unk_18[0x14];
    /* 0x2C */ ObjSolid *model;
    /* 0x30 */ int scroll;
    /* 0x34 */ unsigned char unk_34[0x4];
    /* 0x38 */ Gwords dl[11];
} TitleBodyWork;  // size = 0x90

#define TITLE_BODY_WORK(task) ((TitleBodyWork *)(task)->work.words)

typedef struct TitleEplWork {
    /* 0x00 */ unsigned char unk_00[0x4];
    /* 0x04 */ int loop;
    /* 0x08 */ float end_frame;
    /* 0x0C */ float anim_speed;
    /* 0x10 */ float frames;
    /* 0x14 */ float x;
    /* 0x18 */ float y;
    /* 0x1C */ float z;
    /* 0x20 */ int move_count;
    /* 0x24 */ float target_x;
    /* 0x28 */ float target_y;
    /* 0x2C */ float target_z;
    /* 0x30 */ float step_x;
    /* 0x34 */ float step_y;
    /* 0x38 */ float step_z;
    /* 0x3C */ unsigned short rot_y;
    /* 0x3E */ short turn_frames;
    /* 0x40 */ short turn_step;
    /* 0x42 */ unsigned char unk_42[0x2];
    /* 0x44 */ float vel_y;
    /* 0x48 */ float accel_y;
    /* 0x4C */ ObjSolid *model;
} TitleEplWork;  // size = 0x50

#define TITLE_EPL_WORK(task) ((TitleEplWork *)(task)->work.words)

typedef struct TitleImpactWork {
    /* 0x00 */ unsigned char unk_00[0x4];
    /* 0x04 */ int loop;
    /* 0x08 */ float anim_speed;
    /* 0x0C */ unsigned char unk_0c[0x4];
    /* 0x10 */ float x;
    /* 0x14 */ float y;
    /* 0x18 */ float z;
    /* 0x1C */ unsigned char unk_1c[0x20];
    /* 0x3C */ ObjSolid *model;
} TitleImpactWork;  // size = 0x40

#define TITLE_IMPACT_WORK(task) ((TitleImpactWork *)(task)->work.words)

typedef struct TitleBuildingWork {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ float vel_x;
    /* 0x10 */ float vel_y;
    /* 0x14 */ float vel_z;
    /* 0x18 */ unsigned short unused;
} TitleBuildingWork;  // size = 0x1C

#define TITLE_BUILDING_WORK(task) ((TitleBuildingWork *)(task)->work.words)

typedef struct TitleSelectWork {
    /* 0x00 */ int timer;
    /* 0x04 */ float x;
    /* 0x08 */ float y;
    /* 0x0C */ float z;
    /* 0x10 */ unsigned char prim_r;
    /* 0x11 */ unsigned char prim_g;
    /* 0x12 */ unsigned char prim_b;
    /* 0x13 */ unsigned char prim_a;
    /* 0x14 */ unsigned char unk_14[0x4];
    /* 0x18 */ unsigned short mode;
    /* 0x1A */ unsigned short decided;
    /* 0x1C */ unsigned short rot_y;
    /* 0x1E */ unsigned char unk_1e[0xA];
    /* 0x28 */ Gwords dl[3];
} TitleSelectWork;  // size = 0x40

#define TITLE_SELECT_WORK(task) ((TitleSelectWork *)(task)->work.words)

typedef struct TitleStartSelectWork {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ unsigned short rot_y;
} TitleStartSelectWork;  // size = 0x10

#define TITLE_START_SELECT_WORK(task) ((TitleStartSelectWork *)(task)->work.words)

typedef struct TitleSceneWork {
    /* 0x00 */ int phase;
    /* 0x04 */ unsigned char unk_04[0x4];
    /* 0x08 */ Task *logo;
    /* 0x0C */ Task *building2[2];
    /* 0x14 */ Task *buildings1[2];
    /* 0x1C */ Task *buildings2[3];
    /* 0x28 */ Task *buildings3[2];
    /* 0x30 */ unsigned char unk_30[0x4];
    /* 0x34 */ Task *light;
    /* 0x38 */ Task *camera;
    /* 0x3C */ Task *ortho_camera;
    /* 0x40 */ Task *start_selects[2];
    /* 0x48 */ Task *sun;
} TitleSceneWork;  // size = 0x4C

#define TITLE_SCENE_WORK(task) ((TitleSceneWork *)(task)->work.words)

typedef struct TitleBustWork {
    /* 0x00 */ unsigned char unk_00;
    /* 0x01 */ unsigned char loop;
    /* 0x02 */ signed char eye_alpha_set;
    /* 0x03 */ unsigned char unk_03;
    /* 0x04 */ unsigned short rot_y;
    /* 0x06 */ unsigned char unk_06[0x2];
    /* 0x08 */ float frames;
    /* 0x0C */ float anim_speed;
    /* 0x10 */ float x;
    /* 0x14 */ float target_x;
    /* 0x18 */ float step_x;
    /* 0x1C */ float y;
    /* 0x20 */ float target_y;
    /* 0x24 */ float step_y;
    /* 0x28 */ float z;
    /* 0x2C */ float target_z;
    /* 0x30 */ float step_z;
    /* 0x34 */ float alpha;
    /* 0x38 */ float target_alpha;
    /* 0x3C */ float alpha_step;
    /* 0x40 */ float eye_alpha;
    /* 0x44 */ float target_eye_alpha;
    /* 0x48 */ float eye_alpha_step;
    /* 0x4C */ float target_scale;
    /* 0x50 */ float scale_step;
    /* 0x54 */ ObjSolid *model;
    /* 0x58 */ ObjSolid *eyes;
    /* 0x5C */ unsigned char unk_5c[0x4];
    /* 0x60 */ Gfx dl[16];
} TitleBustWork;  // size = 0xE0

#define TITLE_BUST_WORK(task) (*(TitleBustWork **)(task)->work.words)

typedef struct TitleBgWork {
    /* 0x00 */ unsigned char unk_00[0x4];
    /* 0x04 */ int timer;
    /* 0x08 */ unsigned char unk_08[0x4];
    /* 0x0C */ float base_x;
    /* 0x10 */ float scroll_x;
    /* 0x14 */ float vel_x;
    /* 0x18 */ unsigned char unk_18[0x4];
    /* 0x1C */ float base_y;
    /* 0x20 */ float scroll_y;
    /* 0x24 */ float vel_y;
    /* 0x28 */ unsigned char unk_28[0x4];
    /* 0x2C */ ObjGbg *image;
} TitleBgWork;  // size = 0x30

#define TITLE_BG_WORK(task) ((TitleBgWork *)(task)->work.words)

typedef struct TitleDemoWork {
    /* 0x000 */ int state;
    /* 0x004 */ int timer;
    /* 0x008 */ Task *charas[4];
    /* 0x018 */ Task *prop;
    /* 0x01C */ Task *impact;
    /* 0x020 */ Task *kashiwagi;
    /* 0x024 */ Task *logo;
    /* 0x028 */ Task *building2[5];
    /* 0x03C */ Task *buildings1[6];
    /* 0x054 */ Task *buildings2[8];
    /* 0x074 */ Task *buildings3[2];
    /* 0x07C */ Task *building;
    /* 0x080 */ Task *objects[20];
    /* 0x0D0 */ Task *light;
    /* 0x0D4 */ Task *camera;
    /* 0x0D8 */ Task *fade;
    /* 0x0DC */ Task *bg;
    /* 0x0E0 */ int follow_camera;
    /* 0x0E4 */ int hold_y;
    /* 0x0E8 */ int bust_count;
    /* 0x0EC */ int scene1_loaded;
    /* 0x0F0 */ int unk_f0;
    /* 0x0F4 */ int scene3_loaded;
    /* 0x0F8 */ int unk_f8;
    /* 0x0FC */ int scene8_loaded;
    /* 0x100 */ int scene9_loaded;
    /* 0x104 */ int unk_104;
} TitleDemoWork;  // size = 0x108

#define TITLE_DEMO_WORK(task) (*(TitleDemoWork **)(task)->work.words)

typedef struct TitleState {
    /* 0x00 */ Task *select;
    /* 0x04 */ int phase;
    /* 0x08 */ unsigned char unk_08[0x8];
} TitleState;  // size = 0x10

void title_init(Task *task, ObjSolid *obj);
void title_main(Task *task, ObjSolid *obj);
void title_demo_main(Task *task, ObjSolid *obj);
Task *title_demo_new(Task *task);
void epl_main(Task *task, ObjSolid *obj);
Task *epl_new(Task *task, int type);
void *epl_delete(Task *task);
void epl_ani_set(Task *task, int anim, float delay);
void epl_set_frames(Task *task, float frames);
void epl_set_pos(Task *task, float x, float y, float z);
void epl_get_pos(Task *task, float *x, float *y, float *z);
void epl_nop(void);
void epl_nop_2(void);
void epl_move_to(Task *task, float x, float y, float z);
void epl_nop_3(void);
void epl_nop_4(void);
void epl_set_rot(Task *task, unsigned short rot);
void epl_set_vel_y(Task *task, float vel_y, float accel_y);
void epl_set_frame(Task *task, float frame);
void epl_scale(Task *task, float scale);
float epl_get_vel_y(Task *task);
void epl_set_texture(Task *task, unsigned int offset);
void impact_main(Task *task, ObjSolid *obj);
Task *impact_new(Task *task);
void *impact_delete(Task *task);
void impact_ani_set(Task *task, int anim, float delay);
void impact_nop(void);
void impact_set_pos(Task *task, float x, float y, float z);
void impact_set_frame(Task *task, float frame);
void impact_scale(Task *task, float scale);
void building_main(Task *task, ObjSolid *obj);
Task *building_new(Task *task, Gfx *model_dl, unsigned short wave_no);
void *building_delete(Task *task);
void building_set_pos(Task *task, float x, float y, float z);
void building_set_vel(Task *task, float vx, float vy, float vz);
void building_scale(Task *task, float scale);
void building_get_pos(Task *task, float *x, float *y, float *z);
void building2_main(Task *task, ObjSolid *obj);
Task *building2_new(Task *task);
void *building2_delete(Task *task);
void building2_set_pos(Task *task, float x, float y, float z);
void building2_set_unused(Task *task, unsigned short value);
void building2_get_pos(Task *task, float *x, float *y, float *z);
void logo_main(Task *task, ObjSolid *obj);
Task *logo_new(Task *task);
void *logo_delete(Task *task);
void logo_set_pos(Task *task, float x, float y, float z);
void logo_get_pos(Task *task, float *x, float *y, float *z);
void logo_set_vel(Task *task, float vx, float vy, float vz);
void logo_scale(Task *task, float scale);
void logo_set_fade_frames(Task *task, int frames);
void logo_fade_to(Task *task, int target);
void logo_nop(void);
void logo_set_alpha(Task *task, int level);
void logo_set_opaque(Task *task);
Gfx *logo_make_xlu_dl(Gfx *dl, int r, int g, int b, int a);
Gfx *logo_make_inter_dl(Gfx *dl, int r, int g, int b, int a);
Gfx *logo_make_edge_dl(Gfx *dl, int r, int g, int b, int a);
void logo_nop_2(void);
void title_tube_main(Task *task, ObjSolid *obj);
void title_tube_nop(void);
void title_tube_set_rot(Task *task, float rot);
Task *title_tube_new(Task *task, float x, float y, float z);
void *title_tube_delete(Task *task);
void title_foot_main(Task *task, ObjSolid *obj);
void title_foot_set_frames(Task *task, float frames);
void title_foot_set_anim(Task *task, int mode);
void title_foot_nop(void);
void title_foot_rise_to(Task *task, float target);
Task *title_foot_new(Task *task, float x, float y, float z);
void *title_foot_delete(Task *task);
void title_arm_main(Task *task, ObjSolid *obj);
Task *title_arm_new(Task *task, float x, float y, float z);
void *title_arm_delete(Task *task);
void title_body_main(Task *task, ObjSolid *obj);
void title_body_set_frames(Task *task, float frames);
void title_body_fade_to(Task *task, unsigned char target);
Task *title_body_new(Task *task, float x, float y, float z);
void *title_body_delete(Task *task);
void title_bust_main(Task *task, ObjSolid *obj);
void title_bust_set_anim(Task *task, int anim);
void title_bust_nop(void);
void title_bust_move_to(Task *task, float x, float y, float z);
void title_bust_nop_2(void);
void title_bust_set_frames(Task *task, float frames);
void title_bust_scale_to(Task *task, float scale);
void title_bust_set_scale(Task *task, float scale);
void title_bust_fade_to(Task *task, unsigned char alpha);
void title_bust_set_alpha(Task *task, unsigned char alpha);
void title_bust_fade_eyes_to(Task *task, unsigned char value);
void title_bust_set_eye_alpha(Task *task, unsigned char value);
Task *title_bust_new(Task *task, float x, float y, float z);
void *title_bust_delete(Task *task);
void bg_main(Task *task, ObjSolid *obj);
Task *bg_new(Task *task);
void *bg_delete(Task *task);
void bg_nop(void);
void bg_nop_2(void);
void bg_nop_3(void);
void bg_set_scroll(Task *task, float x, float y);
void bg_set_base(Task *task, float x, float y);
void bg_set_wave(Task *task, int wave_no);
void bg_get_size(Task *task, int *width, int *height);
void bg_get_scroll(Task *task, float *x, float *y);
Task *bgn_new(Task *task);
void *bgn_delete(Task *task);
void bgn_nop(void);
void bgn_nop_2(void);
void title_fade_main(Task *task, ObjSolid *obj);
Task *title_fade_new(Task *task, int r, int g, int b, int target, int rise_frames, int hold_frames,
                     int fall_frames);
void title_fade_nop(void);
void title_fade_delete(Task *task);
void title_fade_auto_delete(Task *task);
int title_demo_load_waves(int scene);
void title_demo_init(Task *task, ObjSolid *obj);
void title_scene_main(Task *task, ObjSolid *obj);
Task *title_new(Task *task);
void *title_delete(Task *task);
Task *title_copyright_new(Task *task);
void tselect_main(Task *task, ObjSolid *obj);
Task *tselect_new(Task *task);
void tselect_nop(void);
void tselect_set_timer(Task *task, int value);
void tselect_set_mode(Task *task, int mode);
unsigned short tselect_get_mode(Task *task);
void tselect_decide(Task *task);
void start_select_main(Task *task, ObjSolid *obj);
Task *start_select_new(Task *task);
void start_select_nop(void);
void start_select_set_pos(Task *task, float x, float y, float z);
void start_select_set_model(Task *task, unsigned int addr);
void title_sun_main(Task *task, ObjSolid *obj);
Task *title_sun_new(Task *task, float x, float y, float z);

#endif  // TITLE_TITLE_H
