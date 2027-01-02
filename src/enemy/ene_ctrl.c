/*
 * Author: Osamu Maruyama
 */

#include "enemy/ene_ctrl.h"
#include "math_types.h"
#include "douchu/pl_init.h"
#include "douchu/pl_move.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_data.h"
#include "enemy/ocs_player.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/wave_uty.h"
#include "files/enums.h"
#include "ocs/ocs.h"

// clang-format off

// <<<<< data >>>>>
short *g_ene_ctrl_programs[163] = {
    g_ocs_program_0,
    g_ocs_data_program_1,
    g_ocs_data_program_2,
    g_ocs_data_program_3,
    g_ocs_data_program_4,
    g_ocs_data_program_5,
    g_ocs_data_program_6,
    g_ocs_data_program_7,
    g_ocs_data_program_8,
    g_ocs_data_program_9,
    g_ocs_data_program_10,
    g_ocs_data_program_11,
    g_ocs_data_program_12,
    g_ocs_data_program_13,
    g_ocs_data_program_14,
    g_ocs_data_program_15,
    g_ocs_data_program_16,
    g_ocs_data_program_17,
    g_ocs_data_program_18,
    g_ocs_data_program_19,
    g_ocs_data_program_20,
    g_ocs_data_program_21,
    g_ocs_data_program_22,
    g_ocs_data_program_23,
    g_ocs_data_program_24,
    g_ocs_data_program_25,
    g_ocs_data_program_26,
    g_ocs_data_program_27,
    g_ocs_data_program_28,
    g_ocs_data_program_29,
    g_ocs_data_program_30,
    g_ocs_data_program_31,
    g_ocs_data_program_32,
    g_ocs_data_program_33,
    g_ocs_data_program_34,
    g_ocs_data_program_35,
    g_ocs_program_36,
    g_ocs_program_37,
    g_ocs_program_38,
    g_ocs_program_39,
    g_ocs_program_40,
    g_ocs_program_41,
    g_ocs_program_42,
    g_ocs_program_43,
    g_ocs_program_44,
    g_ocs_program_45,
    g_ocs_program_46,
    g_ocs_program_47,
    g_ocs_program_48,
    g_ocs_program_49,
    g_ocs_program_50,
    g_ocs_program_51,
    g_ocs_program_52,
    g_ocs_program_53,
    g_ocs_program_54,
    g_ocs_data_program_55,
    g_ocs_program_56,
    g_ocs_data_program_57,
    g_ocs_data_program_58,
    g_ocs_data_program_59,
    g_ocs_data_program_60,
    g_ocs_data_program_61,
    g_ocs_data_program_62,
    g_ocs_data_program_63,
    g_ocs_program_64,
    g_ocs_data_program_65,
    g_ocs_data_program_66,
    g_ocs_program_67,
    g_ocs_program_68,
    g_ocs_program_69,
    g_ocs_program_70,
    g_ocs_program_71,
    g_ocs_program_72,
    g_ocs_program_73,
    g_ocs_program_74,
    g_ocs_program_75,
    g_ocs_program_76,
    g_ocs_program_77,
    g_ocs_program_78,
    g_ocs_program_79,
    g_ocs_program_80,
    g_ocs_program_81,
    g_ocs_program_82,
    g_ocs_program_83,
    g_ocs_program_84,
    g_ocs_program_85,
    g_ocs_program_86,
    g_ocs_program_87,
    g_ocs_program_88,
    g_ocs_program_89,
    g_ocs_program_90,
    g_ocs_program_91,
    g_ocs_program_92,
    g_ocs_program_93,
    g_ocs_data_program_94,
    g_ocs_program_95,
    g_ocs_program_96,
    g_ocs_program_97,
    g_ocs_program_98,
    g_ocs_program_99,
    g_ocs_program_100,
    g_ocs_program_101,
    g_ocs_program_102,
    g_ocs_program_103,
    g_ocs_program_104,
    g_ocs_program_105,
    g_ocs_program_106,
    g_ocs_program_107,
    g_ocs_program_108,
    g_ocs_program_109,
    g_ocs_program_110,
    g_ocs_program_111,
    g_ocs_program_112,
    g_ocs_program_113,
    g_ocs_program_114,
    g_ocs_program_115,
    g_ocs_program_116,
    g_ocs_program_117,
    g_ocs_data_program_118,
    g_ocs_data_program_119,
    g_ocs_program_120,
    g_ocs_program_121,
    g_ocs_program_122,
    g_ocs_program_123,
    g_ocs_program_124,
    g_ocs_program_125,
    g_ocs_program_126,
    g_ocs_program_127,
    g_ocs_program_128,
    g_ocs_program_129,
    g_ocs_program_130,
    g_ocs_program_131,
    g_ocs_program_132,
    g_ocs_program_133,
    g_ocs_program_134,
    g_ocs_program_135,
    g_ocs_program_136,
    g_ocs_program_137,
    g_ocs_program_138,
    g_ocs_program_139,
    g_ocs_program_140,
    g_ocs_program_141,
    g_ocs_program_142,
    g_ocs_program_143,
    g_ocs_program_144,
    g_ocs_program_145,
    g_ocs_program_146,
    g_ocs_program_147,
    g_ocs_program_148,
    g_ocs_program_149,
    g_ocs_program_150,
    g_ocs_program_151,
    g_ocs_program_152,
    g_ocs_program_153,
    g_ocs_program_154,
    g_ocs_program_155,
    g_ocs_program_156,
    g_ocs_program_157,
    g_ocs_program_158,
    g_ocs_program_159,
    g_ocs_program_160,
    g_ocs_program_161,
    g_ocs_program_162,
};

