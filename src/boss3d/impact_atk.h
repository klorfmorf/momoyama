#ifndef BOSS3D_IMPACT_ATK_H
#define BOSS3D_IMPACT_ATK_H

#include "common.h"
#include "math_types.h"
#include "task.h"

#define IMPACT_ATK_FLY_EXPLOSION           0
#define IMPACT_ATK_FLY_SMOKE_WHITE         1
#define IMPACT_ATK_FLY_FLASH_FALL          2
#define IMPACT_ATK_FLY_SMOKE_DARK          3
#define IMPACT_ATK_FLY_SMOKE_GRAY          4
#define IMPACT_ATK_FLY_FLASH_FRONT         5
#define IMPACT_ATK_FLY_DUST                6
#define IMPACT_ATK_FLY_SMOKE_FRONT_DARK    7
#define IMPACT_ATK_FLY_SMOKE_FRONT_LIGHT   8
#define IMPACT_ATK_FLY_SMOKE_BLUE          9

#define IMPACT_ATK_SCATTER_EXPLOSION       0
#define IMPACT_ATK_SCATTER_SMOKE_WHITE     1
#define IMPACT_ATK_SCATTER_FLASH           2
#define IMPACT_ATK_SCATTER_SMOKE_DARK      3
#define IMPACT_ATK_SCATTER_EXPLOSION_FRONT 4
#define IMPACT_ATK_SCATTER_BUBBLE          5
#define IMPACT_ATK_SCATTER_SMOKE_GRAY      6
#define IMPACT_ATK_SCATTER_DEBRIS          7
#define IMPACT_ATK_SCATTER_BUBBLE_2        8
#define IMPACT_ATK_SCATTER_SPARK_GATHER    9
#define IMPACT_ATK_SCATTER_SMOKE_SLOW      10

typedef enum ImpactAtk {
    IMPACT_ATK_PUNCH_RIGHT = 10,
    IMPACT_ATK_PUNCH_LEFT = 11,
    IMPACT_ATK_PUNCH_LEFT_END = 12,
    IMPACT_ATK_PUNCH_RIGHT_LIGHT = 13,
    IMPACT_ATK_PIPE = 20,
    IMPACT_ATK_PIPE_SWING = 21,
    IMPACT_ATK_PIPE_SWING_BACK = 22,
    IMPACT_ATK_KICK_RIGHT = 30,
    IMPACT_ATK_KICK_LEFT = 31,
    IMPACT_ATK_KICK = 32,
    IMPACT_ATK_NGA_HOU = 40,
    IMPACT_ATK_NGA_HOU_2P = 41,
    IMPACT_ATK_GUARD_RIGHT = 50,
    IMPACT_ATK_GUARD_LEFT = 51,
    IMPACT_ATK_RUSH = 60,
    IMPACT_ATK_RUSH_END = 61,
    IMPACT_ATK_KOBAN = 70,
    IMPACT_ATK_MISSILES = 71,
    IMPACT_ATK_KOBAN_2P = 100,
    IMPACT_ATK_DONE = 255
} ImpactAtk;

typedef struct ImpactAtkNgaHouView {
    /* 0x00 */ float distance;
    /* 0x04 */ float height;
    /* 0x08 */ short turn;
    /* 0x0C */ float dist_speed;
    /* 0x10 */ float height_speed;
    /* 0x14 */ short turn_speed;
    /* 0x16 */ unsigned char unk_16[0x2];
} ImpactAtkNgaHouView;  // size = 0x18

typedef struct ImpactAtkBeamKind {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ short unk_0c;
    /* 0x0E */ unsigned char unk_0e[0x2];
} ImpactAtkBeamKind;  // size = 0x10

typedef struct ImpactAtkRushPoint {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ unsigned int unk_0c;
} ImpactAtkRushPoint;  // size = 0x10

