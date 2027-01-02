/*
 * Author: Osamu Maruyama
 */

#include "enemy/ocs_data.h"
#include "enemy/ene_ctrl.h"
#include "waves/enums.h"
#include "ocs/ocs.h"

// clang-format off

// <<<<< data >>>>>
short g_ocs_data_program_1[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 100, 6, 4,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, -100, 6, 4,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 6, 4,
    EC_STAY, 100,
};

short g_ocs_data_program_2[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 100, 6, 4,
    EC_ELLIPSE_FROM, 20, 40, 80, 0, 0, 300,
    EC_STAY, 100,
};

short g_ocs_data_program_3[] = {
    EC_GOTO, 0,  // 0
};

short g_ocs_data_program_4[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 0, 0,  // 0
    EC_GOTO, 0,
};

short g_ocs_data_program_5[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 90, 0, 0, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_6[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 80, 0, 0, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 80, 0, 80, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 80, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_7[] = {
    EC_ANIM, 0, 5,
    EC_TURN_PLAYER, 5,  // 3
    EC_GOTO, 3,
};

short g_ocs_data_program_8[] = {
    EC_GOTO, 0,  // 0
};

short g_ocs_data_program_9[] = {
    EC_GOTO, 0,  // 0
};

short g_ocs_data_program_10[] = {
    EC_GOTO, 0,  // 0
};

short g_ocs_data_program_11[] = {
    EC_GOTO, 0,  // 0
};

short g_ocs_data_program_12[] = {
    EC_GOTO, 0,  // 0
};

short g_ocs_data_program_13[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 30, 0, 0, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 30, 0, 40, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 60, 0, 40, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 30, 0, 0, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_14[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -40, 0, -70, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_15[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 80, 0, 80, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 140, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 75, 0, 175, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 75, 0, 5, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_16[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 40, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 80, 0, 40, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 80, 0, 0, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_17[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -300, 0, 0, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -300, 0, 50, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -230, 0, 50, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -230, 0, 0, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_18[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 90, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -160, 0, 90, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 90, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_19[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 80, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -50, 0, 80, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -50, 0, 60, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 120, 0, 60, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 120, 0, 80, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 80, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_20[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 90, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -120, 0, 90, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -120, 0, 60, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 60, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_21[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 50, 0, 0, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, -50, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -50, 0, 0, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 50, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_22[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -50, 0, 0, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -50, 0, -50, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, -50, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 50, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 50, 0, 50, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 50, 0, 0, 10, 5,
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_23[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, -4, 0, 240, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_24[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 50, 0, 120, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_25[] = {
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 5, 0, -75, 10, 5,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 0, 0, 0, 0, 0, 10, 5,
    EC_GOTO, 0,
};

short g_ocs_data_program_26[] = {
    EC_ANIM, 1, 5,
    EC_GOTO, 3,  // 3
};

short g_ocs_data_program_27[] = {
    EC_TURN_MOVE_POINT_LOCAL, 1, 0, 30, 50, -20, 2, 2,
    EC_TURN_MOVE_POINT_LOCAL, 1, 0, 0, 30, 0, 2, 2,
    EC_TURN_MOVE_POINT_LOCAL, 1, 0, 30, 50, -20, 2, 2,
    EC_END, 1,
};

short g_ocs_data_program_28[] = {
    EC_TURN_MOVE_POINT_LOCAL, 1, 0, 10, 0, 10, 2, 10,
    EC_END, 1,
};

short g_ocs_data_program_29[] = {
    EC_TURN_MOVE_POINT_LOCAL, 1, 0, 0, 0, 30, 2, 10,
    EC_END, 1,
};

short g_ocs_data_program_30[] = {
    EC_TURN_MOVE_POINT_LOCAL, 1, 0, 0, 0, -20, 2, 2,  // 0
    EC_TURN_MOVE_POINT_LOCAL, 1, 0, 0, 0, 20, 2, 2,
    EC_GOTO, 0,
};

short g_ocs_data_program_31[] = {
    EC_PLAYER_WALK, 0, 0, 50, 60,
    EC_PLAYER_WALK, 50, 0, 50, 60,
    EC_PLAYER_WALK, 50, 0, 0, 60,
    EC_PLAYER_WALK, 0, 0, 0, 60,
    EC_END, 1,
};

short g_ocs_data_program_32[] = {
    EC_PLAYER_JUMP, 30,
    EC_PLAYER_JUMP, 30,
    EC_PLAYER_JUMP, 30,
    EC_PLAYER_JUMP, 10,
    EC_PLAYER_JUMP, 10,
    EC_PLAYER_JUMP, 10,
    EC_END, 1,
};

short g_ocs_data_program_33[] = {
    EC_SYNC, 0,
    EC_PLAYER_JUMP, 30,
    EC_SYNC, 0,
    EC_PLAYER_JUMP, 10,
    EC_END, 1,
};

short g_ocs_data_program_34[] = {
    EC_PLAYER_OCS, 0, 33,
    EC_PLAYER_WALK, 0, 0, 80, 60,
    EC_SYNC_SET, 0,
    EC_PLAYER_WALK, 200, 0, 80, 60,
    EC_SYNC_SET, 0,
    EC_PLAYER_WALK, 280, 0, 80, 60,
    EC_END, 1,
};

short g_ocs_data_program_35[] = {
    EC_ANIM, 1, 5,
    EC_END, 1,
};

OCS_W g_ocs_data_steps_1[] = {
    { 18, -50, 71, 60 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_1[] = {
    { 0, 0 },
};

OCS_W g_ocs_data_steps_4[] = {
    { -174, 0, -3, 40 },
    { 0, 0, 0, 40 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_4[] = {
    { 0, 0 },
};

OCS_W g_ocs_data_steps_5[] = {
    { -350, 325, 0, 60 },
    { 0, 0, 0, 60 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_5[] = {
    { 0, 0 },
};

short g_ocs_data_program_55[] = {
    EC_MOVE_POINT, -350, 325, 0, 60,
    EC_END, 1,
};

short g_ocs_data_program_57[] = {
    EC_SET_POS, 70, -15, 180,
    EC_TURN_MOVE_POINT, 0, 0, 70, -15, 140, 6, 5,
    EC_TURN_MOVE_POINT, 0, 0, 280, -15, 140, 6, 5,
    EC_TURN_MOVE_POINT, 0, 0, 280, -15, 0, 7, 5,
    EC_TURN_MOVE_POINT, 0, 0, 310, -15, 0, 6, 5,
    EC_END, 1,
};

OCS_W g_ocs_data_steps_60[] = {
    { 444, 172, -138, 55 },
    { 129, 1, -13, 55 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_60[] = {
    { 0, 20 },
    { 0, 2 },
    { R_CBUTTONS, 5 },
    { 0, 0 },
};

OCS_W g_ocs_data_steps_61[] = {
    { 1330, 164, -176, 60 },
    { 0, 0, 0, 60 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_61[] = {
    { 0, 0 },
};

OCS_W g_ocs_data_steps_62[] = {
    { 1734, 147, 5, 40 + OCS_END },
    { 3, 0, 0, 10 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_62[] = {
    { 0, 0 },
};

short g_ocs_data_program_58[] = {
    EC_ANIM_TURN_POINT, 3, -1, 0, -1, 3,
    EC_END, 1,
};

short g_ocs_data_program_59[] = {
    EC_ANIM_TURN_POINT, 0, 1, 0, 10, 8,
    EC_END, 1,
};

short g_ocs_data_program_60[] = {
    EC_ANIM_MOVE_POINT, 1, 5, 0, 25, 3,
    EC_ANIM, 0, 5,
    EC_END, 1,
};

short g_ocs_data_program_61[] = {
    EC_ANIM_TURN_POINT, 1, 40, 0, 4, 32,
    EC_ANIM_MOVE_POINT, 1, 100, 0, 10, 10,
    EC_END, 1,
};

short g_ocs_data_program_62[] = {
    EC_ANIM_TURN_POINT, 0, -1, 0, 1, 3,
    EC_WAIT, 20,
    EC_ANIM_TURN_POINT, 0, 1, 0, 1, 3,
    EC_WAIT, 20,
    EC_ANIM_TURN_POINT, 0, 1, 0, 3, 3,
    EC_END, 1,
};

short g_ocs_data_program_63[] = {
    EC_JUMP, 0, 2, 0, 8, 0, 12,
    EC_END, 1,
};

OCS_W g_ocs_data_steps_104[] = {
    { 170, 54, 28, 60 },
    { 0, 0, 0, 60 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_104[] = {
    { 0, 0 },
};

short g_ocs_data_program_65[] = {
    EC_SET_POS, 28, 40, 42,
    EC_ANIM, 4, 8,
    EC_MOVE_POINT, 152, 52, 30, 10,
    EC_ANIM, 3, 4,
    EC_END, 1,
};

short g_ocs_data_program_66[] = {
    EC_ANIM, 4, 5,
    EC_STEER_POINT_ABS, 167, 34, 5, 10, 10,
    EC_STEER_POINT_ABS, 182, 56, 5, 10, 10,
    EC_STEER_POINT_ABS, 312, 25, 5, 10, 10,
    EC_STEER_POINT_ABS, 450, 30, 5, 10, 10,
    EC_STEER_POINT_ABS, 455, 65, 5, 10, 3,
    EC_END, 1,
};

OCS_W g_ocs_data_steps_105[] = {
    { 463, 0, 10, 60 },
    { 20, 0, 50, 50 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_105[] = {
    { 0, 0 },
};

short g_ocs_data_program_94[] = {
    EC_PLAY_SOUND, 656,
    EC_JUMP, 1, 2, 0, 5, -10, 23,
    EC_PLAY_SOUND, 542,
    EC_PLAY_SOUND, 102,
    EC_ANIM_ONCE, 2, 2,
    EC_END, 1,
};

OCS_W g_ocs_data_steps_106[] = {
    { 12, 21, -82, 40 },
    { 0, 0, -50, 40 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_106[] = {
    { 0, 0 },
};

OCS_W g_ocs_data_steps_107[] = {
    { 0, 0, -40, 31 },
    { 0, 0, -40, 31 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_107[] = {
    { 0, 0 },
};

short g_ocs_data_program_118[] = {
    EC_TURN_MOVE_POINT, 0, 0, -10, 0, 0, 10, 2,
    EC_TURN_MOVE_POINT, 0, 0, 0, 0, 180, 10, 2,
    EC_END, 1,
};

short g_ocs_data_program_119[] = {
    EC_TURN_MOVE_POINT, 0, 0, 0, 0, -28, 20, 5,
    EC_TURN_MOVE_POINT, 0, 0, 0, 0, 180, 20, 5,
    EC_END, 1,
};

OCS_W g_ocs_data_steps_108[] = {
    { 0, -55, 22, 45 },
    { 0, 15, -20, 55 },
    { 0, 15, -100, 55 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_108[] = {
    { 0, 20 },
    { A_BUTTON, 50 },
    { 0, 1 },
    { 0, 0 },
};

OCS_W g_ocs_data_steps_109[] = {
    { 0, -47, -32, 45 },
    { -1, -23, 51, 45 + OCS_END },
};

OCS_BUTTON_W g_ocs_data_btns_109[] = {
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

OCS_W *g_ocs_data_steps[110] = {
    g_ocs_steps_0,
    g_ocs_data_steps_1,
    g_ocs_steps_2,
    g_ocs_steps_3,
    g_ocs_data_steps_4,
    g_ocs_data_steps_5,
    g_ocs_steps_6,
    g_ocs_steps_7,
    g_ocs_steps_8,
    g_ocs_steps_9,
    g_ocs_steps_10,
    g_ocs_steps_11,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    g_ocs_steps_50,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    g_ocs_data_steps_60,
    g_ocs_data_steps_61,
    g_ocs_data_steps_62,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    g_ocs_steps_100,
    g_ocs_steps_101,
    g_ocs_steps_102,
    g_ocs_steps_103,
    g_ocs_data_steps_104,
    g_ocs_data_steps_105,
    g_ocs_data_steps_106,
    g_ocs_data_steps_107,
    g_ocs_data_steps_108,
    g_ocs_data_steps_109,
};

OCS_BUTTON_W *g_ocs_data_btns[110] = {
    g_ocs_buttons_0,
    g_ocs_data_btns_1,
    g_ocs_buttons_2,
    g_ocs_buttons_3,
    g_ocs_data_btns_4,
    g_ocs_data_btns_5,
    g_ocs_buttons_6,
    g_ocs_buttons_7,
    g_ocs_buttons_8,
    g_ocs_buttons_9,
    g_ocs_buttons_10,
    g_ocs_buttons_11,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    g_ocs_buttons_50,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    g_ocs_data_btns_60,
    g_ocs_data_btns_61,
    g_ocs_data_btns_62,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    g_ocs_buttons_100,
    g_ocs_buttons_101,
    g_ocs_buttons_102,
    g_ocs_buttons_103,
    g_ocs_data_btns_104,
    g_ocs_data_btns_105,
    g_ocs_data_btns_106,
    g_ocs_data_btns_107,
    g_ocs_data_btns_108,
    g_ocs_data_btns_109,
};

unsigned short g_ocs_data_waves[110] = {
    WAVE_OCS_1, 0, WAVE_OCS_2, WAVE_OCS_7, 0, 0, WAVE_OCS_8, WAVE_OCS_8, WAVE_OCS_8, WAVE_OCS_8,
    WAVE_OCS_8, WAVE_OCS_9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, WAVE_OCS_10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, WAVE_OCS_11, WAVE_OCS_11, WAVE_OCS_13, WAVE_OCS_14, 0, 0, 0, 0, 0, 0,
};
// clang-format on