unsigned short g_ene_ctrl_files[163] = {
    FILE_OCS_0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, FILE_OCS_3, FILE_OCS_3, FILE_OCS_3, FILE_OCS_4, FILE_OCS_4, FILE_OCS_4,
    FILE_OCS_4, FILE_OCS_4, FILE_OCS_4, FILE_OCS_5, FILE_OCS_5, FILE_OCS_5, FILE_OCS_6, FILE_OCS_6,
    FILE_OCS_7, FILE_OCS_7, FILE_OCS_7, FILE_OCS_7, FILE_OCS_7, 0, FILE_OCS_8, 0, 0, 0, 0, 0, 0, 0,
    FILE_OCS_12, 0, 0, FILE_OCS_15, FILE_OCS_15, FILE_OCS_16, FILE_OCS_16, FILE_OCS_16, FILE_OCS_16,
    FILE_OCS_16, FILE_OCS_16, FILE_OCS_16, FILE_OCS_16, FILE_OCS_17, FILE_OCS_17, FILE_OCS_17,
    FILE_OCS_17, FILE_OCS_17, FILE_OCS_17, FILE_OCS_17, FILE_OCS_18, FILE_OCS_18, FILE_OCS_18,
    FILE_OCS_18, FILE_OCS_19, FILE_OCS_19, FILE_OCS_20, FILE_OCS_20, FILE_OCS_20, FILE_OCS_20, 0,
    FILE_OCS_21, FILE_OCS_21, FILE_OCS_21, FILE_OCS_21, FILE_OCS_21, FILE_OCS_21, FILE_OCS_21,
    FILE_OCS_22, FILE_OCS_22, FILE_OCS_22, FILE_OCS_22, FILE_OCS_22, FILE_OCS_22, FILE_OCS_22,
    FILE_OCS_22, FILE_OCS_23, FILE_OCS_23, FILE_OCS_23, FILE_OCS_23, FILE_OCS_23, FILE_OCS_24,
    FILE_OCS_25, FILE_OCS_26, 0, 0, FILE_OCS_27, FILE_OCS_27, FILE_OCS_27, FILE_OCS_27, FILE_OCS_28,
    FILE_OCS_28, FILE_OCS_28, FILE_OCS_28, FILE_OCS_28, FILE_OCS_28, FILE_OCS_29, FILE_OCS_29,
    FILE_OCS_29, FILE_OCS_29, FILE_OCS_29, FILE_OCS_29, FILE_OCS_30, FILE_OCS_30, FILE_OCS_31,
    FILE_OCS_31, FILE_OCS_31, FILE_OCS_31, FILE_OCS_31, FILE_OCS_32, FILE_OCS_32, FILE_OCS_32,
    FILE_OCS_32, FILE_OCS_32, FILE_OCS_32, FILE_OCS_32, FILE_OCS_32, FILE_OCS_32, FILE_OCS_33,
    FILE_OCS_33, FILE_OCS_33, FILE_OCS_33, FILE_OCS_33, FILE_OCS_33, FILE_OCS_33, FILE_OCS_34,
    FILE_OCS_34, FILE_OCS_34, FILE_OCS_34,
};