typedef struct ImpactAtkSwellKind {
    /* 0x00 */ float growth;
    /* 0x04 */ float max_scale;
    /* 0x08 */ float fade_scale;
    /* 0x0C */ float fade_speed;
    /* 0x10 */ unsigned short r;
    /* 0x12 */ unsigned short g;
    /* 0x14 */ unsigned short b;
    /* 0x16 */ unsigned short r2;
    /* 0x18 */ unsigned short g2;
    /* 0x1A */ unsigned short b2;
} ImpactAtkSwellKind;  // size = 0x1C

#define Oline_x               work[0].fl
#define Oline_y               work[1].fl
#define Oline_z               work[2].fl
#define Oline_length          work[3].i

#define BSpipe_state          work.BS.slot_0.i
#define BSpipe_head           work.BS.slot_1.task
#define BSpipe_head_pipe      work.BS.buf00.task
#define BSpipe_head_held      work.BS.buf04.task
#define BSpipe_head_hit_x     work.BS.buf05.fl
#define BSpipe_head_hit_y     work.BS.buf06.fl
#define BSpipe_head_hit_z     work.BS.buf07.fl
#define BSarm_yaw             work.BS.buf05.i
#define BSarm_pitch           work.BS.buf06.i
#define BSarm_base_yaw        work.BS.buf07.i
#define BSarm_base_pitch      work.BS.buf08.i
#define BSarm_part            work.BS.buf09.obj
#define BSarm_kind            work.BS.buf10.i
#define BSarm_x               work.BS.buf11.i
#define BSarm_y               work.BS.buf12.i
#define BSarm_z               work.BS.buf13.i
#define BSarm_hit_x           work.BS.buf16.fl
#define BSarm_hit_y           work.BS.buf17.fl
#define BSarm_hit_z           work.BS.buf18.fl
#define BSpunch_grow          work.BS.buf00.fl
#define BSpunch_shrink        work.BS.buf01.fl
#define BSpunch_hold          work.BS.buf02.i
#define BSpunch_flag          work.BS.buf04.p
#define BSpipe_grow           work.BS.buf00.fl
#define BSpipe_port           work.BS.buf01.i
#define BSpipe_rx             work.BS.buf02.u
#define BSpipe_ry             work.BS.buf03.u
#define BSpipe_swing_grow     work.BS.buf00.fl
#define BSpipe_swing_port     work.BS.buf01.i
#define BSpipe_swing_spin     work.BS.buf02.i
#define BSpipe_swing_yaw      work.BS.buf03.i
#define BSpipe_swing_count    work.BS.buf04.i
#define BSpipe_swing_sway     work.BS.buf14.i
#define BSkoban_x             work.BS.buf00.fl
#define BSkoban_z             work.BS.buf01.fl
#define BSmissile_trail       work.BS.slot_0.p
#define BSmissile_trail_len   work.BS.slot_1.i
#define BSmissile_trail_count work.BS.slot_2.u
#define BSmissile_kind        work.BS.buf00.i
#define BSmissile_aim_x       work.BS.buf03.fl
#define BSmissile_aim_y       work.BS.buf04.fl
#define BSmissile_aim_z       work.BS.buf05.fl
#define BSmissile_aim_vx      work.BS.buf06.fl
#define BSmissile_aim_vy      work.BS.buf07.fl
#define BSmissile_aim_vz      work.BS.buf08.fl
#define BSrush_hit_side       work.BS.buf00.i
#define BSrush_hit_spark_wait work.BS.buf01.i
#define BSrush_hit_sd_wait    work.BS.buf02.i
#define BSrush_hit_sd_alt     work.BS.buf03.i
#define BSrush_fist_yaw       work.BS.buf00.i
#define BSrush_fist_pitch     work.BS.buf01.i
#define BSrush_fist_owner     work.BS.buf03.task
#define BSrush_time           work.BS.buf00.i
#define BSrush_step           work.BS.buf01.u
#define BSrush_fist_idx       work.BS.buf02.u
#define BSrush_pitch          work.BS.buf05.i
#define BSrush_yaw            work.BS.buf06.i
#define BSafterimage_alpha    work.BS.buf00.i
#define BSguard_released      work.BS.slot_0.i
#define BSguard_port          work.BS.buf00.i
#define BSguard_arm           work.BS.buf01.i
#define BSguard_x             work.BS.buf02.fl
#define BSguard_y             work.BS.buf03.fl
#define BSguard_z             work.BS.buf04.fl
#define BSguard_wait          work.BS.buf04.i
#define BSkick_frame          work.BS.buf02.fl
#define BSnga_hou_yaw         work.BS.buf00.u
#define BSnga_hou_roll        work.BS.buf01.i
#define BSnga_hou_stretch     work.BS.buf02.u
#define BSnga_hou_size        work.BS.buf03.fl
#define BSnga_hou_alpha       work.BS.buf04.i
#define BSnga_hou_pl          work.BS.buf05.i
#define BSnga_hou_shot        work.BS.buf06.i
#define BSnga_hou_hold        work.BS.buf07.i
#define BSnga_hou_cam_dist    work.BS.buf07.fl
#define BSnga_hou_cam_height  work.BS.buf08.fl
#define BSnga_hou_cam_turn    work.BS.buf09.i
#define BSecho_source         work.BS.buf00.task
#define BShit_mark_alpha      work.BS.buf00.i
#define BSeffect_r            work.BS.buf00.i
#define BSeffect_g            work.BS.buf01.i
#define BSeffect_b            work.BS.buf02.i
#define BSeffect_images       work.BS.buf03.p
#define BSeffect_glist        work.BS.buf06.p
#define BSeffect_priority     work.BS.buf04.i
#define BSeffect_speed        work.BS.buf05.u
#define BSaura_alpha          work.BS.buf00.fl
#define BSaura_source         work.BS.buf01.task
#define BSaura_y              work.BS.buf02.fl
#define BSswell_kind          work.BS.buf00.i
#define BSswell_alpha         work.BS.buf01.fl
#define BSwake_alpha          work.BS.buf00.fl
#define BSring_alpha          work.BS.buf00.fl
#define BSbubble_wobble       work.BS.buf00.fl
#define BSbubble_x            work.BS.buf01.fl
#define BSbubble_z            work.BS.buf02.fl

