/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_goe_data.h"
#include "waves/enums.h"
#include "gfx/goemon/goemon.h"
#include "gfx/goemon_motion/goemon_motion.h"

// clang-format off

// <<<<< data >>>>>
PlFaceFrame g_pl_goe_data_face_default[] = {
    { TEX_goemon_face01_Gtex, 1 }, { 0, 0 }, { TEX_goemon_face01_Gtex, 1 }, { 0, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_idle[] = {
    { TEX_goemon_face02_Gtex, 1 }, { TEX_goemon_face03_Gtex, 3 }, { TEX_goemon_face04_Gtex, 5 }, { TEX_goemon_face03_Gtex, 7 },
    { TEX_goemon_face02_Gtex, 9 }, { TEX_goemon_face05_Gtex, 11 }, { TEX_goemon_face06_Gtex, 13 }, { TEX_goemon_face05_Gtex, 15 },
    { TEX_goemon_face02_Gtex, 16 }, { 0xFF, 0 }, { TEX_goemon_face02_Gtex, 1 }, { TEX_goemon_face03_Gtex, 3 },
    { TEX_goemon_face04_Gtex, 5 }, { TEX_goemon_face03_Gtex, 7 }, { TEX_goemon_face02_Gtex, 9 }, { TEX_goemon_face05_Gtex, 11 },
    { TEX_goemon_face06_Gtex, 13 }, { TEX_goemon_face05_Gtex, 15 }, { TEX_goemon_face02_Gtex, 16 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_low_health_idle[] = {
    { TEX_goemon_face07_Gtex, 2 }, { TEX_goemon_face08_Gtex, 5 }, { TEX_goemon_face09_Gtex, 8 }, { TEX_goemon_face10_Gtex, 11 },
    { TEX_goemon_face11_Gtex, 13 }, { TEX_goemon_face10_Gtex, 16 }, { TEX_goemon_face09_Gtex, 19 }, { TEX_goemon_face08_Gtex, 22 },
    { TEX_goemon_face07_Gtex, 23 }, { 0xFF, 0 }, { TEX_goemon_face07_Gtex, 2 }, { TEX_goemon_face08_Gtex, 5 },
    { TEX_goemon_face09_Gtex, 8 }, { TEX_goemon_face10_Gtex, 11 }, { TEX_goemon_face11_Gtex, 13 }, { TEX_goemon_face10_Gtex, 16 },
    { TEX_goemon_face09_Gtex, 19 }, { TEX_goemon_face08_Gtex, 22 }, { TEX_goemon_face07_Gtex, 23 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_whack[] = {
    { TEX_goemon_face12_Gtex, 2 }, { 0xFF, 0 }, { TEX_goemon_face15_Gtex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_impatient_idle_end[] = {
    { TEX_goemon_face01_Gtex, 26 }, { TEX_goemon_face13_Gtex, 34 }, { TEX_goemon_face01_Gtex, 43 }, { 0, 0 },
    { TEX_goemon_face01_Gtex, 26 }, { TEX_goemon_face13_Gtex, 34 }, { TEX_goemon_face01_Gtex, 43 }, { 0, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_jump[] = {
    { TEX_goemon_face05_Gtex, 2 }, { 0xFF, 0 }, { TEX_goemon_face05_Gtex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_hurt[] = {
    { TEX_goemon_face14_Gtex, 2 }, { 0xFF, 0 }, { TEX_goemon_face14_Gtex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_teeter[] = {
    { TEX_goemon_face13_Gtex, 2 }, { 0xFF, 0 }, { TEX_goemon_face13_Gtex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_look_behind[] = {
    { TEX_goemon_face03_Gtex, 2 }, { 0xFF, 0 }, { TEX_goemon_face03_Gtex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_call_impact[] = {
    { TEX_goemon_face06_Gtex, 2 }, { 0xFF, 0 }, { TEX_goemon_face06_Gtex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlFaceFrame g_pl_goe_data_face_talk_slowly[] = {
    { TEX_goemon_face01_Gtex, 2 }, { 0xFF, 0 }, { TEX_goemon_face01_Gtex, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlAct g_pl_goe_data_actions[] = {
    PL_ACT(g_goemon_motion_idle, 40, 0, 0, g_goemon_motion_low_health_idle, 10, 20, g_pl_goe_data_face_idle),                                                                      // 0
    PL_ACT(g_goemon_motion_low_health_idle, 80, 0, g_goemon_se_low_health_idle, g_goemon_motion_hot_idle, 10, 20, g_pl_goe_data_face_low_health_idle),                       // 1
    PL_ACT(g_goemon_motion_hot_idle, 40, 0, 0, g_goemon_motion_cold_idle, 2, 4, g_pl_goe_data_face_default),                                                                       // 2
    PL_ACT(g_goemon_motion_cold_idle, 60, 0, 0, g_goemon_motion_impatient_idle_start, 2, 4, g_pl_goe_data_face_default),                                                           // 3
    PL_ACT(g_goemon_motion_impatient_idle_start, 40, 1, g_goemon_se_impatient_idle_start, g_goemon_motion_impatient_idle_loop, 2, 4, g_pl_goe_data_face_whack),              // 4
    PL_ACT(g_goemon_motion_impatient_idle_loop, 40, 1, g_goemon_se_impatient_idle_loop, g_goemon_motion_impatient_idle_end, 2, 4, g_pl_goe_data_face_whack),                 // 5
    PL_ACT(g_goemon_motion_impatient_idle_end, 80, 1, g_goemon_se_impatient_idle_end, g_goemon_motion_tiptoe, 4, 8, g_pl_goe_data_face_impatient_idle_end),                  // 6
    PL_ACT(g_goemon_motion_impatient_idle_end, 100, 1, 0, g_goemon_motion_tiptoe, 2, 4, g_pl_goe_data_face_default),                                                               // 7
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 8
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 9
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 10
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 11
    PL_ACT(g_goemon_motion_tiptoe, 20, 0, g_goemon_se_tiptoe, g_goemon_motion_stroll, 2, 4, g_pl_goe_data_face_jump),                                                        // 12
    PL_ACT(g_goemon_motion_stroll, 40, 0, g_goemon_se_stroll, g_goemon_motion_walk, 2, 4, g_pl_goe_data_face_default),                                                       // 13
    PL_ACT(g_goemon_motion_walk, 60, 0, g_goemon_se_walk, g_goemon_motion_run, 2, 4, g_pl_goe_data_face_default),                                                            // 14
    PL_ACT(g_goemon_motion_run, 140, 0, g_goemon_se_run, g_goemon_motion_stop_start, 2, 4, g_pl_goe_data_face_default),                                                      // 15
    PL_ACT(g_goemon_motion_stop_start, 100, 1, 0, g_goemon_motion_stop_end, 2, 4, g_pl_goe_data_face_jump),                                                                        // 16
    PL_ACT(g_goemon_motion_stop_end, 50, 1, 0, g_goemon_motion_stop_turn_around, 2, 4, g_pl_goe_data_face_jump),                                                                   // 17
    PL_ACT(g_goemon_motion_stop_turn_around, 80, 1, 0, g_goemon_motion_lie_down, 2, 4, g_pl_goe_data_face_jump),                                                                   // 18
    PL_ACT(g_goemon_motion_lie_down, 80, 1, 0, g_goemon_motion_prone_idle, 2, 4, g_pl_goe_data_face_default),                                                                      // 19
    PL_ACT(g_goemon_motion_prone_idle, 40, 0, 0, g_goemon_motion_crawl, 2, 4, g_pl_goe_data_face_default),                                                                         // 20
#ifdef JAPAN_0
    PL_ACT(g_goemon_motion_crawl, 100, 0, 0, g_goemon_motion_prone_stand_up, 2, 4, g_pl_goe_data_face_default),                                              // 21
#else
    PL_ACT(g_goemon_motion_crawl, 100, 0, g_goemon_se_crawl, g_goemon_motion_prone_stand_up, 2, 4, g_pl_goe_data_face_default),                                              // 21
#endif
    PL_ACT(g_goemon_motion_prone_stand_up, 100, 1, 0, g_goemon_motion_jump_start, 2, 4, g_pl_goe_data_face_default),                                                               // 22
    PL_ACT(g_goemon_motion_jump_start, 400, 1, 0, g_goemon_motion_jump_apex, 2, 4, g_pl_goe_data_face_jump),                                                                       // 23
    PL_ACT(g_goemon_motion_jump_start, 400, 1, 0, g_goemon_motion_jump_apex, 2, 4, g_pl_goe_data_face_default),                                                                    // 24
    PL_ACT(g_goemon_motion_jump_apex, 100, 1, 0, g_goemon_motion_fall, 2, 4, g_pl_goe_data_face_jump),                                                                             // 25
    PL_ACT(g_goemon_motion_fall, 144, 1, 0, g_goemon_motion_hard_landing, 2, 4, g_pl_goe_data_face_jump),                                                                          // 26
    PL_ACT(g_goemon_motion_hard_landing, 100, 1, 0, g_goemon_motion_soft_landing, 2, 4, g_pl_goe_data_face_default),                                                               // 27
    PL_ACT(g_goemon_motion_soft_landing, 200, 1, 0, g_goemon_motion_hurt_start, 2, 4, g_pl_goe_data_face_default),                                                                 // 28
    PL_ACT(g_goemon_motion_hurt_start, 70, 1, 0, g_goemon_motion_hurt_loop, 2, 4, g_pl_goe_data_face_hurt),                                                                        // 29
    PL_ACT(g_goemon_motion_hurt_loop, 80, 1, 0, g_goemon_motion_burnt, 2, 4, g_pl_goe_data_face_hurt),                                                                             // 30
    PL_ACT(g_goemon_motion_hurt_start, 70, 1, 0, g_goemon_motion_hurt_loop, 2, 4, g_pl_goe_data_face_hurt),                                                                        // 31
    PL_ACT(g_goemon_motion_burnt, 100, 1, 0, g_goemon_motion_hurt_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                                        // 32
    PL_ACT(g_goemon_motion_burnt, 100, 1, 0, g_goemon_motion_hurt_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                                        // 33
    PL_ACT(g_goemon_motion_burnt, 100, 1, 0, g_goemon_motion_hurt_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                                        // 34
    PL_ACT(g_goemon_motion_hurt_swimming, 60, 1, 0, g_goemon_motion_knockback_start, 2, 4, g_pl_goe_data_face_hurt),                                                               // 35
    PL_ACT(g_goemon_motion_knockback_start, 60, 0, 0, g_goemon_motion_die, 2, 4, g_pl_goe_data_face_hurt),                                                                         // 36
    PL_ACT(g_goemon_motion_die, 100, 1, 0, g_goemon_motion_knocked_forward, 2, 4, g_pl_goe_data_face_hurt),                                                                        // 37
    PL_ACT(g_goemon_motion_knocked_forward, 140, 0, 0, g_goemon_motion_knocked_back, 2, 4, g_pl_goe_data_face_hurt),                                                               // 38
    PL_ACT(g_goemon_motion_knocked_back, 100, 1, 0, g_goemon_motion_knocked_forward_stand_up, 2, 4, g_pl_goe_data_face_hurt),                                                      // 39
    PL_ACT(g_goemon_motion_knocked_forward_stand_up, 108, 1, 0, g_goemon_motion_knocked_forward_jump_up, 2, 4, g_pl_goe_data_face_default),                                        // 40
    PL_ACT(g_goemon_motion_knocked_forward_jump_up, 108, 1, 0, g_goemon_motion_knockback_stand_up, 2, 4, g_pl_goe_data_face_default),                                              // 41
    PL_ACT(g_goemon_motion_knockback_stand_up, 60, 1, 0, g_goemon_motion_knockback_jump_up, 2, 4, g_pl_goe_data_face_default),                                                     // 42
    PL_ACT(g_goemon_motion_knockback_jump_up, 60, 1, 0, g_goemon_motion_faint, 2, 4, g_pl_goe_data_face_default),                                                                  // 43
#ifdef EUROPE
    PL_ACT(g_goemon_motion_faint, 48, 1, g_goemon_se_faint, g_goemon_motion_faint_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                  // 44
    PL_ACT(g_goemon_motion_faint, 120, 1, g_goemon_se_faint, g_goemon_motion_faint_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                 // 45
    PL_ACT(g_goemon_motion_faint, 120, 1, g_goemon_se_faint, g_goemon_motion_faint_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                 // 46
    PL_ACT(g_goemon_motion_hurt_swimming, 72, 1, 0, g_goemon_motion_knockback_start, 2, 4, g_pl_goe_data_face_hurt),                                                               // 47
    PL_ACT(g_goemon_motion_faint_swimming, 48, 1, 0, g_goemon_motion_slide_kung_fu, 2, 4, g_pl_goe_data_face_hurt),                                                                // 48
#else
    PL_ACT(g_goemon_motion_faint, 40, 1, g_goemon_se_faint, g_goemon_motion_faint_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                  // 44
    PL_ACT(g_goemon_motion_faint, 100, 1, g_goemon_se_faint, g_goemon_motion_faint_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                 // 45
    PL_ACT(g_goemon_motion_faint, 100, 1, g_goemon_se_faint, g_goemon_motion_faint_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                 // 46
    PL_ACT(g_goemon_motion_hurt_swimming, 60, 1, 0, g_goemon_motion_knockback_start, 2, 4, g_pl_goe_data_face_hurt),                                                               // 47
    PL_ACT(g_goemon_motion_faint_swimming, 40, 1, 0, g_goemon_motion_slide_kung_fu, 2, 4, g_pl_goe_data_face_hurt),                                                                // 48
#endif
    PL_ACT(g_goemon_motion_slide_kung_fu, 100, 0, 0, g_goemon_motion_slide_kung_fu_stand_up, 2, 4, g_pl_goe_data_face_teeter),                                                     // 49
    PL_ACT(g_goemon_motion_slide_kung_fu_stand_up, 60, 1, 0, g_goemon_motion_slide, 2, 4, g_pl_goe_data_face_default),                                                             // 50
    PL_ACT(g_goemon_motion_slide, 100, 0, 0, g_goemon_motion_slide_stand_up, 2, 4, g_pl_goe_data_face_teeter),                                                                     // 51
    PL_ACT(g_goemon_motion_slide_stand_up, 140, 1, 0, g_goemon_motion_ladder_climb_up, 2, 4, g_pl_goe_data_face_default),                                                          // 52
    PL_ACT(g_goemon_motion_ladder_climb_up, 90, 0, g_goemon_se_ladder_climb_up, g_goemon_motion_ladder_climb_off_top, 2, 4, g_pl_goe_data_face_default),                     // 53
    PL_ACT(g_goemon_motion_ladder_climb_off_top, 90, 1, g_goemon_se_ladder_climb_off_top, g_goemon_motion_ladder_climb_down, 2, 4, g_pl_goe_data_face_default),              // 54
    PL_ACT(g_goemon_motion_ladder_climb_down, 90, 0, g_goemon_se_ladder_climb_down, g_goemon_motion_ladder_idle, 2, 4, g_pl_goe_data_face_default),                          // 55
    PL_ACT(g_goemon_motion_ladder_idle, 40, 0, 0, g_goemon_motion_hang_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 56
    PL_ACT(g_goemon_motion_idle, 40, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                     // 57
    PL_ACT(g_goemon_motion_ladder_climb_off_top, -100, 1, 0, g_goemon_motion_ladder_climb_down, 2, 4, g_pl_goe_data_face_default),                                                 // 58
    PL_ACT(g_goemon_motion_hang_idle, 60, 0, 0, g_goemon_motion_hang_climb_up, 2, 4, g_pl_goe_data_face_whack),                                                                    // 59
    PL_ACT(g_goemon_motion_hang_climb_up, 120, 1, 0, g_goemon_motion_hang_climb_down, 2, 4, g_pl_goe_data_face_whack),                                                             // 60
    PL_ACT(g_goemon_motion_hang_climb_down, 120, 1, 0, g_goemon_motion_teeter_front, 2, 4, g_pl_goe_data_face_default),                                                            // 61
    PL_ACT(g_goemon_motion_teeter_front, 60, 0, 0, g_goemon_motion_teeter_right, 2, 4, g_pl_goe_data_face_teeter),                                                                 // 62
    PL_ACT(g_goemon_motion_teeter_right, 60, 0, 0, g_goemon_motion_teeter_back, 2, 4, g_pl_goe_data_face_teeter),                                                                  // 63
    PL_ACT(g_goemon_motion_teeter_back, 60, 0, 0, g_goemon_motion_teeter_left, 2, 4, g_pl_goe_data_face_teeter),                                                                   // 64
    PL_ACT(g_goemon_motion_teeter_left, 60, 0, 0, g_goemon_motion_swim_idle, 2, 4, g_pl_goe_data_face_teeter),                                                                     // 65
    PL_ACT(g_goemon_motion_swim_idle, 40, 0, 0, g_goemon_motion_swim, 2, 4, g_pl_goe_data_face_default),                                                                           // 66
    PL_ACT(g_goemon_motion_swim, 40, 0, g_goemon_se_swim, g_goemon_motion_swim_start, 2, 4, g_pl_goe_data_face_default),                                                     // 67
    PL_ACT(g_goemon_motion_swim_start, 200, 1, 0, g_goemon_motion_push_start, 2, 4, g_pl_goe_data_face_default),                                                                   // 68
    PL_ACT(g_goemon_motion_swim_start, -200, 1, 0, g_goemon_motion_push_start, 2, 4, g_pl_goe_data_face_default),                                                                  // 69
    PL_ACT(g_goemon_motion_push_start, 200, 1, 0, g_goemon_motion_push, 2, 4, g_pl_goe_data_face_default),                                                                         // 70
    PL_ACT(g_goemon_motion_push, 20, 0, 0, g_goemon_motion_pull_start, 2, 4, g_pl_goe_data_face_whack),                                                                            // 71
    PL_ACT(g_goemon_motion_push_start, -200, 1, 0, g_goemon_motion_push, 2, 4, g_pl_goe_data_face_default),                                                                        // 72
    PL_ACT(g_goemon_motion_pull_start, 200, 1, 0, g_goemon_motion_pull, 2, 4, g_pl_goe_data_face_default),                                                                         // 73
    PL_ACT(g_goemon_motion_pull, 20, 0, 0, g_goemon_motion_push_to_pull, 2, 4, g_pl_goe_data_face_whack),                                                                          // 74
    PL_ACT(g_goemon_motion_pull_start, -200, 1, 0, g_goemon_motion_pull, 2, 4, g_pl_goe_data_face_default),                                                                        // 75
    PL_ACT(g_goemon_motion_push_to_pull, 200, 1, 0, g_goemon_motion_pick_up, 2, 4, g_pl_goe_data_face_default),                                                                    // 76
    PL_ACT(g_goemon_motion_push_to_pull, -200, 1, 0, g_goemon_motion_pick_up, 2, 4, g_pl_goe_data_face_default),                                                                   // 77
    PL_ACT(g_goemon_motion_pick_up, 80, 1, 0, g_goemon_motion_pick_up_idle, 2, 4, g_pl_goe_data_face_whack),                                                                       // 78
    PL_ACT(g_goemon_motion_pick_up_idle, 40, 0, 0, g_goemon_motion_throw_start, 2, 4, g_pl_goe_data_face_whack),                                                                   // 79
    PL_ACT(g_goemon_motion_throw_start, 60, 1, 0, g_goemon_motion_throw_end, 2, 4, g_pl_goe_data_face_whack),                                                                      // 80
    PL_ACT(g_goemon_motion_throw_end, 100, 1, 0, g_goemon_motion_carry, 2, 4, g_pl_goe_data_face_default),                                                                         // 81
#ifdef JAPAN_0
    PL_ACT(g_goemon_motion_carry, 40, 0, 0, g_goemon_motion_look_up, 2, 4, g_pl_goe_data_face_whack),                                                        // 82
#else
    PL_ACT(g_goemon_motion_carry, 40, 0, g_goemon_se_carry, g_goemon_motion_look_up, 2, 4, g_pl_goe_data_face_whack),                                                        // 82
#endif
    PL_ACT(g_goemon_motion_idle, 40, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                     // 83
    PL_ACT(g_goemon_motion_idle, 40, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                     // 84
    PL_ACT(g_goemon_motion_look_up, 40, 0, 0, g_goemon_motion_look_down, 2, 4, g_pl_goe_data_face_default),                                                                        // 85
    PL_ACT(g_goemon_motion_idle, 40, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                     // 86
    PL_ACT(g_goemon_motion_look_down, 40, 0, 0, g_goemon_motion_whack_1, 2, 4, g_pl_goe_data_face_default),                                                                        // 87
    PL_ACT(g_goemon_motion_whack_1, 60, 1, g_goemon_se_whack_1, g_goemon_motion_whack_2, 2, 4, g_pl_goe_data_face_whack),                                                    // 88
    PL_ACT(g_goemon_motion_whack_2, 60, 1, g_goemon_se_whack_2, g_goemon_motion_whack_3, 2, 4, g_pl_goe_data_face_whack),                                                    // 89
    PL_ACT(g_goemon_motion_whack_3, 60, 1, g_goemon_se_whack_3, g_goemon_motion_whack_1_stop, 2, 4, g_pl_goe_data_face_whack),                                               // 90
    PL_ACT(g_goemon_motion_whack_1_stop, 80, 1, 0, g_goemon_motion_whack_2_stop, 2, 4, g_pl_goe_data_face_whack),                                                                  // 91
    PL_ACT(g_goemon_motion_whack_2_stop, 80, 1, 0, g_goemon_motion_whack_3_stop, 2, 4, g_pl_goe_data_face_whack),                                                                  // 92
    PL_ACT(g_goemon_motion_whack_3_stop, 80, 1, 0, g_goemon_motion_whack_air, 2, 4, g_pl_goe_data_face_whack),                                                                     // 93
    PL_ACT(g_goemon_motion_whack_air, 60, 1, g_goemon_se_whack_air, g_goemon_motion_whack_prone, 2, 4, g_pl_goe_data_face_whack),                                            // 94
    PL_ACT(g_goemon_motion_whack_prone, 70, 1, g_goemon_se_whack_prone, g_goemon_motion_level_2_whack_1, 2, 4, g_pl_goe_data_face_whack),                                    // 95
    PL_ACT(g_goemon_motion_level_2_whack_1, 60, 1, g_goemon_se_level_2_whack_1, g_goemon_motion_level_2_whack_2, 2, 4, g_pl_goe_data_face_whack),                            // 96
    PL_ACT(g_goemon_motion_level_2_whack_2, 60, 1, g_goemon_se_level_2_whack_2, g_goemon_motion_level_2_whack_3, 2, 4, g_pl_goe_data_face_whack),                            // 97
    PL_ACT(g_goemon_motion_level_2_whack_3, 60, 1, g_goemon_se_level_2_whack_3, g_goemon_motion_level_2_whack_1_stop, 2, 4, g_pl_goe_data_face_whack),                       // 98
    PL_ACT(g_goemon_motion_level_2_whack_1_stop, 80, 1, 0, g_goemon_motion_level_2_whack_2_stop, 2, 4, g_pl_goe_data_face_whack),                                                  // 99
    PL_ACT(g_goemon_motion_level_2_whack_2_stop, 80, 1, 0, g_goemon_motion_level_2_whack_3_stop, 2, 4, g_pl_goe_data_face_whack),                                                  // 100
    PL_ACT(g_goemon_motion_level_2_whack_3_stop, 80, 1, 0, g_goemon_motion_level_2_whack_air, 2, 4, g_pl_goe_data_face_whack),                                                     // 101
    PL_ACT(g_goemon_motion_level_2_whack_air, 60, 1, g_goemon_se_level_2_whack_air, g_goemon_motion_level_2_whack_prone, 2, 4, g_pl_goe_data_face_whack),                    // 102
    PL_ACT(g_goemon_motion_level_2_whack_prone, 70, 1, g_goemon_se_level_2_whack_prone, g_goemon_motion_level_3_whack_1, 2, 4, g_pl_goe_data_face_whack),                    // 103
    PL_ACT(g_goemon_motion_level_3_whack_1, 60, 1, g_goemon_se_level_3_whack_1, g_goemon_motion_level_3_whack_2, 2, 4, g_pl_goe_data_face_whack),                            // 104
    PL_ACT(g_goemon_motion_level_3_whack_2, 60, 1, g_goemon_se_level_3_whack_2, g_goemon_motion_level_3_whack_3, 2, 4, g_pl_goe_data_face_whack),                            // 105
    PL_ACT(g_goemon_motion_level_3_whack_3, 60, 1, g_goemon_se_level_3_whack_3, g_goemon_motion_level_3_whack_1_stop, 2, 4, g_pl_goe_data_face_whack),                       // 106
    PL_ACT(g_goemon_motion_level_3_whack_1_stop, 80, 1, 0, g_goemon_motion_level_3_whack_2_stop, 2, 4, g_pl_goe_data_face_whack),                                                  // 107
    PL_ACT(g_goemon_motion_level_3_whack_2_stop, 80, 1, 0, g_goemon_motion_level_3_whack_3_stop, 2, 4, g_pl_goe_data_face_whack),                                                  // 108
    PL_ACT(g_goemon_motion_level_3_whack_3_stop, 80, 1, 0, g_goemon_motion_level_3_whack_air, 2, 4, g_pl_goe_data_face_whack),                                                     // 109
    PL_ACT(g_goemon_motion_level_3_whack_air, 60, 1, g_goemon_se_level_3_whack_air, g_goemon_motion_level_3_whack_prone, 2, 4, g_pl_goe_data_face_whack),                    // 110
    PL_ACT(g_goemon_motion_level_3_whack_prone, 70, 1, g_goemon_se_level_3_whack_prone, g_goemon_motion_chain_kiseru_start, 2, 4, g_pl_goe_data_face_whack),                 // 111
    PL_ACT(g_goemon_motion_chain_kiseru_start, 100, 1, 0, g_goemon_motion_chain_kiseru_reel_out, 2, 4, g_pl_goe_data_face_whack),                                                  // 112
    PL_ACT(g_goemon_motion_chain_kiseru_reel_out, 100, 1, 0, g_goemon_motion_chain_kiseru_end, 2, 4, g_pl_goe_data_face_whack),                                                    // 113
    PL_ACT(g_goemon_motion_chain_kiseru_end, 80, 1, 0, g_goemon_motion_chain_kiseru_pull_in, 2, 4, g_pl_goe_data_face_whack),                                                      // 114
    PL_ACT(g_goemon_motion_chain_kiseru_pull_in, 400, 1, 0, g_goemon_motion_chain_kiseru_stand_up, 2, 4, g_pl_goe_data_face_look_behind),                                          // 115
    PL_ACT(g_goemon_motion_chain_kiseru_stand_up, 200, 1, 0, g_goemon_motion_chain_kiseru_start_air, 2, 4, g_pl_goe_data_face_default),                                            // 116
    PL_ACT(g_goemon_motion_chain_kiseru_start_air, 200, 1, 0, g_goemon_motion_chain_kiseru_start_prone, 2, 4, g_pl_goe_data_face_whack),                                           // 117
    PL_ACT(g_goemon_motion_chain_kiseru_reel_out, 200, 1, 0, g_goemon_motion_chain_kiseru_end, 2, 4, g_pl_goe_data_face_whack),                                                    // 118
    PL_ACT(g_goemon_motion_chain_kiseru_start_prone, 100, 1, 0, g_goemon_motion_chain_kiseru_reel_out_prone, 2, 4, g_pl_goe_data_face_whack),                                      // 119
    PL_ACT(g_goemon_motion_chain_kiseru_reel_out_prone, 100, 1, 0, g_goemon_motion_chain_kiseru_end_prone, 2, 4, g_pl_goe_data_face_whack),                                        // 120
    PL_ACT(g_goemon_motion_chain_kiseru_end_prone, 100, 1, 0, g_goemon_motion_chain_kiseru_pull_in_prone, 2, 4, g_pl_goe_data_face_whack),                                         // 121
    PL_ACT(g_goemon_motion_chain_kiseru_pull_in_prone, 200, 1, 0, g_goemon_motion_chain_kiseru_stand_up_prone, 2, 4, g_pl_goe_data_face_look_behind),                              // 122
    PL_ACT(g_goemon_motion_chain_kiseru_stand_up_prone, 100, 1, 0, g_goemon_motion_throw_koban, 2, 4, g_pl_goe_data_face_default),                                                 // 123
    PL_ACT(g_goemon_motion_throw_koban, 140, 1, 0, g_goemon_motion_throw_koban_air, 2, 4, g_pl_goe_data_face_whack),                                                               // 124
    PL_ACT(g_goemon_motion_throw_koban_air, 140, 1, 0, g_goemon_motion_throw_koban_prone, 2, 4, g_pl_goe_data_face_whack),                                                         // 125
    PL_ACT(g_goemon_motion_throw_koban_prone, 140, 1, 0, g_goemon_motion_isshoku_sokuhatsu_start, 2, 4, g_pl_goe_data_face_whack),                                                 // 126
    PL_ACT(g_goemon_motion_throw_koban, 140, 1, 0, g_goemon_motion_throw_koban_air, 2, 4, g_pl_goe_data_face_whack),                                                               // 127
    PL_ACT(g_goemon_motion_throw_koban_air, 140, 1, 0, g_goemon_motion_throw_koban_prone, 2, 4, g_pl_goe_data_face_whack),                                                         // 128
    PL_ACT(g_goemon_motion_throw_koban_prone, 140, 1, 0, g_goemon_motion_isshoku_sokuhatsu_start, 2, 4, g_pl_goe_data_face_whack),                                                 // 129
    PL_ACT(g_goemon_motion_isshoku_sokuhatsu_start, 40, 1, g_goemon_se_isshoku_sokuhatsu_start, g_goemon_motion_isshoku_sokuhatsu_end, 2, 4, g_pl_goe_data_face_whack),      // 130
    PL_ACT(g_goemon_motion_isshoku_sokuhatsu_end, 40, 1, 0, g_goemon_motion_look_left_slowly, 2, 4, g_pl_goe_data_face_whack),                                                     // 131
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 132
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 133
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 134
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 135
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 136
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 137
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 138
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 139
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 140
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 141
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 142
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 143
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 144
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 145
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 146
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 147
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 148
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 149
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 150
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 151
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 152
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 153
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 154
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 155
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 156
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 157
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 158
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 159
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 160
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 161
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 162
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 163
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 164
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 165
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 166
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 167
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 168
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 169
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 170
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 171
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 172
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 173
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 174
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 175
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 176
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 177
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 178
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 179
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 180
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 181
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 182
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 183
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 184
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 185
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 186
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 187
    PL_ACT(g_goemon_motion_idle, 20, 0, 0, g_goemon_motion_low_health_idle, 10, 20, g_pl_goe_data_face_idle),                                                                      // 188
    PL_ACT(g_goemon_motion_run, 70, 0, g_goemon_se_run, g_goemon_motion_stop_start, 2, 4, g_pl_goe_data_face_teeter),                                                        // 189
    PL_ACT(g_goemon_motion_stop_start, 40, 1, 0, g_goemon_motion_stop_end, 2, 4, g_pl_goe_data_face_teeter),                                                                       // 190
    PL_ACT(g_goemon_motion_low_health_idle, 40, 0, 0, g_goemon_motion_hot_idle, 10, 20, g_pl_goe_data_face_low_health_idle),                                                       // 191
    PL_ACT(g_goemon_motion_look_left_slowly, 20, 1, 0, g_goemon_motion_talk_angrily, 2, 4, g_pl_goe_data_face_look_behind),                                                        // 192
    PL_ACT(g_goemon_motion_look_up, 20, 1, 0, g_goemon_motion_look_down, 10, 20, g_pl_goe_data_face_idle),                                                                         // 193
    PL_ACT(g_goemon_motion_talk_angrily, 40, 0, 0, g_goemon_motion_item_get, 2, 4, g_pl_goe_data_face_whack),                                                                      // 194
    PL_ACT(g_goemon_motion_look_up, 20, 0, 0, g_goemon_motion_look_down, 2, 4, g_pl_goe_data_face_look_behind),                                                                    // 195
    PL_ACT(g_goemon_motion_idle, 40, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                     // 196
    PL_ACT(g_goemon_motion_pick_up, 80, 1, 0, g_goemon_motion_pick_up_idle, 2, 4, g_pl_goe_data_face_default),                                                                     // 197
    PL_ACT(g_goemon_motion_pick_up_idle, 40, 0, 0, g_goemon_motion_throw_start, 2, 4, g_pl_goe_data_face_default),                                                                 // 198
    PL_ACT(g_goemon_motion_throw_start, 60, 1, 0, g_goemon_motion_throw_end, 2, 4, g_pl_goe_data_face_default),                                                                    // 199
    PL_ACT(g_goemon_motion_throw_end, 100, 1, 0, g_goemon_motion_carry, 2, 4, g_pl_goe_data_face_default),                                                                         // 200
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 201
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 202
    PL_ACT(g_goemon_motion_idle, 100, 0, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 203
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 204
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 205
    PL_ACT(g_goemon_motion_item_get, 40, 1, g_goemon_se_item_get, g_goemon_motion_call_impact, 2, 4, g_pl_goe_data_face_whack),                                              // 206
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 207
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 208
    PL_ACT(g_goemon_motion_idle, 100, 1, 0, g_goemon_motion_low_health_idle, 2, 4, g_pl_goe_data_face_default),                                                                    // 209
    PL_ACT(g_goemon_motion_call_impact, 100, 1, 0, g_goemon_motion_weird_idle, 2, 4, g_pl_goe_data_face_call_impact),                                                              // 210
    PL_ACT(g_goemon_motion_weird_idle, 100, 0, 0, g_goemon_motion_pump_muscles, 2, 4, g_pl_goe_data_face_default),                                                                 // 211
    PL_ACT(g_goemon_motion_pump_muscles, 100, 0, 0, g_goemon_motion_gasp, 2, 4, g_pl_goe_data_face_default),                                                                       // 212
    PL_ACT(g_goemon_motion_gasp, 100, 1, 0, g_goemon_motion_sad, 2, 4, g_pl_goe_data_face_default),                                                                                // 213
    PL_ACT(g_goemon_motion_sad, 100, 1, 0, g_goemon_motion_sit, 2, 4, g_pl_goe_data_face_default),                                                                                 // 214
    PL_ACT(g_goemon_motion_pick_up, 20, 1, 0, g_goemon_motion_pick_up_idle, 2, 4, g_pl_goe_data_face_default),                                                                     // 215
    PL_ACT(g_goemon_motion_jump_start, 138, 1, 0, g_goemon_motion_jump_apex, 2, 4, g_pl_goe_data_face_default),                                                                    // 216
    PL_ACT(g_goemon_motion_jump_start, 100, 1, 0, g_goemon_motion_jump_apex, 2, 4, g_pl_goe_data_face_default),                                                                    // 217
    PL_ACT(g_goemon_motion_fall, 144, 1, 0, g_goemon_motion_hard_landing, 2, 4, g_pl_goe_data_face_default),                                                                       // 218
    PL_ACT(g_goemon_motion_sit, 200, 1, 0, g_goemon_motion_talk_slowly, 2, 4, g_pl_goe_data_face_default),                                                                         // 219
#ifdef EUROPE
    PL_ACT(g_goemon_motion_faint, 48, 1, 0, g_goemon_motion_faint_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                                        // 220
#elif defined(JAPAN_0)
    PL_ACT(g_goemon_motion_faint, 40, 1, 0, g_goemon_motion_faint_swimming, 2, 4, g_pl_goe_data_face_default),                                                                        // 220
#else
    PL_ACT(g_goemon_motion_faint, 40, 1, 0, g_goemon_motion_faint_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                                        // 220
#endif
    PL_ACT(g_goemon_motion_run, 140, 0, g_goemon_se_run, g_goemon_motion_stop_start, 2, 4, g_pl_goe_data_face_default),                                                      // 221
    PL_ACT(g_goemon_motion_burnt, 100, 1, 0, g_goemon_motion_hurt_swimming, 2, 4, g_pl_goe_data_face_hurt),                                                                        // 222
    PL_ACT(g_goemon_motion_talk_slowly, 20, 0, 0, g_goemon_motion_yes, 2, 4, g_pl_goe_data_face_talk_slowly),                                                                      // 223
    PL_ACT(g_goemon_motion_yes, 10, 1, 0, g_goemon_motion_look_behind, 2, 4, g_pl_goe_data_face_default),                                                                          // 224
    PL_ACT(g_goemon_motion_look_behind, 20, 1, 0, g_goemon_motion_talk_proudly, 2, 4, g_pl_goe_data_face_look_behind),                                                             // 225
    PL_ACT(g_goemon_motion_run, 60, 0, 0, g_goemon_motion_stop_start, 2, 4, g_pl_goe_data_face_talk_slowly),                                                                       // 226
    PL_ACT(g_goemon_motion_stop_start, 20, 1, 0, g_goemon_motion_stop_end, 2, 4, g_pl_goe_data_face_default),                                                                      // 227
    PL_ACT(g_goemon_motion_talk_proudly, 20, 1, 0, g_goemon_motion_panic_run_start, 2, 4, g_pl_goe_data_face_default),                                                             // 228
    PL_ACT(g_goemon_motion_panic_run_start, 10, 1, 0, g_goemon_motion_panic_run, 2, 4, g_pl_goe_data_face_default),                                                                // 229
    PL_ACT_LAST(g_goemon_motion_panic_run, 20, 0, 0, 2, 4, g_pl_goe_data_face_default),                                                                                          // 230
    PL_ACT(g_goemon_motion_gasp, 100, 1, 0, g_goemon_motion_sad, 2, 4, g_pl_goe_data_face_teeter),                                                                                 // 231
};
// clang-format on
