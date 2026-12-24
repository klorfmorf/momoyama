#ifndef BOSS3D_BALBERRA_H
#define BOSS3D_BALBERRA_H

#include "common.h"
#include "math_types.h"
#include "task.h"

#define BALBERRA_ATK_NONE            0
#define BALBERRA_ATK_WAVE_CANNON     1
#define BALBERRA_ATK_MAIN_GUNS       2
#define BALBERRA_ATK_LEFT_LAUNCHER   3
#define BALBERRA_ATK_RIGHT_LAUNCHER  4
#define BALBERRA_ATK_BOTTOM_LAUNCHER 5
#define BALBERRA_ATK_SMALL_PEACH     6

typedef struct BalberraPartSpec {
    /* 0x00 */ Vec3f offset;
    /* 0x0C */ unsigned int model;
    /* 0x10 */ unsigned char part_id;
    /* 0x11 */ unsigned char unk_11[0x3];
} BalberraPartSpec;  // size = 0x14

typedef struct BalberraShotSpec {
    /* 0x00 */ Vec3f velocity;
    /* 0x0C */ short timer;
    /* 0x0E */ short unk_0e;
} BalberraShotSpec;  // size = 0x10

#define BSpart_hp              work.BS.buf07.i
#define BSpart_flash           work.BS.buf08.i
#define BSpart_owner           work.BS.buf09.task
#define BSpart_anchor          work.BS.buf10.obj
#define BSnga_hit_x            work.BS.buf00.fl
#define BSnga_hit_z            work.BS.buf01.fl
#define BSbottom_launcher_step work.BS.buf00.u
#define BSlauncher_shots       work.BS.buf00.u
#define BSmain_gun_idx         work.BS.buf00.u
#define BSmain_gun_side        work.BS.buf01.i
#define BSbalberra_shot_idx    work.BS.buf00.u

void balberra_init(Task *task, ObjSolid *obj);
void balberra_check_stun(Task *task, ObjSolid *obj);
void balberra_enter(Task *task, ObjSolid *obj);
void balberra_enter_rise(Task *task, ObjSolid *obj);
void balberra_enter_talk(Task *task, ObjSolid *obj);
void balberra_main(Task *task, ObjSolid *obj);
void balberra_to_main(Task *task);
void balberra_nop(Task *task, ObjSolid *obj);
void boss3D_MOMO_nga_dmg1_tsk(Task *task, ObjSolid *obj);
void balberra_stun_sway(Task *task, ObjSolid *obj);
void balberra_nga_shake(Task *task, ObjSolid *obj);
void balberra_nga_hit_start(Task *task, ObjSolid *obj);
void balberra_nga_hit(Task *task, ObjSolid *obj);
void balberra_nga_hit_flash(Task *task, ObjSolid *obj);
void balberra_think(Task *task);
void balberra_script(Task *task);
void balberra_set_atk(Task *task, unsigned char attack, int delay);
void balberra_small_peach_start(Task *task, ObjSolid *obj);
void balberra_small_peach_move(Task *task, ObjSolid *obj);
void balberra_small_peach_launch(Task *task, ObjSolid *obj);
void balberra_small_peach_again(Task *task, ObjSolid *obj);
void balberra_small_peach_wait(Task *task, ObjSolid *obj);
void balberra_main_guns_start(Task *task, ObjSolid *obj);
void balberra_main_guns_lunge(Task *task, ObjSolid *obj);
void balberra_main_guns_back(Task *task, ObjSolid *obj);
void balberra_wave_cannon_start(Task *task, ObjSolid *obj);
void balberra_wave_cannon_move(Task *task, ObjSolid *obj);
void balberra_wave_cannon_fire(Task *task, ObjSolid *obj);
void balberra_left_launcher_start(Task *task, ObjSolid *obj);
void balberra_left_launcher(Task *task, ObjSolid *obj);
void balberra_right_launcher_start(Task *task, ObjSolid *obj);
void balberra_right_launcher(Task *task, ObjSolid *obj);
void balberra_bottom_launcher_start(Task *task, ObjSolid *obj);
void balberra_bottom_launcher(Task *task, ObjSolid *obj);
void balberra_defeat_start(Task *task, ObjSolid *obj);
void balberra_defeat(Task *task, ObjSolid *obj);
void balberra_defeat_burn(Task *task, ObjSolid *obj);
void balberra_end(Task *task, ObjSolid *obj);
void balberra_victory(Task *task, ObjSolid *obj);
void balberra_victory_drift(Task *task, ObjSolid *obj);
int balberra_core_create(Task *task);
void balberra_core_main(Task *task, ObjSolid *obj);
int balberra_bottom_launcher_create(Task *task);
void balberra_bottom_launcher_main(Task *task, ObjSolid *obj);
void balberra_bottom_launcher_broken(Task *task, ObjSolid *obj);
int balberra_wave_cannon_create(Task *task);
void balberra_wave_cannon_main(Task *task, ObjSolid *obj);
void balberra_wave_cannon_broken(Task *task, ObjSolid *obj);
Task *balberra_right_half_create(Task *task);
void balberra_right_half_main(Task *task, ObjSolid *obj);
void balberra_right_half_fall(Task *task, ObjSolid *obj);
void balberra_right_half_drop(Task *task, ObjSolid *obj);
Task *balberra_left_half_create(Task *task);
void balberra_left_half_main(Task *task, ObjSolid *obj);
void balberra_left_half_fall(Task *task, ObjSolid *obj);
void balberra_left_half_drop(Task *task, ObjSolid *obj);
Task *balberra_right_launcher_create(Task *task);
void balberra_right_launcher_main(Task *task, ObjSolid *obj);
void balberra_right_launcher_broken(Task *task, ObjSolid *obj);
Task *balberra_left_launcher_create(Task *task);
void balberra_left_launcher_main(Task *task, ObjSolid *obj);
void balberra_left_launcher_broken(Task *task, ObjSolid *obj);
Task *balberra_main_gun_create(Task *task, unsigned char index);
void balberra_main_gun_main(Task *task, ObjSolid *obj);
void balberra_main_gun_broken(Task *task, ObjSolid *obj);
void balberra_mace_create(Task *task, unsigned char index);
void balberra_main_gun_smoke(Task *task, unsigned char index);
void balberra_mace_fly(Task *task, ObjSolid *obj);
void balberra_mace_fall(Task *task, ObjSolid *obj);
void balberra_mace_hit(Task *task);
void MARBLE_set_sub(Task *task, unsigned char index);
void balberra_marble_main(Task *task, ObjSolid *obj);
void balberra_part_attach(Task *part, Task *owner, float x, float y, float z);
void balberra_part_place(Task *task);
int balberra_check(Task *task);
int balberra_check_part(Task *task);
unsigned char balberra_part_hit(Task *task);
void balberra_set_guard(Task *task);
void balberra_set_guard_hurt(Task *task);
void balberra_set_guard_demo(Task *task);
void balberra_set_guard_part(Task *task);
void balberra_set_guard_part_hurt(Task *task);
void balberra_stop_attacks(void);
int balberra_smoke(Task *task, float spread, float scale);

#endif  // BOSS3D_BALBERRA_H