void impact_atk_ctrl(int port, int port2);
unsigned char impact_atk_start(unsigned char command, int port);
unsigned char impact_atk_sub_start(unsigned char command, int port);
int impact_atk_cut_time(unsigned char value);
unsigned char impact_atk_count_press(unsigned char *counter, unsigned char value);
void impact_atk_read_rush_command(int port);
void impact_atk_read_nga_hou_command(int port);
void impact_atk_read_kick_command(int port);
#ifndef JAPAN_0
void impact_atk_nop(void);
#endif
void impact_atk_read_guard_command(int port);
int impact_atk_punch_create(int kind, float scale, float grow, float shrink, float life,
                            unsigned char hit_kind);
void impact_atk_punch_init(Task *task, ObjSolid *obj);
void impact_atk_punch_out(Task *task, ObjSolid *obj);
void impact_atk_punch_hold(Task *task, ObjSolid *obj);
void impact_atk_punch_back(Task *task, ObjSolid *obj);
void impact_atk_punch_end(Task *task, ObjSolid *obj);
void impact_atk_punch_stop(Task *task, ObjSolid *obj);
void impact_atk_punch_hit_hard(Task *shot, Task *target);
void impact_atk_punch_hit(Task *shot, Task *target);
void impact_atk_arm_aim(Task *task);
int impact_atk_pipe_create(int kind, int port, float scale, float grow);
void impact_atk_pipe_init(Task *task, ObjSolid *obj);
void impact_atk_pipe_out(Task *task, ObjSolid *obj);
void impact_atk_pipe_main(Task *task, ObjSolid *obj);
void impact_atk_pipe_back(Task *task, ObjSolid *obj);
void impact_atk_pipe_end(Task *task, ObjSolid *obj);
void impact_atk_pipe_head_hide(Task *task, ObjSolid *obj);
void impact_atk_pipe_head_init(Task *task, ObjSolid *obj);
void impact_atk_pipe_head_fly(Task *task, ObjSolid *obj);
void impact_atk_pipe_head_return(Task *task);
void impact_atk_pipe_head_back(Task *task, ObjSolid *obj);
void impact_atk_pipe_head_end(Task *task, ObjSolid *obj);
void impact_atk_pipe_head_hold(Task *task, ObjSolid *obj);
float impact_atk_pipe_head_links(Task *head, Task *hook);
int impact_atk_pipe_swing_create(int kind, int port, float scale, float grow);
void impact_atk_pipe_swing_out(Task *task, ObjSolid *obj);
void impact_atk_pipe_swing_main(Task *task, ObjSolid *obj);
void impact_atk_pipe_swing_wait(Task *task, ObjSolid *obj);
void impact_atk_pipe_swing_turn(Task *task, ObjSolid *obj);
void impact_atk_pipe_swing_back(Task *task, ObjSolid *obj);
void impact_atk_pipe_swing_pull(Task *task, ObjSolid *obj);
void impact_atk_pipe_swing_return(Task *task, ObjSolid *obj);
void impact_atk_pipe_swing_count(Task *task);
void impact_atk_pipe_swing_hit(Task *chain, Task *target);
int impact_atk_koban_create(int side, float size);
void impact_atk_koban_fly(Task *task, ObjSolid *obj);
void impact_atk_koban_vanish(Task *task, ObjSolid *obj);
void impact_atk_koban_end(Task *task, ObjSolid *obj);
void impact_atk_koban_bounce(Task *task, Task *target);
void impact_atk_koban_fly_off(Task *task, ObjSolid *obj);
void impact_atk_missiles_init(Task *task, ObjSolid *obj);
void impact_atk_missiles_main(Task *task, ObjSolid *obj);
int impact_atk_missile_create(int radius, int kind);
void impact_atk_missile_init(Task *task, ObjSolid *obj);
void impact_atk_missile_rise(Task *task, ObjSolid *obj);
void impact_atk_missile_fly(Task *task, ObjSolid *obj);
ObjSolid *impact_atk_missile_add_trail(Task *task);
ObjSolid *impact_atk_missile_set_trail(Task *task, ObjSolid *obj, int length, float scale);
ObjSolid *impact_atk_missile_cut_trail(Task *task, float scale);
void impact_atk_rush_init(Task *task, ObjSolid *obj);
void impact_atk_rush_main(Task *task, ObjSolid *obj);
int impact_atk_rush_fist_create(Task *task, int index, int kind, float scale, int yaw, int pitch);
void impact_atk_rush_fist_init(Task *task, ObjSolid *obj);
void impact_atk_rush_fist_fly(Task *task, ObjSolid *obj);
void impact_atk_rush_fist_back(Task *task, ObjSolid *obj);
void impact_atk_rush_fist_end(Task *task, ObjSolid *obj);
void impact_atk_rush_arm(int side, float rise);
int impact_atk_afterimage_create(Task *task);
void impact_atk_afterimage_main(Task *task, ObjSolid *obj);
void impact_atk_rush_hit_main(Task *task, ObjSolid *obj);
Task *impact_atk_guard_create(int kind, int port, float scale);
void impact_atk_guard_raise(Task *task, ObjSolid *obj);
void impact_atk_guard_wait(Task *task, ObjSolid *obj);
void impact_atk_guard_lower(Task *task, ObjSolid *obj);
void impact_atk_guard_hold(Task *task, ObjSolid *obj);
#ifndef JAPAN_0
void impact_atk_guard_nop(void);
#endif
void impact_atk_guard_end(Task *task, ObjSolid *obj);
int impact_atk_is_guard_released(Task *task);
void impact_atk_guard_place(Task *task);
int impact_atk_kick_create(float size, int side);
void impact_atk_kick_main(Task *task, ObjSolid *obj);
void impact_atk_kick_end(Task *task, ObjSolid *obj);
int impact_atk_nga_hou_create(float size, int player, int hold_time);
void impact_atk_nga_hou_launch(Task *task, ObjSolid *obj);
void impact_atk_nga_hou_charge(Task *task, ObjSolid *obj);
void impact_atk_nga_hou_fly(Task *task, ObjSolid *obj);
void impact_atk_nga_hou_push(Task *task, ObjSolid *obj);
void impact_atk_nga_hou_burst(Task *task, ObjSolid *obj);
void impact_atk_nga_hou_end(Task *task, ObjSolid *obj);
void impact_atk_nga_hou_held(Task *task, ObjSolid *obj);
void impact_atk_nga_hou_held_burst(Task *task, ObjSolid *obj);
unsigned short impact_atk_nga_hou_update_alpha(Task *task, float size);
unsigned short impact_atk_echo_update_alpha(Task *task, float size);
int impact_atk_nga_hou_hit(Task *task);
int impact_atk_nga_hou_catch(Task *task);
void impact_atk_nga_hou_cam(Task *task);
void impact_atk_nga_hou_scale(Task *task);
int impact_atk_echo_create(Task *task);
void impact_atk_echo_main(Task *task, ObjSolid *obj);
int impact_atk_hit_mark_create(Task *task, float x, float y, float z, float scale);
void impact_atk_hit_mark_main(Task *task, ObjSolid *obj);
void impact_atk_rush_sparks(Task *task, unsigned char side);
Task *impact_atk_effect_scatter_create(Task *boss, unsigned char kind, float scale,
                                       float scale_spread, float x, float y, float z,
                                       float spread_x, float spread_y, float spread_z);
