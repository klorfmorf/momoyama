#ifndef BOSS3D_BOSS3D_BATTLE_H
#define BOSS3D_BOSS3D_BATTLE_H

#include "common.h"
#include "task.h"
#include "boss3d/boss3d.h"

#define BScockpit_explosions     work.BS.buf00.task
#define BSsparks_parent          work.BS.buf00.task
#define BSsparks_variant         work.BS.buf01.i
#define BSdebris_parent          work.BS.buf00.task
#define BSdebris_variant         work.BS.buf01.i
#define BSexplosions_target      work.BS.buf00.task
#define BSexplosions_debris_wait work.BS.buf01.i
#define BSexplosions_sd_wait     work.BS.buf02.i
#define BSexplosions_shake_wait  work.BS.buf03.i
#define BSroad_z                 work.BS.buf00.i
#define BSwin_eye_x              work.BS.buf00.fl
#define BSwin_light_x            work.BS.buf01.fl
#define BSwin_fill_a             work.BS.buf02.u

void boss3d_battle_staff_roll_init(Task *task, ObjSolid *obj);
void boss3d_battle_staff_roll_load(Task *task, ObjSolid *obj);
void boss3d_battle_init(Task *task, ObjSolid *obj);
void boss3d_battle_main(Task *task, ObjSolid *obj);
void boss3d_battle_wait_result(Task *task, ObjSolid *obj);
void boss3d_battle_nop(Task *task, ObjSolid *obj);
void boss3d_battle_cam_init(Task *task, ObjSolid *obj);
void boss3d_battle_cam_main(Task *task, ObjSolid *obj);
void boss3d_battle_cockpit_init(Task *task, ObjSolid *obj);
void boss3d_battle_cockpit_enter(Task *task, ObjSolid *obj);
void boss3d_battle_cockpit_main(Task *task, ObjSolid *obj);
void boss3d_battle_cockpit_leave(Task *task, ObjSolid *obj);
void boss3d_battle_sight_init(Task *task, ObjSolid *obj);
void boss3d_battle_sight_main(Task *task, ObjSolid *obj);
void boss3d_battle_sight2_init(Task *task, ObjSolid *obj);
void boss3d_battle_sight2_main(Task *task, ObjSolid *obj);
void boss3d_battle_cockpit_model_init(Task *task, ObjSolid *obj);
void boss3d_battle_cockpit_model_main(Task *task, ObjSolid *obj);
int boss3d_battle_add_gauge(int amount);
unsigned short boss3d_battle_hit_flash(void);
Task *boss3d_battle_sparks_create(Task *task, unsigned char variant);
void boss3d_battle_sparks_main(Task *task, ObjSolid *obj);
Task *boss3d_battle_debris_create(Task *task, unsigned char variant);
void boss3d_battle_debris_main(Task *task, ObjSolid *obj);
Task *boss3d_battle_explosions_create(Task *task);
void boss3d_battle_explosions_main(Task *task, ObjSolid *obj);
void boss3d_battle_stage_init(Task *task, ObjSolid *obj);
void boss3d_battle_stage_main(Task *task, ObjSolid *obj);
void boss3d_battle_ctrl_main(Task *task, ObjSolid *obj);
void boss3d_battle_ground_init(Task *task, ObjSolid *obj);
void boss3d_battle_still_road_init(Task *task, ObjSolid *obj);
void boss3d_battle_still_road_idle(Task *task, ObjSolid *obj);
void boss3d_battle_road_init(Task *task, ObjSolid *obj);
void boss3d_battle_road_main(Task *task, ObjSolid *obj);
void boss3d_battle_road_piece_init(Task *task, ObjSolid *obj);
void boss3d_battle_road_piece_main(Task *task, ObjSolid *obj);
void boss3d_battle_sea_init(Task *task, ObjSolid *obj);
void boss3d_battle_sea_main(Task *task, ObjSolid *obj);
void boss3d_battle_ripple_update(Task *task);
void TAI_ripple(Task *task, ObjSolid *obj);
void boss3d_battle_ripple_follow(Task *task, ObjSolid *obj);
void boss3d_battle_sea_model_init(Task *task, ObjSolid *obj);
void boss3d_battle_sea_model_2_init(Task *task, ObjSolid *obj);
void boss3d_battle_sea_model_main(Task *task, ObjSolid *obj);
void boss3d_battle_ground_reset(Task *task, ObjSolid *obj);
void boss3d_battle_ground_nop(Task *task, ObjSolid *obj);
void boss3d_battle_fill_init(Task *task, ObjSolid *obj);
void boss3d_battle_fill_main(Task *task, ObjSolid *obj);
void boss3d_battle_fill_set(unsigned short r, unsigned short g, unsigned short b, unsigned short a,
                            unsigned char mode);
void boss3d_battle_fill_noise(unsigned short a, unsigned char mode);
void boss3d_battle_check_hits(Task *task, ObjSolid *obj);
void boss3d_battle_win_demo_start(void);
void IMPACT_WINING_DEMO0_tsk(Task *task, ObjSolid *obj);
void boss3d_battle_win_demo_1(Task *task, ObjSolid *obj);
void boss3d_battle_win_model_main(Task *task, ObjSolid *obj);
void boss3d_battle_win_model_2_main(Task *task, ObjSolid *obj);
void boss3d_battle_closeup_start(void);
void boss3d_battle_closeup_nop(Task *task, ObjSolid *obj);
void boss3d_battle_clear_screen(Task *task);
void boss3d_battle_set_scissor(Task *task);
void boss3d_battle_set_view_scissor(Task *task);
int boss3d_battle_impact_hit(Task *task);

extern Boss3d *boss3D_all_work;

#endif  // BOSS3D_BOSS3D_BATTLE_H
