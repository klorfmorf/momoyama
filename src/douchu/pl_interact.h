#ifndef DOUCHU_PL_INTERACT_H
#define DOUCHU_PL_INTERACT_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "douchu/pl_input.h"

typedef enum LadderInput {
    LADDER_INPUT_NONE = 0,
    LADDER_INPUT_UP = 1,
    LADDER_INPUT_DOWN = 2,
    LADDER_INPUT_DROP = 3,
    LADDER_INPUT_JUMP = 4,
    LADDER_INPUT_CLIMB_OFF = 5
} LadderInput;

int pl_interact_try_lift(Task *task, Task *list, unsigned short kind);
void pl_interact_lift_hold(Task *task, Task *target);
void pl_interact_lift_pose_held(Task *task, unsigned int joint, unsigned int pose);
void pl_interact_pose_obj_copy(ObjSolid *model, ObjSolid *target, unsigned int joint,
                               unsigned int pose);
void pl_interact_lift_release(Task *task);
void pl_interact_lift_throw(Task *task, float x, float y, float z);
Task *pl_interact_lift_get_held(Task *task);
int pl_interact_push_touch_powered(Task *task, unsigned short id);
int pl_interact_push_touch_test(Task *task, unsigned short id);
int pl_interact_get_box_side(float extent_z, float extent_x, float x, float y, float z);
void pl_interact_push_grab(Task *task, Task *target);
int pl_interact_push_block(Task *task, Task *target, int pull);
float pl_interact_get_push_speed_limit(Task *task, Task *target, int pull);
void pl_interact_push_release(Task *task);
int pl_interact_check_ladder(Task *task, unsigned short id);
int pl_interact_ladder_grab(Task *task, unsigned short id);
int pl_interact_ladder_grab_top(Task *task, unsigned short kind);
int pl_interact_is_ladder_side_free(ObjSolid *model, ObjSolid *target, float z, float x,
                                    float height);
void pl_interact_ladder_side_pos(ObjSolid *model, ObjSolid *target, float z, float x, Vec3f *pos,
                                 float height);
void pl_interact_ladder_place(Task *player, Task *target, float z, float x);
void pl_interact_ladder_place_copy(Task *player, Task *target, float z, float x);
void pl_interact_ladder_restore_pos(Task *task);
void pl_interact_ladder_release(Task *task);
void pl_interact_ladder_drop_back(Task *task);
void pl_interact_ladder_climb_off(Task *task);
void pl_interact_ladder_step(Task *task, int mode);
int pl_interact_ladder_read_input(Task *task);
int pl_interact_ladder_turn(Task *task);
void pl_interact_raise_cam_blend(Task *task, unsigned char frames);
int SLIDE_CK(Task *task);
void pl_interact_slide_enter(Task *task);
void pl_interact_slide_stop(Task *task);
void SLIDE_end(Task *task);
void pl_interact_magic_start(Task *task);
void pl_interact_magic_set_timer(Task *task);
void pl_interact_magic_cancel(Task *task);
void pl_interact_magic_countdown(Task *task);
void pl_interact_anim_speed_by_btn(Task *task, unsigned short button, float max, float min,
                                   float step);
int pl_interact_check_topknot_atk(Task *task);
int pl_interact_is_input_active(Task *task);
void pl_interact_idle_anim_list(Task *task, int kind, unsigned char type);
void pl_interact_stand(Task *task);
float pl_interact_parabola(float x, float k, float x0, float y0);
int pl_interact_is_in_idle_state(Task *task);
int pl_interact_is_goe_magic_on(Task *task);
int pl_interact_is_ebi_magic_on(Task *task);
int pl_interact_is_in_hurt_state(Task *task);
int pl_interact_is_in_mermaid_state(Task *task);
int pl_interact_is_in_mermaid_or_faint_state(Task *task);
int pl_interact_is_in_long_idle_state(void);
int pl_interact_is_in_faint_state(Task *task);
#ifndef JAPAN_0
int pl_interact_is_in_ladder_state(Task *task);
#endif
void pl_interact_water_dmg(Task *task);
void pl_interact_clear_pad(Task *task);
void pl_interact_attach_parts(Task *task, PlPart *parts);
void pl_interact_script_hold(void);
void pl_interact_script_release(void);
void pl_interact_air_step(Task *task, float first, float second, int no_cut);
int pl_interact_check_drum(Task *task);
void pl_interact_lower_height(Task *task);
void pl_interact_raise_height(Task *task);
int hang_space(float x, float y, float z);
int pl_interact_has_space(Task *task);
int pl_interact_has_space_to_hang(Vec3f *pos, Vec3f *dir);
void pl_interact_hang_drop_back(Task *task);

#endif  // DOUCHU_PL_INTERACT_H