Task *impact_atk_effect_fly_create(Task *task, float distance, unsigned char dir,
                                   unsigned char kind, float scale, float x, float y, float z);
Task *impact_atk_aura_create(Task *task, float offset_y);
void impact_atk_aura_grow(Task *task, ObjSolid *obj);
void impact_atk_aura_fade(Task *task, ObjSolid *obj);
float impact_atk_aura_color(Task *task);
Task *impact_atk_swell_create(unsigned char kind, float x, float y, float z);
void impact_atk_swell_main(Task *task, ObjSolid *obj);
void impact_atk_swell_color(Task *task, unsigned short r, unsigned short g, unsigned short b,
                            unsigned short r2, unsigned short g2, unsigned short b2,
                            unsigned short alpha);
int impact_atk_wake_create(Task *task);
void impact_atk_wake_main(Task *task, ObjSolid *obj);
int impact_atk_ring_create(Task *task, float x, float y, float z);
void impact_atk_ring_main(Task *task, ObjSolid *obj);
Task *impact_atk_bubble_create(Task *task, float scale, float x, float y, float z, float vel_x,
                               float vel_y, float vel_z);
Task *impact_atk_bubble_2_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                 float vel_y, float vel_z);
void impact_atk_bubble_main(Task *task, ObjSolid *obj);
Task *impact_atk_debris_create(Task *task, float scale, float x, float y, float z);
void impact_atk_debris_main(Task *task, ObjSolid *obj);
void impact_atk_effect_set_glist(Task *task);
Task *impact_atk_explosion_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                  float vel_y, float vel_z);
Task *impact_atk_explosion_front_create(Task *task, float scale, float x, float y, float z,
                                        float vel_x, float vel_y, float vel_z);