// <<<<< bss >>>>>
unsigned char g_ene_ctrl_sync[16];
// clang-format on

void ene_ctrl_set(Task *task, unsigned short program)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Ectrl_prog = program;
    task->Ectrl_pos = 0;
    task->Ectrl_timer = 0;
    task->Etarget_x = model->tx;
    task->Etarget_y = model->ty;
    task->Etarget_z = model->tz;
    task->Ectrl_step = 0;
    task->Ectrl_yaw = model->ry >> 2;
    task->Ectrl_target = task;
}

int enemy_control(Task *task)
{
    float x;
    float y;
    float z;
    float dx;
    float dy;
    float dz;
    unsigned short program;
    unsigned short angle;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    unsigned int file;
    EneCtrlCmd *cmd;
    Task *target;
    int player;
    Task *walker;
    float left;
    float first;
    float second;

    program = task->Ectrl_prog;
    cmd = (EneCtrlCmd *)(g_ene_ctrl_programs[program] + task->Ectrl_pos);

    file = g_ene_ctrl_files[program];
    if (wave_uty_get_addr(file) == (unsigned int)-1) {
        PRINTF(("**********************************************\n"));
        PRINTF(
            ("enemy_control: fatal: undecoded wave: %d (stage %d)\n", file, g_sys_real.stage_no));
        PRINTF(("automatic decode: wave %d\n", file));
        PRINTF(("**********************************************\n"));
        PRINTF(("echo \"stage %d  ocs_wave %d\" | mail usr00751\n", g_sys_real.stage_no, file));
        wave_uty_load(file);
    }

    if (file != 0) {
        cmd = (EneCtrlCmd *)GetAddress((int)cmd, file);
    }

    switch (cmd->command) {
        case EC_ANIM_STOP:
            task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
            task->Ectrl_pos++;
            task->Ectrl_step = 0;
            break;

        case EC_ANIM_START:
            task->Eflags_04 |= ENE_FLAG_ANIMATE;
            task->Ectrl_step = 0;
            task->Ectrl_pos++;
            break;

        case EC_WAIT:
            switch (task->Ectrl_step) {
                case 0:
                    task->Ectrl_timer = cmd->args[0];
                    task->Ectrl_step++;
                    break;

                case 1:
                    if (task->Ectrl_timer-- == 0) {
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 2;
                    }
                    break;
            }
            break;

        case EC_ANIM:
            task->Eflags_0c |= ENE_STATE_CAN_TALK;
            ene_util_set_anim(task, cmd->args[0], cmd->args[1] / 10.0f, 1);
            task->Ectrl_step = 0;
            task->Ectrl_pos += 3;
            break;

        case EC_MOVE_POINT:
            x = task->Etarget_x + cmd->args[0];
            z = task->Etarget_z + cmd->args[2];
            if (ene_move_to_point_xz(task, x, z, cmd->args[3] / 10.0) == 0) {
                task->Ectrl_step = 0;
                task->Ectrl_pos += 5;
            }
            break;

        case EC_STEER_POINT:
            x = task->Etarget_x + cmd->args[0];
            z = task->Etarget_z + cmd->args[1];
            ene_move_steer_to_point(task, cmd->args[2] / 10.0, (float)cmd->args[3], x, z);

            if (sqrtf(SQ(model->tx - x) + SQ(model->tz - z)) <= cmd->args[4]) {
                task->Ectrl_step = 0;
                task->Ectrl_pos += 6;
            }
            break;

        case EC_STEER_POINT_ABS:
            x = cmd->args[0];
            z = cmd->args[1];
            ene_move_steer_to_point(task, cmd->args[2] / 10.0, (float)cmd->args[3], x, z);

            if (sqrtf(SQ(model->tx - x) + SQ(model->tz - z)) <= cmd->args[4]) {
                task->Ectrl_step = 0;
                task->Ectrl_pos += 6;
            }
            break;

        case EC_ELLIPSE:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_stop(task);

                    ene_util_ellipse_init(task, cmd->command, cmd->args[0], cmd->args[1],
                                          cmd->args[2], model->ry);
                    task->Ectrl_timer = cmd->args[3];
                    task->Ectrl_step++;
                    break;

                case 1:
                    ene_util_ellipse_move(task);
                    ene_move_face_vel(task);

                    if (task->Ectrl_timer-- == 0) {
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 6;
                    }
                    break;
            }
            break;

        case EC_MOVE_POINT_LOCAL:
            angle = task->Ectrl_yaw << 2;
            dx = cmd->args[0];
            dz = cmd->args[2];
            first = trig_sin(angle);
            second = trig_cos(angle);
            x = task->Etarget_x + (dx * second - dz * first);
            first = trig_cos(angle);

            second = trig_sin(angle);
            z = task->Etarget_z + (dx * second + dz * first);
            if (ene_move_to_point_xz(task, x, z, cmd->args[3] / 10.0) == 0) {
                task->Ectrl_step = 0;
                task->Ectrl_pos += 6;
            }
            break;

        case EC_TURN_POINT:
            ene_util_stop(task);
            x = task->Etarget_x + cmd->args[0];
            y = task->Etarget_y + cmd->args[1];

            z = task->Etarget_z + cmd->args[2];
            if (ene_util_turn_to_point(task, x, y, z, cmd->args[3] * 3) == 0) {
                task->Ectrl_step = 0;
                task->Ectrl_pos += 5;
            }
            break;

        case EC_JUMP:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_set_anim(task, cmd->args[0], cmd->args[1] / 10.0f, 0);
                    task->Evx = cmd->args[2] / 10.0f;
                    task->Evy = cmd->args[3] / 10.0f;
                    task->Evz = cmd->args[4] / 10.0f;
                    task->Egravity = cmd->args[5] / 10.0f;
                    task->Ectrl_step++;
                    break;

                case 1:
                    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
                        ene_move_stop(task);
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 7;
                    }
                    break;
            }
            break;

        case EC_LOOK_AROUND:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_stop(task);
                    task->Eflags_0c |= ENE_STATE_CAN_TALK;
                    ene_util_set_anim(task, cmd->args[1], 0.0f, 1);
                    task->Ectrl_timer = cmd->args[0] * 2;
                    task->Ectrl_step++;
                    break;

                case 1:
                    if (task->Ectrl_timer-- == 0) {
                        ene_util_set_anim(task, cmd->args[1], cmd->args[2] / 10.0f, 1);
                        task->Ectrl_timer = 6;
                        task->Ectrl_step++;
                    }
                    break;

                case 2:
                    model->ry -= 0x50;

                    if (task->Ectrl_timer-- == 0) {
                        task->Ectrl_timer = 32;
                        task->Ectrl_step++;
                        ene_util_set_anim(task, cmd->args[1], 0.0f, 1);
                    }
                    break;

                case 3:
                    if (task->Ectrl_timer-- == 0) {
                        ene_util_set_anim(task, cmd->args[1], cmd->args[2] / 10.0f, 1);
                        task->Ectrl_timer = 4;
                        task->Ectrl_step++;
                    }
                    break;

                case 4:
                    model->ry -= 0x28;

                    if (task->Ectrl_timer-- == 0) {
                        task->Ectrl_step++;
                        task->Ectrl_timer = cmd->args[0];
                    }
                    break;

                case 5:
                    if (--task->Ectrl_timer) {
                        if (task->Ectrl_timer & 8) {
                            model->ry += 0x28;
                        } else {
                            model->ry -= 0x28;
                        }
                    } else {
                        task->Ectrl_step++;
                        task->Ectrl_timer = 4;
                    }
                    break;

                case 6:
                    model->ry += 0x28;

                    if (task->Ectrl_timer-- == 0) {
                        task->Ectrl_timer = cmd->args[0] * 2;
                        task->Ectrl_step++;
                        ene_util_set_anim(task, cmd->args[1], 0.0f, 1);
                    }

                case 7:
                    if (task->Ectrl_timer-- == 0) {
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 4;
                    }
                    break;
            }
            break;

        case EC_SET_POS:
            x = task->Etarget_x + cmd->args[0];
            y = task->Etarget_y + cmd->args[1];
            z = task->Etarget_z + cmd->args[2];

            model->tx = x;
            model->ty = y;
            model->tz = z;

            task->Ectrl_step = 0;
            task->Ectrl_pos += 4;
            break;

        case EC_SET_POS_ANGLE:
            x = task->Etarget_x + cmd->args[0];
            y = task->Etarget_y + cmd->args[1];
            z = task->Etarget_z + cmd->args[2];

            model->tx = x;
            model->ty = y;
            model->tz = z;
            model->ry = cmd->args[3];

            task->Ectrl_step = 0;
            task->Ectrl_pos += 5;
            break;

        case EC_ANIM_SET_ANGLE:
            ene_util_stop(task);
            ene_util_set_anim(task, cmd->args[0], cmd->args[2] / 10.0f, 1);
            model->ry = cmd->args[1];
            task->Ectrl_step = 0;
            task->Ectrl_pos += 4;
            break;

        case EC_ANIM_WAIT:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_stop(task);
                    task->Eflags_0c |= ENE_STATE_CAN_TALK;
                    ene_util_set_anim(task, cmd->args[1], cmd->args[2] / 10.0f, 1);
                    task->Ectrl_timer = cmd->args[0];
                    task->Ectrl_step++;
                    break;

                case 1:
                    if (task->Ectrl_timer-- == 0) {
                        task->Eflags_04 |= ENE_FLAG_ANIMATE;
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 4;
                    }
                    break;
            }
            break;

        case EC_GOTO:
            task->Ectrl_pos = cmd->args[0];
            break;

        case EC_END:
            ene_util_stop(task);
            return cmd->args[0];

        case EC_TURN_PLAYER:
            task->Eflags_0c |= ENE_STATE_CAN_TALK;
            ene_util_turn_to_pl(task, 8);
            task->Ectrl_step = 0;
            task->Ectrl_pos += 2;
            break;

        case EC_SET_MODEL:
            ene_util_set_model_scaled(task, cmd->args[0]);
            task->Ectrl_step = 0;
            task->Ectrl_pos += 2;
            break;

        case EC_STAY:
            return cmd->args[0];

        case EC_RETURN:
            task->Ectrl_step = 0;
            task->Ectrl_pos += 2;
            return cmd->args[0];

        case EC_TURN:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_stop(task);
                    ene_util_set_anim(task, cmd->args[0], cmd->args[1] / 10.0f, 1);
                    task->Ectrl_step++;
                    break;

                case 1:
                    PRINTF(("TURN [%f][%f][%f]\n", model->tx, model->ty, model->tz));
                    PRINTF(("ry %x\n", model->ry));

                    if (ene_move_turn_to_angle(task, cmd->args[2], cmd->args[3] * 3)) {
                        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 5;
                    }
                    break;
            }
            break;

        case EC_ANIM_MOVE_POINT:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_set_anim(task, cmd->args[0], cmd->args[4] / 10.0f, 1);
                    task->Ectrl_step++;
                    break;

                case 1:
                    x = task->Etarget_x + cmd->args[1];
                    z = task->Etarget_z + cmd->args[3];
                    PRINTF(("ANI_MOVE_POINT [%f][%f][%f]\n", x, y, z));
                    PRINTF(("ANI_MOVE_POINT  %d\n", cmd->args[4]));

                    if (ene_move_to_point_xz(task, x, z, cmd->args[4] / 10.0) == 0) {
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 6;
                    }
                    break;
            }
            break;

        case EC_TURN_MOVE_POINT:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_stop(task);
                    ene_util_set_anim(task, cmd->args[0], cmd->args[6] / 10.0f, 1);
                    task->Ectrl_step++;
                    break;

                case 1:
                    PRINTF(("ECPMOVE_POINT: PASS TEST\n"));
                    x = task->Etarget_x + cmd->args[2];
                    g_ene_mgr.ctrl_x = x;
                    y = task->Etarget_y + cmd->args[3];
                    g_ene_mgr.ctrl_y = y;
                    z = task->Etarget_z + cmd->args[4];
                    g_ene_mgr.ctrl_z = z;

                    if (ene_util_turn_to_point(task, x, y, z, cmd->args[5] * 3) == 0) {
                        task->Ectrl_step++;
                    }
                    break;

                case 2:
                    ene_util_set_anim(task, cmd->args[1], cmd->args[6] / 10.0f, 1);
                    task->Ectrl_step++;
                    break;

                case 3:
                    PRINTF(("ECPMOVE_POINT: running, TRG_A:%d\n", cmd->args[5]));
                    x = task->Etarget_x + cmd->args[2];
                    g_ene_mgr.ctrl_x = x;
                    y = task->Etarget_y + cmd->args[3];
                    g_ene_mgr.ctrl_y = y;
                    z = task->Etarget_z + cmd->args[4];
                    g_ene_mgr.ctrl_z = z;
                    task->Eflags_0c |= ENE_STATE_CAN_TALK;

                    if (ene_move_to_point_xz(task, x, z, cmd->args[5] / 10.0) == 0) {
                        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 8;
                    }
                    break;
            }
            break;

        case EC_TURN_MOVE_POINT_LOCAL:
            switch (task->Ectrl_step) {
                case 0:
                    PRINTF(("ECPJUMP: start\n"));
                    ene_util_stop(task);
                    ene_util_set_anim(task, cmd->args[0], (float)cmd->args[6] / 10.0, 1);
                    task->Ectrl_step++;
                    break;

                case 1:
                    PRINTF(("ECPJUMP: jumping\n"));
                    angle = task->Ectrl_yaw << 2;
                    dx = cmd->args[2];
                    dz = cmd->args[4];
                    first = trig_sin(angle);
                    second = trig_cos(angle);
                    x = task->Etarget_x + (dx * second - dz * first);
                    first = trig_cos(angle);
                    second = trig_sin(angle);
                    z = task->Etarget_z + (dx * second + dz * first);

                    if (ene_util_turn_to_point(task, x, y, z, cmd->args[5]) == 0) {
                        task->Ectrl_step++;
                    }
                    break;

                case 2:
                    PRINTF(("ECPJUMP: end\n"));
                    ene_util_set_anim(task, cmd->args[1], cmd->args[6] / 10.0f, 1);
                    task->Ectrl_step++;
                    break;

                case 3:
                    angle = task->Ectrl_yaw << 2;
                    dx = cmd->args[2];
                    dz = cmd->args[4];
                    first = trig_sin(angle);
                    second = trig_cos(angle);
                    x = task->Etarget_x + (dx * second - dz * first);
                    first = trig_cos(angle);
                    second = trig_sin(angle);
                    z = task->Etarget_z + (dx * second + dz * first);
                    task->Eflags_0c |= ENE_STATE_CAN_TALK;

                    if (ene_move_to_point_xz(task, x, z, cmd->args[5] / 10.0) == 0) {
                        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 8;
                    }
                    break;
            }
            break;

        case EC_TURN_MOVE_POINT_LOCAL_FLY:
            switch (task->Ectrl_step) {
                case 0:
                    angle = task->Ectrl_yaw << 2;
                    dx = cmd->args[0];
                    dz = cmd->args[2];
                    first = trig_sin(angle);
                    second = trig_cos(angle);
                    x = task->Etarget_x + (dx * second - dz * first);
                    first = trig_cos(angle);
                    second = trig_sin(angle);
                    z = task->Etarget_z + (dx * second + dz * first);

                    if (ene_util_turn_to_point(task, x, y, z, cmd->args[4]) == 0) {
                        task->Ectrl_step++;
                    }
                    break;

                case 1:
                    angle = task->Ectrl_yaw << 2;
                    dx = cmd->args[0];
                    dy = cmd->args[1];
                    dz = cmd->args[2];
                    first = trig_sin(angle);
                    second = trig_cos(angle);
                    x = task->Etarget_x + (dx * second - dz * first);
                    y = task->Etarget_y + dy;
                    first = trig_cos(angle);
                    second = trig_sin(angle);
                    z = task->Etarget_z + (dx * second + dz * first);
                    task->Eflags_0c |= ENE_STATE_CAN_TALK;

                    if (ene_move_to_point(task, x, y, z, cmd->args[3] / 10.0) == 0) {
                        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 6;
                    }
                    break;
            }
            break;

        case EC_ANIM_TURN_POINT:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_stop(task);
                    ene_util_set_anim(task, cmd->args[0], cmd->args[4] / 10.0f, 1);
                    task->Ectrl_step++;
                    break;

                case 1:
                    x = task->Etarget_x + cmd->args[1];
                    y = task->Etarget_y + cmd->args[2];

                    z = task->Etarget_z + cmd->args[3];
                    if (ene_util_turn_to_point(task, x, y, z, cmd->args[4] * 3) == 0) {
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 6;
                    }
                    break;
            }
            break;

        case EC_PLAYER_WALK:
            x = task->Etarget_x + cmd->args[0];
            y = task->Etarget_y + cmd->args[1];
            z = task->Etarget_z + cmd->args[2];

            target = task->Ectrl_target;
            left = pl_move_walk_to_point(target, x, y, z, (float)cmd->args[3] / 100.0);
            if (ABS(left) < 2.0) {
                task->Ectrl_step = 0;
                task->Ectrl_pos += 5;
            }
            break;

        case EC_PLAYER_WALK_ABS:
            task->Etarget_x = model->tx;
            task->Etarget_y = model->ty;
            task->Etarget_z = model->tz;

            if (ABS(pl_move_walk_to_point(task->Ectrl_target, cmd->args[0], cmd->args[1],
                                          cmd->args[2], cmd->args[3] / 100.0))
                < 2.0) {
                task->Ectrl_step = 0;
                task->Ectrl_pos += 5;
            }
            break;

        case EC_PLAYER_JUMP:
            if (g_pl_1 == task->Ectrl_target) {
                player = 0;
            } else if (g_pl_2 == task->Ectrl_target) {
                player = 1;
            } else {
                task->Ectrl_step = 0;
                task->Ectrl_pos += 2;
            }

            switch (task->Ectrl_step) {
                case 0:
                    if (task->Ectrl_target->Pground_kind != 0) {
                        task->Ectrl_timer = cmd->args[0];
                        task->Ectrl_step++;
                        g_sys->pl_controller[player].btn_pressed |= A_BUTTON;
                        g_sys->pl_controller[player].btn_held_down |= A_BUTTON;
                    }
                    break;

                case 1:
                    g_sys->pl_controller[player].btn_pressed &= ~A_BUTTON;
                    g_sys->pl_controller[player].btn_held_down |= A_BUTTON;

                    if (task->Ectrl_timer-- == 0) {
                        task->Ectrl_step++;
                    }
                    break;

                case 2:
                    g_sys->pl_controller[player].btn_held_down &= ~A_BUTTON;
                    task->Ectrl_step = 0;
                    task->Ectrl_pos += 2;
                    break;
            }
            break;

        case EC_PLAYER_OCS:
            walker = cmd->args[0] == 0 ? g_pl_1 : g_pl_2;
            ocs_player_set(walker, cmd->args[1], NULL);
            task->Ectrl_step = 0;
            task->Ectrl_pos += 3;
            break;

        case EC_SYNC:
            PRINTF(("EC_SYNC: waiting for %d.\n", cmd->args[0]));

            if (g_ene_ctrl_sync[cmd->args[0]]) {
                g_ene_ctrl_sync[cmd->args[0]] = 0;
                task->Ectrl_step = 0;
                task->Ectrl_pos += 2;
            }
            break;

        case EC_SYNC_SET:
            g_ene_ctrl_sync[cmd->args[0]] = 1;
            task->Ectrl_step = 0;
            task->Ectrl_pos += 2;
            break;

        case EC_ELLIPSE_FROM:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_ellipse_init(task, cmd->args[0], cmd->args[1], cmd->args[2],
                                          cmd->args[3], cmd->args[4]);
                    task->Ectrl_timer = cmd->args[5];
                    task->Ectrl_step++;
                    break;

                case 1:
                    ene_util_ellipse_move(task);
                    ene_move_face_vel(task);

                    if (task->Ectrl_timer-- == 0) {
                        task->Ectrl_pos += 6;
                    }

                    task->Ectrl_step = 0;
                    task->Ectrl_pos += 6;
                    break;
            }
            break;

        case EC_PLAYER_OCS_WAIT:
            switch (task->Ectrl_step) {
                case 0:
                    g_ene_event_done[0] = 0;
                    ocs_player_set_abs(g_pl_1, cmd->args[0], g_ene_event_done);
                    task->Ectrl_step++;
                    break;

                case 1:
                    if (g_ene_event_done[0]) {
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 2;
                    }
                    break;
            }
            break;

        case EC_TALK:
            switch (task->Ectrl_step) {
                case 0:
                    scTalkStart(cmd->args[0]);
                    task->Ectrl_step++;
                    break;

                case 1:
                    if (scenario_is_running()) {
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 2;
                    }
                    break;
            }
            break;

        case EC_ANIM_ONCE:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_set_anim(task, cmd->args[0], cmd->args[1] / 10.0f, 0);
                    task->Ectrl_step++;
                    break;

                case 1:
                    if (model->ani_fg & ANI_FG_END) {
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 3;
                    }
                    break;
            }
            break;

        case EC_ANIM_MOVE_POINT_FLY:
            switch (task->Ectrl_step) {
                case 0:
                    ene_util_set_anim(task, cmd->args[0], cmd->args[4] / 10.0f, 1);
                    task->Ectrl_step++;
                    break;

                case 1:
                    x = task->Etarget_x + cmd->args[1];
                    y = task->Etarget_y + cmd->args[2];
                    z = task->Etarget_z + cmd->args[3];
                    PRINTF(("ANI_MOVE_POINT [%f][%f][%f]\n", x, y, z));
                    PRINTF(("ANI_MOVE_POINT  %d\n", cmd->args[4]));

                    if (ene_move_to_point(task, x, y, z, cmd->args[4] / 10.0) == 0) {
                        task->Ectrl_step = 0;
                        task->Ectrl_pos += 6;
                    }
                    break;
            }
            break;

        case EC_PLAY_SOUND:
            PRINTF(("SOUNDSET [%d]\n", cmd->args[0]));
            SdSet2(cmd->args[0]);
            task->Ectrl_step = 0;
            task->Ectrl_pos += 2;
            break;

        case EC_MOVE_POINT_FLY:
            x = task->Etarget_x + cmd->args[0];
            y = task->Etarget_y + cmd->args[1];

            z = task->Etarget_z + cmd->args[2];
            if (ene_move_to_point(task, x, y, z, cmd->args[3] / 10.0) == 0) {
                task->Ectrl_step = 0;
                task->Ectrl_pos += 5;
            }
            break;
    }

    PRINTF(("ENEMY_CONTROL ERROR CODE\n"));
    return 0;
}
