/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_yae_data.h"
#include "files/enums.h"
#include "gfx/yae/yae.h"
#include "gfx/yae_motion/yae_motion.h"

// clang-format off

// <<<<< data >>>>>
PlFaceFrame g_pl_yae_data_face_default[] = {
    { TEX_yae_face01_Ytex, 1 }, { 0, 0 }, { TEX_yae_face01_Ytex, 1 }, { 0, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_idle[] = {
    { TEX_yae_face01_Ytex, 22 }, { TEX_yae_face02_Ytex, 23 }, { TEX_yae_face03_Ytex, 24 }, { TEX_yae_face04_Ytex, 26 },
    { TEX_yae_face01_Ytex, 48 }, { TEX_yae_face02_Ytex, 49 }, { TEX_yae_face03_Ytex, 50 }, { TEX_yae_face04_Ytex, 52 },
    { 0xFF, 0 }, { TEX_yae_face01_Ytex, 22 }, { TEX_yae_face02_Ytex, 23 }, { TEX_yae_face03_Ytex, 24 },
    { TEX_yae_face04_Ytex, 26 }, { TEX_yae_face01_Ytex, 48 }, { TEX_yae_face02_Ytex, 49 }, { TEX_yae_face03_Ytex, 50 },
    { TEX_yae_face04_Ytex, 52 }, { 0xFF, 0 }, { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_low_health_idle[] = {
    { TEX_yae_face05_Ytex, 1 }, { TEX_yae_face06_Ytex, 2 }, { TEX_yae_face07_Ytex, 3 }, { TEX_yae_face06_Ytex, 4 },
    { TEX_yae_face05_Ytex, 5 }, { TEX_yae_face08_Ytex, 7 }, { 0xFF, 0 }, { TEX_yae_face05_Ytex, 1 },
    { TEX_yae_face06_Ytex, 2 }, { TEX_yae_face07_Ytex, 3 }, { TEX_yae_face06_Ytex, 4 }, { TEX_yae_face05_Ytex, 5 },
    { TEX_yae_face08_Ytex, 7 }, { 0xFF, 0 }, { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_mermaid_change[] = {
    { TEX_yae_face04_Ytex, 2 }, { 0xFF, 0 }, { TEX_yae_face04_Ytex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_walk[] = {
    { TEX_yae_face01_Ytex, 2 }, { 0xFF, 0 }, { TEX_yae_face01_Ytex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_jump[] = {
    { TEX_yae_face09_Ytex, 2 }, { 0xFF, 0 }, { TEX_yae_face09_Ytex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_hurt[] = {
    { TEX_yae_face10_Ytex, 2 }, { 0xFF, 0 }, { TEX_yae_face10_Ytex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_teeter[] = {
    { TEX_yae_face11_Ytex, 2 }, { 0xFF, 0 }, { TEX_yae_face11_Ytex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_push[] = {
    { TEX_yae_face12_Ytex, 2 }, { 0xFF, 0 }, { TEX_yae_face12_Ytex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_bazooka[] = {
    { TEX_yae_face04_Ytex, 9 }, { TEX_yae_face12_Ytex, 14 }, { TEX_yae_face01_Ytex, 31 }, { 0xFF, 0 },
    { TEX_yae_face01_Ytex, 9 }, { TEX_yae_face12_Ytex, 14 }, { TEX_yae_face01_Ytex, 31 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_bazooka_air[] = {
    { TEX_yae_face04_Ytex, 1 }, { TEX_yae_face12_Ytex, 5 }, { TEX_yae_face01_Ytex, 7 }, { 0xFF, 0 },
    { TEX_yae_face01_Ytex, 1 }, { TEX_yae_face12_Ytex, 5 }, { TEX_yae_face01_Ytex, 7 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_bazooka_prone[] = {
    { TEX_yae_face04_Ytex, 11 }, { TEX_yae_face12_Ytex, 17 }, { TEX_yae_face01_Ytex, 31 }, { 0xFF, 0 },
    { TEX_yae_face01_Ytex, 11 }, { TEX_yae_face12_Ytex, 17 }, { TEX_yae_face01_Ytex, 31 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_yae_data_face_item_get[] = {
    { TEX_yae_face13_Ytex, 2 }, { 0xFF, 0 }, { TEX_yae_face13_Ytex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlAct g_pl_yae_data_actions[] = {
    PL_ACT(g_yae_motion_idle, 40, 0, 0, g_yae_motion_low_health_idle, 9, 18, g_pl_yae_data_face_idle),
    PL_ACT(g_yae_motion_low_health_idle, 20, 0, g_yae_se_low_health_idle, g_yae_motion_hot_idle, 7, 14, g_pl_yae_data_face_low_health_idle),
    PL_ACT(g_yae_motion_hot_idle, 40, 0, 0, g_yae_motion_cold_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_cold_idle, 40, 0, 0, g_yae_motion_impatient_idle_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_impatient_idle_start, 50, 1, 0, g_yae_motion_impatient_idle_loop, 2, 4, g_pl_yae_data_face_mermaid_change),
    PL_ACT(g_yae_motion_impatient_idle_loop, 20, 1, 0, g_yae_motion_tiptoe, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_impatient_idle_loop, 100, 1, 0, g_yae_motion_tiptoe, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_impatient_idle_loop, 100, 1, 0, g_yae_motion_tiptoe, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_tiptoe, 20, 0, g_yae_se_tiptoe, g_yae_motion_stroll, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_stroll, 60, 0, g_yae_se_stroll, g_yae_motion_walk, 2, 4, g_pl_yae_data_face_walk),
#ifdef JAPAN_0
    PL_ACT(g_yae_motion_walk, 60, 0, g_yae_se_walk, g_yae_motion_run, 2, 4, g_pl_yae_data_face_walk),
#else
    PL_ACT(g_yae_motion_walk, 40, 0, g_yae_se_walk, g_yae_motion_run, 2, 4, g_pl_yae_data_face_walk),
#endif
    PL_ACT(g_yae_motion_run, 120, 0, g_yae_se_run, g_yae_motion_stop_start, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_stop_start, 80, 1, 0, g_yae_motion_stop_end, 2, 4, g_pl_yae_data_face_jump),
    PL_ACT(g_yae_motion_stop_end, 100, 1, 0, g_yae_motion_stop_turn_around, 2, 4, g_pl_yae_data_face_jump),
    PL_ACT(g_yae_motion_stop_turn_around, 80, 1, 0, g_yae_motion_lie_down, 2, 4, g_pl_yae_data_face_jump),
    PL_ACT(g_yae_motion_lie_down, 120, 1, 0, g_yae_motion_prone_idle, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_prone_idle, 40, 0, 0, g_yae_motion_crawl, 2, 4, g_pl_yae_data_face_walk),
#ifdef JAPAN_0
    PL_ACT(g_yae_motion_crawl, 60, 0, 0, g_yae_motion_prone_stand_up, 2, 4, g_pl_yae_data_face_walk),
#else
    PL_ACT(g_yae_motion_crawl, 60, 0, g_yae_se_crawl, g_yae_motion_prone_stand_up, 2, 4, g_pl_yae_data_face_walk),
#endif
    PL_ACT(g_yae_motion_prone_stand_up, 100, 1, 0, g_yae_motion_jump_start, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_jump_start, 120, 1, 0, g_yae_motion_jump_apex, 2, 4, g_pl_yae_data_face_jump),
    PL_ACT(g_yae_motion_jump_start, 120, 1, 0, g_yae_motion_jump_apex, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_jump_apex, 100, 1, 0, g_yae_motion_fall, 2, 4, g_pl_yae_data_face_jump),
    PL_ACT(g_yae_motion_fall, 100, 1, 0, g_yae_motion_hard_landing, 2, 4, g_pl_yae_data_face_jump),
    PL_ACT(g_yae_motion_hard_landing, 60, 1, 0, g_yae_motion_soft_landing, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_soft_landing, 100, 1, 0, g_yae_motion_hurt_start, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_hurt_start, 110, 1, 0, g_yae_motion_burnt, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_hurt_start, 120, 1, 0, g_yae_motion_burnt, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_hurt_start, 170, 1, 0, g_yae_motion_burnt, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_burnt, 100, 1, 0, g_yae_motion_hurt_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_burnt, 100, 1, 0, g_yae_motion_hurt_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_burnt, 100, 1, 0, g_yae_motion_hurt_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_hurt_swimming, 40, 1, 0, g_yae_motion_knockback_start, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_knockback_start, 100, 0, 0, g_yae_motion_die, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_die, 100, 1, 0, g_yae_motion_knocked_forward, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_knocked_forward, 100, 0, 0, g_yae_motion_knocked_back, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_knocked_back, 100, 1, 0, g_yae_motion_knocked_forward_stand_up, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_knocked_forward_stand_up, 100, 1, 0, g_yae_motion_knocked_forward_jump_up, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_knocked_forward_jump_up, 100, 1, 0, g_yae_motion_knockback_stand_up, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_knockback_stand_up, 100, 1, 0, g_yae_motion_knockback_jump_up, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_knockback_jump_up, 100, 1, 0, g_yae_motion_faint, 2, 4, g_pl_yae_data_face_default),
#ifdef EUROPE
    PL_ACT(g_yae_motion_faint, 48, 1, g_yae_se_faint, g_yae_motion_faint_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_faint, 120, 1, g_yae_se_faint, g_yae_motion_faint_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_faint, 120, 1, g_yae_se_faint, g_yae_motion_faint_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_hurt_swimming, 48, 1, 0, g_yae_motion_knockback_start, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_faint_swimming, 96, 1, 0, g_yae_motion_slide_kung_fu, 2, 4, g_pl_yae_data_face_hurt),
#else
    PL_ACT(g_yae_motion_faint, 40, 1, g_yae_se_faint, g_yae_motion_faint_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_faint, 100, 1, g_yae_se_faint, g_yae_motion_faint_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_faint, 100, 1, g_yae_se_faint, g_yae_motion_faint_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_hurt_swimming, 40, 1, 0, g_yae_motion_knockback_start, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_faint_swimming, 80, 1, 0, g_yae_motion_slide_kung_fu, 2, 4, g_pl_yae_data_face_hurt),
#endif
    PL_ACT(g_yae_motion_slide_kung_fu, 100, 0, 0, g_yae_motion_slide_kung_fu_stand_up, 2, 4, g_pl_yae_data_face_teeter),
    PL_ACT(g_yae_motion_slide_kung_fu_stand_up, 40, 1, 0, g_yae_motion_slide, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_slide, 100, 0, 0, g_yae_motion_slide_stand_up, 2, 4, g_pl_yae_data_face_teeter),
    PL_ACT(g_yae_motion_slide_stand_up, 100, 1, 0, g_yae_motion_ladder_climb_up, 2, 4, g_pl_yae_data_face_walk),
#ifdef JAPAN_0
    PL_ACT(g_yae_motion_ladder_climb_up, 100, 0, g_yae_se_ladder_climb_up, g_yae_motion_ladder_climb_off_top, 2, 4, g_pl_yae_data_face_walk),
#else
    PL_ACT(g_yae_motion_ladder_climb_up, 90, 0, g_yae_se_ladder_climb_up, g_yae_motion_ladder_climb_off_top, 2, 4, g_pl_yae_data_face_walk),
#endif
    PL_ACT(g_yae_motion_ladder_climb_off_top, 100, 1, g_yae_se_ladder_climb_off_top, g_yae_motion_ladder_climb_down, 2, 4, g_pl_yae_data_face_walk),
#ifdef JAPAN_0
    PL_ACT(g_yae_motion_ladder_climb_down, 100, 0, g_yae_se_ladder_climb_down, g_yae_motion_ladder_idle, 2, 4, g_pl_yae_data_face_walk),
#else
    PL_ACT(g_yae_motion_ladder_climb_down, 90, 0, g_yae_se_ladder_climb_down, g_yae_motion_ladder_idle, 2, 4, g_pl_yae_data_face_walk),
#endif
    PL_ACT(g_yae_motion_ladder_idle, 20, 0, 0, g_yae_motion_hang_idle, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_idle, 20, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_ladder_climb_off_top, -100, 1, 0, g_yae_motion_ladder_climb_down, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_hang_idle, 60, 0, 0, g_yae_motion_hang_climb_up, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_hang_climb_up, 100, 1, 0, g_yae_motion_hang_climb_down, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_hang_climb_down, 100, 1, 0, g_yae_motion_teeter_front, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_teeter_front, 60, 0, 0, g_yae_motion_teeter_right, 2, 4, g_pl_yae_data_face_teeter),
    PL_ACT(g_yae_motion_teeter_right, 60, 0, 0, g_yae_motion_teeter_back, 2, 4, g_pl_yae_data_face_teeter),
    PL_ACT(g_yae_motion_teeter_back, 60, 0, 0, g_yae_motion_teeter_left, 2, 4, g_pl_yae_data_face_teeter),
    PL_ACT(g_yae_motion_teeter_left, 60, 0, 0, g_yae_motion_swim_idle, 2, 4, g_pl_yae_data_face_teeter),
#ifdef JAPAN_0
    PL_ACT(g_yae_motion_swim_idle, 20, 0, 0, g_yae_motion_swim, 9, 18, g_pl_yae_data_face_idle),
    PL_ACT(g_yae_motion_swim, 20, 0, g_yae_se_swim, g_yae_motion_swim_start, 9, 18, g_pl_yae_data_face_idle),
    PL_ACT(g_yae_motion_swim_start, 200, 1, 0, g_yae_motion_push_start, 9, 18, g_pl_yae_data_face_idle),
    PL_ACT(g_yae_motion_swim_start, -200, 1, 0, g_yae_motion_push_start, 9, 18, g_pl_yae_data_face_idle),
#else
    PL_ACT(g_yae_motion_swim_idle, 20, 0, 0, g_yae_motion_swim, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_swim, 20, 0, g_yae_se_swim, g_yae_motion_swim_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_swim_start, 200, 1, 0, g_yae_motion_push_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_swim_start, -200, 1, 0, g_yae_motion_push_start, 2, 4, g_pl_yae_data_face_default),
#endif
    PL_ACT(g_yae_motion_push_start, 200, 1, 0, g_yae_motion_push, 2, 4, g_pl_yae_data_face_push),
    PL_ACT(g_yae_motion_push, 20, 0, 0, g_yae_motion_pull_start, 2, 4, g_pl_yae_data_face_push),
    PL_ACT(g_yae_motion_push_start, -200, 1, 0, g_yae_motion_push, 2, 4, g_pl_yae_data_face_push),
    PL_ACT(g_yae_motion_pull_start, 200, 1, 0, g_yae_motion_pull, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_pull, 20, 0, 0, g_yae_motion_push_to_pull, 2, 4, g_pl_yae_data_face_push),
    PL_ACT(g_yae_motion_pull_start, -200, 1, 0, g_yae_motion_pull, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_push_to_pull, 200, 1, 0, g_yae_motion_pick_up, 2, 4, g_pl_yae_data_face_push),
    PL_ACT(g_yae_motion_push_to_pull, -200, 1, 0, g_yae_motion_pick_up, 2, 4, g_pl_yae_data_face_push),
    PL_ACT(g_yae_motion_pick_up, 80, 1, 0, g_yae_motion_pick_up_idle, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_pick_up_idle, 40, 0, 0, g_yae_motion_throw_start, 9, 18, g_pl_yae_data_face_idle),
    PL_ACT(g_yae_motion_throw_start, 40, 1, 0, g_yae_motion_throw_end, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_throw_end, 100, 1, 0, g_yae_motion_carry, 2, 4, g_pl_yae_data_face_push),
#ifdef JAPAN_0
    PL_ACT(g_yae_motion_carry, 40, 0, 0, g_yae_motion_look_up, 2, 4, g_pl_yae_data_face_push),
#else
    PL_ACT(g_yae_motion_carry, 40, 0, g_yae_se_carry, g_yae_motion_look_up, 2, 4, g_pl_yae_data_face_push),
#endif
    PL_ACT(g_yae_motion_idle, 20, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 20, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_look_up, 20, 0, 0, g_yae_motion_look_down, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 20, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_look_down, 20, 0, 0, g_yae_motion_whack_1, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_whack_1, 140, 1, g_yae_se_whack_1, g_yae_motion_whack_2, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_whack_2, 80, 1, g_yae_se_whack_2, g_yae_motion_whack_3, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_whack_3, 140, 1, g_yae_se_whack_3, g_yae_motion_whack_1_stop, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_whack_1_stop, 160, 1, 0, g_yae_motion_whack_2_stop, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_whack_2_stop, 120, 1, 0, g_yae_motion_whack_3_stop, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_whack_3_stop, 140, 1, 0, g_yae_motion_whack_air, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_whack_air, 80, 1, g_yae_se_whack_air, g_yae_motion_whack_prone, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_whack_prone, 100, 1, g_yae_se_whack_prone, g_yae_motion_level_2_whack_1, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_level_2_whack_1, 140, 1, g_yae_se_level_2_whack_1, g_yae_motion_level_2_whack_2, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_2_whack_2, 80, 1, g_yae_se_level_2_whack_2, g_yae_motion_level_2_whack_3, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_2_whack_3, 140, 1, g_yae_se_level_2_whack_3, g_yae_motion_level_2_whack_1_stop, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_2_whack_1_stop, 160, 1, 0, g_yae_motion_level_2_whack_2_stop, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_2_whack_2_stop, 120, 1, 0, g_yae_motion_level_2_whack_3_stop, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_2_whack_3_stop, 140, 1, 0, g_yae_motion_level_2_whack_air, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_2_whack_air, 80, 1, g_yae_se_level_2_whack_air, g_yae_motion_level_2_whack_prone, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_2_whack_prone, 100, 1, g_yae_se_level_2_whack_prone, g_yae_motion_level_3_whack_1, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_3_whack_1, 140, 1, g_yae_se_level_3_whack_1, g_yae_motion_level_3_whack_2, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_3_whack_2, 80, 1, g_yae_se_level_3_whack_2, g_yae_motion_level_3_whack_3, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_3_whack_3, 140, 1, g_yae_se_level_3_whack_3, g_yae_motion_level_3_whack_1_stop, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_3_whack_1_stop, 160, 1, 0, g_yae_motion_level_3_whack_2_stop, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_3_whack_2_stop, 120, 1, 0, g_yae_motion_level_3_whack_3_stop, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_3_whack_3_stop, 140, 1, 0, g_yae_motion_level_3_whack_air, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_3_whack_air, 80, 1, g_yae_se_level_3_whack_air, g_yae_motion_level_3_whack_prone, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_3_whack_prone, 100, 1, g_yae_se_level_3_whack_prone, g_yae_motion_level_2_ken_shield_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_level_2_ken_shield_start, 100, 1, 0, g_yae_motion_level_2_ken_shield_hold, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_level_2_ken_shield_hold, 100, 0, 0, g_yae_motion_level_2_ken_shield_end, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_level_2_ken_shield_end, 100, 1, 0, g_yae_motion_level_3_ken_shield_start, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_level_3_ken_shield_start, 100, 1, 0, g_yae_motion_level_3_ken_shield_hold, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_level_3_ken_shield_hold, 100, 0, 0, g_yae_motion_level_3_ken_shield_end, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_level_3_ken_shield_end, 100, 1, 0, g_yae_motion_koryuuta_no_fue, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_koryuuta_no_fue, 40, 1, 0, g_yae_motion_koryuuta_no_fue_end, 2, 4, g_pl_yae_data_face_mermaid_change),
    PL_ACT(g_yae_motion_koryuuta_no_fue_end, 40, 1, 0, g_yae_motion_bazooka, 2, 4, g_pl_yae_data_face_walk),
    PL_ACT(g_yae_motion_bazooka, 80, 1, 0, g_yae_motion_bazooka_air, 4, 8, g_pl_yae_data_face_bazooka),
    PL_ACT(g_yae_motion_bazooka_air, 60, 1, 0, g_yae_motion_bazooka_prone, 4, 8, g_pl_yae_data_face_bazooka_air),
    PL_ACT(g_yae_motion_bazooka_prone, 100, 1, 0, g_yae_motion_ningyo_henge_start, 4, 8, g_pl_yae_data_face_bazooka_prone),
    PL_ACT(g_yae_motion_bazooka, 80, 1, 0, g_yae_motion_bazooka_air, 4, 8, g_pl_yae_data_face_bazooka),
    PL_ACT(g_yae_motion_bazooka_air, 60, 1, 0, g_yae_motion_bazooka_prone, 4, 8, g_pl_yae_data_face_bazooka_air),
    PL_ACT(g_yae_motion_bazooka_prone, 100, 1, 0, g_yae_motion_ningyo_henge_start, 4, 8, g_pl_yae_data_face_bazooka_prone),
    PL_ACT(g_yae_motion_ningyo_henge_start, 40, 1, g_yae_se_ningyo_henge_start, g_yae_motion_ningyo_henge_end, 2, 4, g_pl_yae_data_face_mermaid_change),
    PL_ACT(g_yae_motion_ningyo_henge_end, 40, 1, 0, g_yae_motion_mermaid_idle, 2, 4, g_pl_yae_data_face_mermaid_change),
    PL_ACT(g_yae_motion_ningyo_henge_end, -40, 1, 0, g_yae_motion_mermaid_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_ningyo_henge_start, -40, 1, 0, g_yae_motion_ningyo_henge_end, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_idle, 20, 0, 0, g_yae_motion_mermaid_swim_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_swim_start, 100, 1, 0, g_yae_motion_mermaid_swim, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_swim, 20, 0, g_yae_se_mermaid_swim, g_yae_motion_mermaid_swim_end, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_swim_end, 100, 1, 0, g_yae_motion_mermaid_attack_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_attack_start, 60, 1, 0, g_yae_motion_mermaid_attack, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_attack, 20, 0, 0, g_yae_motion_mermaid_attack_glide, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_attack_glide, 40, 0, 0, g_yae_motion_mermaid_attack_end, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_attack_end, 200, 1, 0, g_yae_motion_mermaid_hurt, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_attack_end, 200, 1, 0, g_yae_motion_mermaid_hurt, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_attack_start, 60, 1, 0, g_yae_motion_mermaid_attack, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_hurt, 60, 1, 0, g_yae_motion_mermaid_faint, 2, 4, g_pl_yae_data_face_default),
#ifdef EUROPE
    PL_ACT(g_yae_motion_mermaid_faint, 60, 1, 0, g_yae_motion_item_get, 2, 4, g_pl_yae_data_face_default),
#else
    PL_ACT(g_yae_motion_mermaid_faint, 50, 1, 0, g_yae_motion_item_get, 2, 4, g_pl_yae_data_face_default),
#endif
    PL_ACT(g_yae_motion_idle, 100, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_run, 100, 0, 0, g_yae_motion_stop_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_stop_start, 100, 1, 0, g_yae_motion_stop_end, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_low_health_idle, 100, 0, 0, g_yae_motion_hot_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 20, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_pick_up, 80, 1, 0, g_yae_motion_pick_up_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_pick_up_idle, 40, 0, 0, g_yae_motion_throw_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_throw_start, 40, 1, 0, g_yae_motion_throw_end, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_throw_end, 100, 1, 0, g_yae_motion_carry, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_idle, 40, 0, 0, g_yae_motion_mermaid_swim_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_swim_start, 100, 1, 0, g_yae_motion_mermaid_swim, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_swim, 80, 0, 0, g_yae_motion_mermaid_swim_end, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_mermaid_hurt, 80, 1, 0, g_yae_motion_mermaid_faint, 2, 4, g_pl_yae_data_face_default),
#ifdef EUROPE
    PL_ACT(g_yae_motion_mermaid_faint, 120, 1, 0, g_yae_motion_item_get, 2, 4, g_pl_yae_data_face_default),
#else
    PL_ACT(g_yae_motion_mermaid_faint, 100, 1, 0, g_yae_motion_item_get, 2, 4, g_pl_yae_data_face_default),
#endif
    PL_ACT(g_yae_motion_item_get, 40, 1, g_yae_se_item_get, g_yae_motion_call_impact, 2, 4, g_pl_yae_data_face_item_get),
    PL_ACT(g_yae_motion_item_get, 100, 1, 0, g_yae_motion_call_impact, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_item_get, 100, 1, 0, g_yae_motion_call_impact, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_item_get, 100, 1, 0, g_yae_motion_call_impact, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_call_impact, 100, 1, 0, g_yae_motion_weird_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_weird_idle, 100, 0, 0, g_yae_motion_pump_muscles, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_pump_muscles, 100, 0, 0, g_yae_motion_gasp, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_gasp, 100, 1, 0, g_yae_motion_sad, 2, 4, g_pl_yae_data_face_default),
    PL_ACT_LAST(g_yae_motion_sad, 100, 1, 0, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_pick_up, 100, 1, 0, g_yae_motion_pick_up_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_jump_start, 60, 1, 0, g_yae_motion_jump_apex, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_jump_start, 100, 1, 0, g_yae_motion_jump_apex, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_fall, 100, 1, 0, g_yae_motion_hard_landing, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_fall, 100, 1, 0, g_yae_motion_hard_landing, 2, 4, g_pl_yae_data_face_default),
#ifdef EUROPE
    PL_ACT(g_yae_motion_faint, 48, 1, 0, g_yae_motion_faint_swimming, 2, 4, g_pl_yae_data_face_hurt),
#elif defined(JAPAN_0)
    PL_ACT(g_yae_motion_faint, 40, 1, 0, g_yae_motion_faint_swimming, 2, 4, g_pl_yae_data_face_default),
#else
    PL_ACT(g_yae_motion_faint, 40, 1, 0, g_yae_motion_faint_swimming, 2, 4, g_pl_yae_data_face_hurt),
#endif
    PL_ACT(g_yae_motion_run, 100, 0, g_yae_se_run, g_yae_motion_stop_start, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_burnt, 100, 1, 0, g_yae_motion_hurt_swimming, 2, 4, g_pl_yae_data_face_hurt),
    PL_ACT(g_yae_motion_idle, 100, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 1, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_idle, 100, 0, 0, g_yae_motion_low_health_idle, 2, 4, g_pl_yae_data_face_default),
    PL_ACT(g_yae_motion_gasp, 100, 1, 0, g_yae_motion_sad, 2, 4, g_pl_yae_data_face_default),
};
// clang-format on