Task *impact_atk_explosion_set(Task *task, float scale, float x, float y, float z, float vel_x,
                               float vel_y, float vel_z);
Task *impact_atk_explosion_fall_create(Task *task, float scale, float x, float y, float z,
                                       float vel_x, float vel_y, float vel_z);
Task *impact_atk_explosion_2_fall_create(Task *task, float scale, float x, float y, float z,
                                         float vel_x, float vel_y, float vel_z);
Task *impact_atk_smoke_create(Task *task, float scale, float x, float y, float z, float vel_x,
                              float vel_y, float vel_z, unsigned short r, unsigned short g,
                              unsigned short b);
Task *impact_atk_smoke_front_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                    float vel_y, float vel_z, unsigned short r, unsigned short g,
                                    unsigned short b);
Task *impact_atk_smoke_speed_create(Task *task, float scale, unsigned char speed, float x, float y,
                                    float z, float vel_x, float vel_y, float vel_z,
                                    unsigned short r, unsigned short g, unsigned short b);
Task *impact_atk_smoke_set(Task *task, float scale, float x, float y, float z, float vel_x,
                           float vel_y, float vel_z, unsigned short r, unsigned short g,
                           unsigned short b);
Task *impact_atk_flash_create(Task *task, float scale, float x, float y, float z, float vel_x,
                              float vel_y, float vel_z);
Task *impact_atk_flash_fall_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                   float vel_y, float vel_z);
Task *impact_atk_flash_front_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                    float vel_y, float vel_z);
Task *impact_atk_burst_create(Task *task, float scale, float x, float y, float z, float vel_x,
                              float vel_y, float vel_z);
Task *impact_atk_burst_set(Task *task, float scale, float x, float y, float z);
Task *impact_atk_spray_create(Task *task, float scale, unsigned char speed, float x, float y,
                              float z, float vel_x, float vel_y, float vel_z);
Task *impact_atk_spray_2_create(Task *task, float scale, unsigned char speed, float x, float y,
                                float z, float vel_x, float vel_y, float vel_z);
void impact_atk_effect_main(Task *task, ObjSolid *obj);
void impact_atk_effect_fall_main(Task *task, ObjSolid *obj);
void impact_atk_effect_still_main(Task *task, ObjSolid *obj);
void impact_atk_anim_effect_main(Task *task, ObjSolid *obj);
void impact_atk_anim_effect_fall_main(Task *task, ObjSolid *obj);
void impact_atk_anim_effect_still_main(Task *task, ObjSolid *obj);
void impact_atk_fade_effect_main(Task *task, ObjSolid *obj);
void impact_atk_fade_effect_fall_main(Task *task, ObjSolid *obj);
void impact_atk_fade_effect_still_main(Task *task, ObjSolid *obj);

extern Gfx g_impact_atk_clear_dl[];
extern Gfx g_impact_atk_fill_sunset_dl[];
extern Gfx g_impact_atk_fill_sky_dl[];
extern Gfx g_impact_atk_fill_space_dl[];
extern Gfx g_impact_atk_flash_dl[];
extern Gfx g_impact_atk_noise_dl[];
extern Gfx g_impact_atk_geta_print_dl[];
extern Gfx g_impact_atk_palm_print_dl[];
extern Gfx g_impact_atk_tex_edge_dl[];
extern Gfx g_impact_atk_gauge_green_dl[];
extern Gfx g_impact_atk_gauge_red_dl[];
extern Gfx g_impact_atk_gauge_blue_dl[];
extern Gfx g_impact_atk_gauge_yellow_dl[];
extern Gfx g_impact_atk_fist_dl[];
extern Gfx g_impact_atk_xlu_dl[];
extern Gfx g_impact_atk_scene_dl[];
extern Gfx g_impact_atk_decal_dl[];
extern Gfx g_impact_atk_win_dl[];
extern Gfx g_impact_atk_opa_dl[];
extern Gfx g_impact_atk_koban_dl[];
extern Gfx g_impact_atk_afterimage_dl[];
extern Gfx g_impact_atk_glow_dl[];
extern Gfx g_impact_atk_fog_dl[];
extern Gfx g_impact_atk_fog_sunset_dl[];
extern Gfx g_impact_atk_fog_sky_dark_dl[];
extern Gfx g_impact_atk_fog_sky_dl[];
extern Gfx g_impact_atk_fog_space_dl[];
extern Gfx g_impact_atk_fog_space_glass_dl[];
extern Gfx g_impact_atk_double_dl[];
extern Gfx g_impact_atk_aura_dl[];
extern Gfx g_impact_atk_metal_dl[];
extern Gfx g_impact_atk_shine_dl[];
extern Gfx g_impact_atk_shine_gold_dl[];
extern Gfx g_impact_atk_shield_dl[];

#endif  // BOSS3D_IMPACT_ATK_H
