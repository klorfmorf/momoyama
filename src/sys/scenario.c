/*
 * Author: Noriyuki Gonda (likely)
 */

#include "sys/scenario.h"
#include "save_flags.h"
#include "douchu/pl_init.h"
#include "enemy/ene_main.h"
#include "enemy/ene_util.h"
#include "sys/flag.h"
#include "sys/gfx_data.h"
#include "sys/rom_file.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "sys/wave_uty.h"
#include "sys/window.h"
#include "files/enums.h"
#include "data/scenario.h"

typedef enum ScenarioState {
    SCENARIO_RUN = 0,
    SCENARIO_TEXT = 1,
    SCENARIO_MENU = 2,
    SCENARIO_PAGE = 3,
    SCENARIO_BUTTON = 4,
    SCENARIO_WINDOW_OPEN = 5,
    SCENARIO_WINDOW_CLOSE = 6,
    SCENARIO_WAIT = 7
} ScenarioState;

extern void *g_scenario_scripts[794];
extern short g_scenario_script_file_ids[794];

// clang-format off

// <<<<< data >>>>>
Gfx g_scenario_cursor_tex_align[] = {
    gsSPEndDisplayList(),
};

unsigned short g_scenario_cursor_tex[] = {
#include "tex/main/scenario_cursor.inc.c"
};

Gfx g_scenario_button_tex_align[] = {
    gsSPEndDisplayList(),
};

unsigned short g_scenario_button_tex[] = {
#include "tex/main/scenario_button.inc.c"
};

void *g_scenario_file_names[123] = {
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, "Stage300", "Stage301",
    "Stage304", "Stage315", "Stage322", "Stage324",
    "Stage326", "Stage330", "Stage331", "Stage333",
    "StageKurashiki", "StageUni", "StageAgito", "StageAgito2",
    "StageHagure", "StageZazen", "StageShugyo", "StageOmatsu",
    "StageEraya", "StageIga", "StageDouchu", "StageImpact",
    "StageDragon", "StageSogen", "ShopChamise", "ShopHagure",
    "ShopZazen", "ShopErayatcha", "ShopOmatsuri", "ShopSogen",
    "ShopUranai", "StageOpening", "StageBoss", "StageKunimei",
    "StageKanmon", "StageEnding", "StageMizuki", "StageKageyama",
    "StageDanshin", "StageGojou", "Stage313",
};

#ifdef USA_0
void *g_scenario_msg_names[45] = {
    "ShopDigestSelect", "m_agito", "m_ajito2", "m_aki",
    "m_akiyoshi", "m_bossname", "m_danshin", "m_doutyu",
    "m_dragon", "m_eding", "m_eraya", "m_fuji",
    "m_gojyo", "m_hagure", "m_iga", "m_impact",
    "m_inaba", "m_iyo2", "m_kageyama", "m_kai",
    "m_kaigan", "m_kanmon", "m_kazura", "m_kunimei",
    "m_kurashiki", "m_kyotu", "m_meoto", "m_mise00",
    "m_mise01", "m_mise02", "m_mise03", "m_mise04",
    "m_mizuki", "m_musashi", "m_omatu", "m_oping",
    "m_osore", "m_sogen", "m_syugyo", "m_tyamise",
    "m_uranai", "m_zazen", "sc_temp", "sc_test_101",
    "sc_test_102",
};
#endif

Gfx g_scenario_sprite_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetCycleType(G_CYC_COPY),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetRenderMode(G_RM_TEX_EDGE, G_RM_TEX_EDGE2),
    gsSPEndDisplayList(),
};

int *g_scenario_script_pos = NULL;

unsigned int g_scenario_face_id = 0x00000100;

Task *g_scenario_task = NULL;

char g_scenario_separator[] = "**********************************************\n";

unsigned short g_scenario_face_file_ids[16] = {
    FILE_SC_FACE_PLAYER, FILE_SC_FACE_PLAYER, FILE_SC_FACE_PLAYER, FILE_SC_FACE_PLAYER,
    FILE_SC_FACE_SHALON, FILE_SC_FACE_BARON, FILE_SC_FACE_COLON, FILE_SC_FACE_DANSHIN,
    FILE_SC_FACE_POLON, FILE_SC_FACE_IMPACT, FILE_SC_FACE_KOREZOU, FILE_SC_FACE_KORYUTA,
    FILE_SC_FACE_MONOSHIRI, FILE_SC_FACE_OMITSU, FILE_SC_FACE_RANKO,
    0,
};

// <<<<< bss >>>>>
unsigned int     g_scenario_arg_1;
unsigned int     g_scenario_arg_2;
int              g_scenario_arg_3;
int              g_scenario_arg_4;
int              g_scenario_result;
int              g_scenario_window_id;
int              g_scenario_window_x;
int              g_scenario_window_y;
int              g_scenario_window_from_x;
int              g_scenario_window_from_y;
int              g_scenario_window_style;
int              g_scenario_window_effect;
int              g_scenario_no_cancel;
unsigned int     g_scenario_cancel_script;
int              g_scenario_unused_words[2];
int              g_scenario_char_wait;
int              g_scenario_char_timer[2];
int              g_scenario_chars_per_frame;
int              g_scenario_state[2];
ScenarioProgress g_scenario_progress;
ChoiceEntry     *g_scenario_cur_choice;
ChoiceEntry      g_scenario_choices[10];
TaskFunc         g_scenario_menu_exec;
int              g_scenario_unused_2;
ScenarioButton   g_scenario_button;
int              g_scenario_file_id;
int              g_scenario_seg_id;
int              g_scenario_addr_offset;
int              g_scenario_return_pos;
int              g_scenario_return_file_id;
unsigned char    g_scenario_paused[4];
int              g_scenario_controller_id;
int              g_scenario_chr;
Controller       g_scenario_controller;
int              g_scenario_is_choosing;
int              g_scenario_was_choosing;
int              g_scenario_chose;
int              g_scenario_choice_id;
unsigned char    g_scenario_delay[16];

// clang-format on

char *scenario_get_file_name(int id)
{
    return (g_scenario_file_names[id] != NULL) ? g_scenario_file_names[id] : "?";
}

void scenario_task_main(Task *task, Obj *obj)
{
    if (g_scenario_delay[0] != 0) {
        g_scenario_delay[0]--;
    } else {
        scrun();
        scenario_update_choosing();
    }
}

void scenario_task_init(Task *task, Obj *obj)
{
    g_scenario_task = task;
    scenario_stop();
    tsk_chg(scenario_task_main);
    g_scenario_delay[0] = 5;
}

void scenario_create_task(void)
{
    tsk_create(scenario_task_init, 0);
}

void scenario_kill_task(void)
{
    window_clear_all();
    tsk_kill(g_scenario_task);
    g_scenario_task = NULL;
}

void scenario_update_choosing(void)
{
    g_scenario_choice_id = scenario_get_choice_id();
    if (g_scenario_choice_id == -1) {
        if (g_scenario_was_choosing == 1) {
            g_scenario_chose = 1;
        } else {
            g_scenario_chose = 0;
        }

        g_scenario_was_choosing = g_scenario_is_choosing;
        g_scenario_is_choosing = 0;
    } else {
        g_scenario_chose = 0;
        g_scenario_was_choosing = g_scenario_is_choosing;
        g_scenario_is_choosing = 1;
    }

    if (g_scenario_is_choosing == 0 && g_scenario_was_choosing == 1) {
        g_scenario_chose = 1;
    } else {
        g_scenario_chose = 0;
    }
}

void scenario_read_controller(void)
{
    if (g_scenario_controller_id == 1) {
        g_scenario_controller = g_sys->controller[0];
    } else if (g_scenario_controller_id == 2) {
        g_scenario_controller = g_sys->controller[1];
    } else if (g_scenario_controller_id == 3) {
        g_scenario_controller.status = g_sys->controller[0].status | g_sys->controller[1].status;
        g_scenario_controller.btn_held_down =
            g_sys->controller[0].btn_held_down | g_sys->controller[1].btn_held_down;
        g_scenario_controller.btn_pressed =
            g_sys->controller[0].btn_pressed | g_sys->controller[1].btn_pressed;
        g_scenario_controller.stick_raw_x =
            g_sys->controller[0].stick_raw_x + g_sys->controller[1].stick_raw_x;
        g_scenario_controller.stick_raw_y =
            g_sys->controller[0].stick_raw_y + g_sys->controller[1].stick_raw_y;

        if (g_scenario_controller.stick_raw_x >= 128) {
            g_scenario_controller.stick_raw_x = 128;
        }
        if (g_scenario_controller.stick_raw_x < -128) {
            g_scenario_controller.stick_raw_x = -128;
        }
        if (g_scenario_controller.stick_raw_y >= 128) {
            g_scenario_controller.stick_raw_y = 128;
        }
        if (g_scenario_controller.stick_raw_y < -128) {
            g_scenario_controller.stick_raw_y = -128;
        }
    }
}

int scTalkStart(int index)
{
    if (scenario_is_running()) {
        scenario_stop();
        window_clear_all();
    }

    g_scenario_controller_id = 3;
    g_scenario_chr = -1;
    PRINTF(("scTalkStart started. MESSAGE:%d, Wave:%d, Addr:%08x\n", index,
            g_scenario_script_file_ids[index], g_scenario_scripts[index]));
    return scrunPrepare((int)g_scenario_scripts[index], g_scenario_script_file_ids[index]);
}

int scTalkStartPl(int index, int controller)
{
    if (scenario_is_running()) {
        scenario_stop();
        window_clear_all();
    }

    g_scenario_controller_id = controller;

    if (g_pl_tasks[controller] != NULL) {
        g_scenario_chr = g_pl_tasks[controller]->Pcharacter;
    } else {
        g_scenario_chr = -1;
    }

    return scrunPrepare((int)g_scenario_scripts[index], g_scenario_script_file_ids[index]);
}

void scenario_stop(void)
{
    scrunPrepare(0, -1);
}

void scenario_pause(void)
{
    g_scenario_paused[0] = 1;
}

void scenario_resume(void)
{
    g_scenario_paused[0] = 0;
}

int scrunPrepare(int script, int id)
{
    if (g_scenario_task == NULL) {
        PRINTF(("scrun: no scenario task?\n"));
        return 0;
    }

    PRINTF(("scrunprepare: %08x\n", script));
    g_scenario_file_id = id;

    if (id != -1) {
        g_scenario_progress.file_addr = wave_uty_get_addr(g_scenario_file_id);
        if (g_scenario_progress.file_addr == -1) {
            PRINTF(("scrunPrepare: fatal: undecoded wave: %d.\n", g_scenario_file_id));
            wave_uty_load(g_scenario_file_id);

            PRINTF(("次の行のコマンドを入力してください\n"));
            PRINTF(("echo \"%d %%ene_vwave %s_sc\" | mail usr01630\n", g_scenario_file_id,
                    scenario_get_file_name(g_scenario_file_id)));
            g_scenario_progress.file_addr = wave_uty_get_addr(g_scenario_file_id);
        }

        g_scenario_progress.file_addr &= ~LOADED_FILE_TLB;
        g_scenario_seg_id = rom_file_get_segment(g_scenario_file_id);
        g_scenario_addr_offset = scGetAddress(script, id) - script;
        g_scenario_script_pos = scenario_to_pointer(script);
    } else {
        g_scenario_progress.file_addr = 0;
        g_scenario_seg_id = 0;
        g_scenario_addr_offset = 0;
        g_scenario_script_pos = NULL;
        g_scenario_controller_id = 3;
        g_scenario_chr = -1;
    }

    g_scenario_arg_1 = 0;
    g_scenario_arg_2 = 0;
    g_scenario_arg_3 = 0;
    g_scenario_arg_4 = 0;
    g_scenario_result = 0;
    g_scenario_window_id = 0;
    g_scenario_window_x = 24;
    g_scenario_window_y = 24;
    g_scenario_window_from_x = 24;
    g_scenario_window_from_y = 24;
    g_scenario_window_style = 0;
    g_scenario_window_effect = 0;
    g_scenario_no_cancel = 0;
    g_scenario_cancel_script = 0;
    g_scenario_char_wait = 1;
    g_scenario_char_timer[0] = 0;
    g_scenario_chars_per_frame = 1;
    g_scenario_state[0] = SCENARIO_RUN;
    g_scenario_progress.text = NULL;
    g_scenario_progress.last_char = -1;
    g_scenario_menu_exec = NULL;
    g_scenario_progress.choice_state = 0;
    g_scenario_paused[0] = 0;
    g_scenario_progress.hurry = 0;
    g_scenario_is_choosing = 0;
    g_scenario_was_choosing = 0;
    g_scenario_chose = 0;
    g_scenario_choice_id = 0;
    flag_clear(SAVE_FLAG_SILENT_CHOICE);
    g_scenario_face_id = SCENARIO_FACE_NONE;
    SCENARIO_WORK(g_scenario_task)->cursor_blink = 0;
    SCENARIO_WORK(g_scenario_task)->button_blink = 0;

    return 1;
}

int scrun(void)
{
    int cmd;
    int *var;
    int op;
    int word;

    if (g_scenario_script_pos == NULL) {
        return 0;
    }
    if (g_scenario_paused[0] != 0) {
        return 2;
    }

    scenario_read_controller();

    while (g_scenario_script_pos != NULL) {
        switch (g_scenario_state[0]) {
            case SCENARIO_TEXT:
                scenario_run_text();
                return 1;

            case SCENARIO_MENU:
                scenario_run_menu();
                return 1;

            case SCENARIO_PAGE:
                scenario_wait_page();
                return 1;

            case SCENARIO_BUTTON:
                scenario_wait_btn();
                return 1;

            case SCENARIO_WINDOW_OPEN:
                scenario_wait_window_open();

                if (g_scenario_state[0] == SCENARIO_RUN) {
                    break;
                }

                return 1;

            case SCENARIO_WINDOW_CLOSE:
                scenario_wait_window_close();

                if (g_scenario_state[0] == SCENARIO_RUN) {
                    break;
                }

                return 1;

            case SCENARIO_WAIT:
                scenario_wait_frames();
                return 1;
        }

        cmd = *g_scenario_script_pos++;
        switch (cmd) {
            case SCENARIO_OP_LET:
                g_scenario_script_pos =
                    scenario_to_pointer((int)scenario_let(g_scenario_script_pos));
                break;

            case SCENARIO_OP_IF:
                var = (int *)*g_scenario_script_pos++;
                op = *g_scenario_script_pos++;

                word = *g_scenario_script_pos++;
                if (!scenario_compare(op, *var, word)) {
                    g_scenario_script_pos++;
                    g_scenario_script_pos++;
                }
                break;

            case SCENARIO_OP_END:
                PRINTF(("scrun: scenario end\n"));
                scenario_stop();
                g_scenario_delay[0] = 3;
                return 1;

            case SCENARIO_OP_JUMP:
                g_scenario_script_pos = scenario_to_pointer(*g_scenario_script_pos);
                break;

            case SCENARIO_OP_CALL:
                word = *g_scenario_script_pos++;
                ((void (*)(void))word)();
                break;

            case SCENARIO_OP_TEXT:
                g_scenario_progress.text = (short *)scenario_to_pointer(*g_scenario_script_pos);
                scenario_run_text();

                if (g_scenario_script_pos == NULL) {
                    continue;
                }

                g_scenario_script_pos++;

                if (g_scenario_state[0] == SCENARIO_WINDOW_OPEN) {
                    continue;
                }
                break;

            case SCENARIO_OP_MENU:
                g_scenario_script_pos =
                    scenario_to_pointer((int)scenario_start_menu(g_scenario_script_pos));
                break;

            case SCENARIO_OP_FLAG_SET:
                flag_set(*g_scenario_script_pos++);
                break;

            case SCENARIO_OP_FLAG_CLEAR:
                flag_clear(*g_scenario_script_pos++);
                break;

            case SCENARIO_OP_FLAG_JUMP:
                if (flag_test(*g_scenario_script_pos++)) {
                    g_scenario_script_pos = scenario_to_pointer(*g_scenario_script_pos);
                } else {
                    g_scenario_script_pos++;
                }
                break;

            default:
                scenario_stop();
                break;
        }
    }

    return 0;
}

int scenario_compare(int op, int a, int b)
{
    int result = 0;

    if (op == SCENARIO_OP_EQ) {
        if (a == b) {
            result = 1;
        }
    } else if (op == SCENARIO_OP_NE) {
        if (a != b) {
            result = 1;
        }
    } else if (op == SCENARIO_OP_LT) {
        if (a < b) {
            result = 1;
        }
    } else if (op == SCENARIO_OP_GT) {
        if (a > b) {
            result = 1;
        }
    } else if (op == SCENARIO_OP_LE) {
        if (a <= b) {
            result = 1;
        }
    } else if (op == SCENARIO_OP_GE) {
        if (a >= b) {
            result = 1;
        }
    } else {
        b = *(int *)b;

        if (op == SCENARIO_OP_EQ_VAR) {
            if (a == b) {
                result = 1;
            }
        } else if (op == SCENARIO_OP_NE_VAR) {
            if (a != b) {
                result = 1;
            }
        } else if (op == SCENARIO_OP_LT_VAR) {
            if (a < b) {
                result = 1;
            }
        } else if (op == SCENARIO_OP_GT_VAR) {
            if (a > b) {
                result = 1;
            }
        } else if (op == SCENARIO_OP_LE_VAR) {
            if (a <= b) {
                result = 1;
            }
        } else if (op == SCENARIO_OP_GE_VAR) {
            if (a >= b) {
                result = 1;
            }
        }
    }

    return result;
}

int *scenario_let(int *pos)
{
    int *var = scenario_to_pointer(*pos++);

    switch (*pos++) {
        case SCENARIO_OP_SET:
            *var = *pos++;
            break;
        case SCENARIO_OP_ADD:
            *var += *pos++;
            break;
        case SCENARIO_OP_SUB:
            *var -= *pos++;
            break;
        case SCENARIO_OP_COPY:
            *var = *scenario_to_pointer(*pos);
            pos++;
            break;
        case SCENARIO_OP_SET_PRINT:
        case SCENARIO_OP_SET_PRINT2:
            PRINTF(("%=: 0x%08x\n", *pos));
            *var = *pos++;
            break;
    }

    return pos;
}

void scenario_run_text(void)
{
    int count;
    int extra = 0;

    for (count = 0; count < g_scenario_chars_per_frame && extra < 3; count++) {
    next:
        g_scenario_progress.text =
            scenario_put_char(g_scenario_window_id, g_scenario_progress.text);

        if (g_scenario_state[0] == SCENARIO_PAGE || g_scenario_state[0] == SCENARIO_BUTTON
            || g_scenario_state[0] == SCENARIO_WINDOW_OPEN
            || g_scenario_state[0] == SCENARIO_WINDOW_CLOSE) {
            g_scenario_progress.hurry = 0;
            return;
        }

        g_scenario_state[0] = SCENARIO_TEXT;

        if (g_scenario_progress.text == NULL) {
            g_scenario_progress.text = NULL;
            g_scenario_state[0] = SCENARIO_RUN;
            return;
        }

        if (g_scenario_no_cancel == 0) {
            if (g_scenario_controller.btn_pressed & B_BUTTON) {
                g_scenario_progress.hurry = 0;

                if (g_scenario_cancel_script == 0) {
                    scenario_cancel();
                    return;
                }

                g_scenario_state[0] = SCENARIO_RUN;
                g_scenario_script_pos = scenario_to_pointer(g_scenario_cancel_script);
            }

            if (g_scenario_progress.hurry != 0) {
                if (g_scenario_controller.btn_held_down & A_BUTTON) {
                    if (extra++ < 3) {
                        goto next;
                    }
                } else {
                    g_scenario_progress.hurry = 0;
                }
            } else if (g_scenario_controller.btn_pressed & A_BUTTON) {
                g_scenario_progress.hurry = 1;

                if (extra++ < 3) {
                    goto next;
                }
            }
        }
    }
}

int scGetAddress(int offset, int id)
{
    unsigned int addr = wave_uty_get_addr(id);
    int slot;

    if (addr == -1) {
        PRINTF(("scGetAddress: fatal: undecoded wave: %d.\n", g_scenario_file_id));
        wave_uty_load(g_scenario_file_id);
        PRINTF(("次の行のコマンドを入力してください\n"));
        PRINTF(("echo \"%d %%ene_vwave %s_sc\" | mail usr01630\n", g_scenario_file_id,
                scenario_get_file_name(g_scenario_file_id)));
        addr = wave_uty_get_addr(g_scenario_file_id);
    }

    slot = rom_file_get_segment(id);
    addr &= ~LOADED_FILE_TLB;
    return offset - (slot << 24) + addr;
}

int *scenario_to_pointer(int word)
{
    if (word < 0) {
        return (int *)word;
    }
    if (g_scenario_seg_id != -1) {
        return (int *)(word + g_scenario_addr_offset);
    }

    return (int *)word;
}

short *scenario_put_char(int window, short *text)
{
next:

    if (*text >= 0) {
        if (scenario_wait_char()) {
            int *length = &g_scenario_char_wait;

            g_scenario_progress.last_char = -1;
            PRINTF_DEAD(("sc: B button cancel\n"));
            g_scenario_char_timer[0] = *length;
            goto end;
        }

        window_add_char(window, *text);
        g_scenario_progress.last_char = *text++;

        if (g_scenario_char_wait == 0) {
            goto next;
        }

        g_scenario_char_timer[0] = g_scenario_char_wait;
        goto end;
    }

    if (*text == -1) {
        g_scenario_progress.last_char = -1;
        return NULL;
    }

    {
        int *length = &g_scenario_char_wait;

        g_scenario_progress.last_char = -1;
        text = scenario_put_ctrl_code(window, text);
        g_scenario_char_timer[0] = *length;
    }

end:
    return text;
}

// clang-format off
// Defined here to match the order of .rodata
char *g_scenario_face_names[15] = {
    "player",
    "player",
    "player",
    "player",
    "shalon",
    "baron",
    "colon",
    "danshin",
    "polon",
    "impact",
    "korezou",
    "koryuta",
    "monoshiri",
    "omitsu",
    "ranko",
};

unsigned int g_scenario_file_ids[] = {
#define SCENARIO(name, id, source) id,
#define TEMP_SCENARIO(name, id, source)
#include "files.h"
    FILE_SC_TEMP_TLB,
    0, 0,
};

void *g_scenario_scripts[794] = {
    scenario_message_0,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_5,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_10,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_15,
    scenario_message_16,
    NULL,
    NULL,
    NULL,
    scenario_message_20,
    scenario_message_21,
    scenario_message_22,
    scenario_message_23,
    NULL,
    scenario_message_25,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_30,
    scenario_message_31,
    NULL,
    NULL,
    NULL,
    scenario_message_35,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_40,
    scenario_message_41,
    NULL,
    NULL,
    NULL,
    scenario_message_45,
    scenario_message_46,
    NULL,
    NULL,
    NULL,
    scenario_message_50,
    scenario_message_51,
    scenario_message_52,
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
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_100,
    scenario_message_101,
    scenario_message_102,
    scenario_message_103,
    scenario_message_104,
    scenario_message_105,
    scenario_message_106,
    scenario_message_107,
    scenario_message_108,
    scenario_message_109,
    scenario_message_110,
    scenario_message_111,
    scenario_message_112,
    scenario_message_113,
    scenario_message_114,
    scenario_message_115,
    scenario_message_116,
    scenario_message_117,
    scenario_message_118,
    scenario_message_119,
    scenario_message_120,
    scenario_message_121,
    scenario_message_122,
    scenario_message_123,
    scenario_message_124,
    scenario_message_125,
    scenario_message_126,
    scenario_message_127,
    scenario_message_128,
    scenario_message_129,
    scenario_message_130,
    scenario_message_131,
    scenario_message_132,
    scenario_message_133,
    scenario_message_134,
    scenario_message_135,
    scenario_message_136,
    scenario_message_137,
    scenario_message_138,
    scenario_message_139,
    scenario_message_140,
    scenario_message_141,
    scenario_message_142,
    scenario_message_143,
    scenario_message_144,
    scenario_message_145,
    scenario_message_146,
    scenario_message_147,
    scenario_message_148,
    scenario_message_149,
    scenario_message_150,
    scenario_message_151,
    scenario_message_152,
    scenario_message_153,
    scenario_message_154,
    scenario_message_155,
    scenario_message_156,
    scenario_message_157,
    scenario_message_158,
    scenario_message_159,
    scenario_message_160,
    scenario_message_161,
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
    scenario_message_200,
    scenario_message_201,
    scenario_message_202,
    scenario_message_203,
    scenario_message_204,
    scenario_message_205,
    scenario_message_206,
    scenario_message_207,
    scenario_message_208,
    scenario_message_209,
    scenario_message_210,
    scenario_message_211,
    scenario_message_212,
    scenario_message_213,
    scenario_message_214,
    scenario_message_215,
    scenario_message_216,
    scenario_message_217,
    scenario_message_218,
    scenario_message_219,
    scenario_message_220,
    scenario_message_221,
    scenario_message_222,
    scenario_message_223,
    scenario_message_224,
    scenario_message_225,
    scenario_message_226,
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
    scenario_message_250,
    scenario_message_251,
    scenario_message_252,
    scenario_message_253,
    scenario_message_254,
    scenario_message_255,
    scenario_message_256,
    scenario_message_257,
    scenario_message_258,
    scenario_message_259,
    scenario_message_260,
    scenario_message_261,
    scenario_message_262,
    scenario_message_263,
    scenario_message_264,
    scenario_message_265,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_270,
    scenario_message_271,
    scenario_message_272,
    scenario_message_273,
    scenario_message_274,
    scenario_message_275,
    scenario_message_276,
    scenario_message_277,
    scenario_message_278,
    scenario_message_279,
    scenario_message_280,
    scenario_message_281,
    scenario_message_282,
    scenario_message_283,
    scenario_message_284,
    scenario_message_285,
    scenario_message_286,
    scenario_message_287,
    scenario_message_288,
    scenario_message_289,
    scenario_message_290,
    scenario_message_291,
    scenario_message_292,
    scenario_message_293,
    scenario_message_294,
    scenario_message_295,
    scenario_message_296,
    scenario_message_297,
    scenario_message_298,
    scenario_message_299,
    scenario_message_300,
    scenario_message_301,
    scenario_message_302,
    scenario_message_303,
    scenario_message_304,
    scenario_message_305,
    scenario_message_306,
    scenario_message_307,
    scenario_message_308,
    scenario_message_309,
    scenario_message_310,
    scenario_message_311,
    scenario_message_312,
    scenario_message_313,
    scenario_message_314,
    scenario_message_315,
    scenario_message_316,
    scenario_message_317,
    scenario_message_318,
    scenario_message_319,
    scenario_message_320,
    scenario_message_321,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_330,
    scenario_message_331,
    scenario_message_332,
    scenario_message_333,
    scenario_message_334,
    scenario_message_335,
    scenario_message_336,
    scenario_message_337,
    scenario_message_338,
    scenario_message_339,
    scenario_message_340,
    scenario_message_341,
    scenario_message_342,
    scenario_message_343,
    scenario_message_344,
    scenario_message_345,
    scenario_message_346,
    scenario_message_347,
    scenario_message_348,
    scenario_message_349,
    scenario_message_350,
    scenario_message_351,
    scenario_message_352,
    scenario_message_353,
    scenario_message_354,
    scenario_message_355,
    scenario_message_356,
    scenario_message_357,
    scenario_message_358,
    scenario_message_359,
    scenario_message_360,
    scenario_message_361,
    scenario_message_362,
    scenario_message_363,
    scenario_message_364,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_370,
    scenario_message_371,
    scenario_message_372,
    scenario_message_373,
    scenario_message_374,
    scenario_message_375,
    scenario_message_376,
    scenario_message_377,
    scenario_message_378,
    scenario_message_379,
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
    scenario_message_390,
    scenario_message_391,
    scenario_message_392,
    scenario_message_393,
    scenario_message_394,
    scenario_message_395,
    scenario_message_396,
    scenario_message_397,
    scenario_message_398,
    scenario_message_399,
    scenario_message_400,
    scenario_message_401,
    scenario_message_402,
    scenario_message_403,
    scenario_message_404,
    scenario_message_405,
    scenario_message_406,
    scenario_message_407,
    scenario_message_408,
    scenario_message_409,
    scenario_message_410,
    scenario_message_411,
    scenario_message_412,
    scenario_message_413,
    scenario_message_414,
    scenario_message_415,
    scenario_message_416,
    scenario_message_417,
    scenario_message_418,
    scenario_message_419,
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
    scenario_message_430,
    scenario_message_431,
    scenario_message_432,
    scenario_message_433,
    scenario_message_434,
    scenario_message_435,
    scenario_message_436,
    scenario_message_437,
    scenario_message_438,
    scenario_message_439,
    scenario_message_440,
    scenario_message_441,
    scenario_message_442,
    scenario_message_443,
    scenario_message_444,
    scenario_message_445,
    scenario_message_446,
    scenario_message_447,
    scenario_message_448,
    scenario_message_449,
    scenario_message_450,
    scenario_message_451,
    scenario_message_452,
    scenario_message_453,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_460,
    scenario_message_461,
    scenario_message_462,
    scenario_message_463,
    scenario_message_464,
    scenario_message_465,
    scenario_message_466,
    scenario_message_467,
    scenario_message_468,
    scenario_message_469,
    scenario_message_470,
    scenario_message_471,
    scenario_message_472,
    scenario_message_473,
    scenario_message_474,
    scenario_message_475,
    scenario_message_476,
    scenario_message_477,
    scenario_message_478,
    scenario_message_479,
    scenario_message_480,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_490,
    scenario_message_491,
    scenario_message_492,
    scenario_message_493,
    scenario_message_494,
    scenario_message_495,
    scenario_message_496,
    scenario_message_497,
    scenario_message_498,
    scenario_message_499,
    scenario_message_500,
    scenario_message_501,
    scenario_message_502,
    scenario_message_503,
    scenario_message_504,
    scenario_message_505,
    scenario_message_506,
    scenario_message_507,
    scenario_message_508,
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
    scenario_message_530,
    scenario_message_531,
    NULL,
    NULL,
    NULL,
    scenario_message_535,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_540,
    scenario_message_541,
    scenario_message_542,
    scenario_message_543,
    scenario_message_544,
    scenario_message_545,
    scenario_message_546,
    scenario_message_547,
    scenario_message_548,
    scenario_message_549,
    scenario_message_550,
    scenario_message_551,
    scenario_message_552,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_560,
    scenario_message_561,
    scenario_message_562,
    scenario_message_563,
    scenario_message_564,
    scenario_message_565,
    scenario_message_566,
    scenario_message_567,
    scenario_message_568,
    scenario_message_569,
    scenario_message_570,
    scenario_message_571,
    scenario_message_572,
    scenario_message_573,
    scenario_message_574,
    scenario_message_575,
    scenario_message_576,
    scenario_message_577,
    scenario_message_578,
    NULL,
    scenario_message_580,
    scenario_message_581,
    scenario_message_582,
    scenario_message_583,
    scenario_message_584,
    scenario_message_585,
    scenario_message_586,
    scenario_message_587,
    scenario_message_588,
    scenario_message_589,
    scenario_message_590,
    scenario_message_591,
    scenario_message_592,
    scenario_message_593,
    scenario_message_594,
    scenario_message_595,
    scenario_message_596,
    scenario_message_597,
    scenario_message_598,
    NULL,
    scenario_message_600,
    scenario_message_601,
    scenario_message_602,
    scenario_message_603,
    scenario_message_604,
    scenario_message_605,
    scenario_message_606,
    scenario_message_607,
    scenario_message_608,
    scenario_message_609,
    scenario_message_610,
    scenario_message_611,
    scenario_message_612,
    scenario_message_613,
    scenario_message_614,
    scenario_message_615,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_620,
    scenario_message_621,
    scenario_message_622,
    scenario_message_623,
    scenario_message_624,
    scenario_message_625,
    scenario_message_626,
    scenario_message_627,
    scenario_message_628,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_635,
    scenario_message_636,
    scenario_message_637,
    scenario_message_638,
    scenario_message_639,
    scenario_message_640,
    scenario_message_641,
    scenario_message_642,
    scenario_message_643,
    NULL,
    NULL,
    NULL,
    NULL,
    scenario_message_648,
    NULL,
    scenario_message_650,
    scenario_message_651,
    scenario_message_652,
    scenario_message_653,
    scenario_message_654,
    scenario_message_655,
    scenario_message_656,
    scenario_message_657,
    scenario_message_658,
    scenario_message_659,
    scenario_message_660,
    scenario_message_661,
    scenario_message_662,
    NULL,
    NULL,
    scenario_message_665,
    scenario_message_666,
    scenario_message_667,
    scenario_message_668,
    scenario_message_669,
    scenario_message_670,
    scenario_message_671,
    NULL,
    NULL,
    NULL,
    scenario_message_675,
    scenario_message_676,
    scenario_message_677,
    scenario_message_678,
    scenario_message_679,
    scenario_message_680,
    scenario_message_681,
    scenario_message_682,
    scenario_message_683,
    scenario_message_684,
    scenario_message_685,
    scenario_message_686,
    scenario_message_687,
    scenario_message_688,
    scenario_message_689,
    scenario_message_690,
    scenario_message_691,
    scenario_message_692,
    scenario_message_693,
    scenario_message_694,
    scenario_message_695,
    scenario_message_696,
    scenario_message_697,
    scenario_message_698,
    scenario_message_699,
    scenario_message_700,
    scenario_message_701,
    scenario_message_702,
    scenario_message_703,
    scenario_message_704,
    scenario_message_705,
    scenario_message_706,
    scenario_message_707,
    scenario_message_708,
    scenario_message_709,
    scenario_message_710,
    scenario_message_711,
    scenario_message_712,
    scenario_message_713,
    scenario_message_714,
    scenario_message_715,
    scenario_message_716,
    scenario_message_717,
    scenario_message_718,
    scenario_message_719,
    scenario_message_720,
    scenario_message_721,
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
    scenario_message_750,
    scenario_message_751,
    scenario_message_752,
    scenario_message_753,
    scenario_message_754,
    scenario_message_755,
    scenario_message_756,
    scenario_message_757,
    NULL,
    NULL,
    scenario_message_760,
    scenario_message_761,
    scenario_message_762,
    scenario_message_763,
    scenario_message_764,
    scenario_message_765,
    scenario_message_766,
    scenario_message_767,
    scenario_message_768,
    scenario_message_769,
    scenario_message_770,
    scenario_message_771,
    scenario_message_772,
    NULL,
    NULL,
    scenario_message_775,
    scenario_message_776,
    scenario_message_777,
    NULL,
    NULL,
    scenario_message_780,
    scenario_message_781,
    scenario_message_782,
    NULL,
    NULL,
    scenario_message_785,
    scenario_message_786,
    scenario_message_787,
    scenario_message_788,
    scenario_message_789,
    scenario_message_790,
    scenario_message_791,
    scenario_message_792,
    scenario_message_793,
};

short g_scenario_script_file_ids[794] = {
    FILE_SC_KAI_TLB,
    0,
    0,
    0,
    0,
    FILE_SC_FUJI_TLB,
    0,
    0,
    0,
    0,
    FILE_SC_MUSASHI_TLB,
    0,
    0,
    0,
    0,
    FILE_SC_KAZURA_TLB,
    FILE_SC_KAZURA_TLB,
    0,
    0,
    0,
    FILE_SC_IYO2_TLB,
    FILE_SC_IYO2_TLB,
    FILE_SC_IYO2_TLB,
    FILE_SC_IYO2_TLB,
    0,
    FILE_SC_AKI_TLB,
    0,
    0,
    0,
    0,
    FILE_SC_AKIYOSHI_TLB,
    FILE_SC_AKIYOSHI_TLB,
    0,
    0,
    0,
    FILE_SC_INABA_TLB,
    0,
    0,
    0,
    0,
    FILE_SC_OSORE_TLB,
    FILE_SC_OSORE_TLB,
    0,
    0,
    0,
    FILE_SC_KAIGAN_TLB,
    FILE_SC_KAIGAN_TLB,
    0,
    0,
    0,
    FILE_SC_KURASHIKI_TLB,
    FILE_SC_KURASHIKI_TLB,
    FILE_SC_KURASHIKI_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    FILE_SC_KYOTU_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    FILE_SC_AGITO_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    FILE_SC_AJITO2_TLB,
    0,
    0,
    0,
    0,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    FILE_SC_HAGURE_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    FILE_SC_ZAZEN_TLB,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_SYUGYO_TLB,
    FILE_SC_SYUGYO_TLB,
    FILE_SC_SYUGYO_TLB,
    FILE_SC_SYUGYO_TLB,
    FILE_SC_SYUGYO_TLB,
    FILE_SC_SYUGYO_TLB,
    FILE_SC_SYUGYO_TLB,
    FILE_SC_SYUGYO_TLB,
    FILE_SC_SYUGYO_TLB,
    FILE_SC_SYUGYO_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    FILE_SC_OMATU_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    FILE_SC_ERAYA_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    FILE_SC_IGA_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    FILE_SC_DOUTYU_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_IMPACT_TLB,
    FILE_SC_IMPACT_TLB,
    0,
    0,
    0,
    FILE_SC_DRAGON_TLB,
    0,
    0,
    0,
    0,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    FILE_SC_SOGEN_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    FILE_SC_TYAMISE_TLB,
    0,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE00_TLB,
    FILE_SC_MISE01_TLB,
    FILE_SC_MISE01_TLB,
    FILE_SC_MISE01_TLB,
    FILE_SC_MISE01_TLB,
    FILE_SC_MISE01_TLB,
    FILE_SC_MISE01_TLB,
    FILE_SC_MISE01_TLB,
    FILE_SC_MISE01_TLB,
    FILE_SC_MISE01_TLB,
    0,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    FILE_SC_MISE02_TLB,
    0,
    0,
    0,
    0,
    FILE_SC_MISE03_TLB,
    FILE_SC_MISE03_TLB,
    FILE_SC_MISE03_TLB,
    FILE_SC_MISE03_TLB,
    FILE_SC_MISE03_TLB,
    FILE_SC_MISE03_TLB,
    FILE_SC_MISE03_TLB,
    FILE_SC_MISE03_TLB,
    FILE_SC_MISE03_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_MISE04_TLB,
    FILE_SC_MISE04_TLB,
    FILE_SC_MISE04_TLB,
    FILE_SC_MISE04_TLB,
    FILE_SC_MISE04_TLB,
    FILE_SC_MISE04_TLB,
    FILE_SC_MISE04_TLB,
    FILE_SC_MISE04_TLB,
    FILE_SC_MISE04_TLB,
    0,
    0,
    0,
    0,
    FILE_SC_URANAI_TLB,
    0,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    FILE_SC_OPING_TLB,
    0,
    0,
    FILE_SC_BOSSNAME_TLB,
    FILE_SC_BOSSNAME_TLB,
    FILE_SC_BOSSNAME_TLB,
    FILE_SC_BOSSNAME_TLB,
    FILE_SC_BOSSNAME_TLB,
    FILE_SC_BOSSNAME_TLB,
    FILE_SC_BOSSNAME_TLB,
    0,
    0,
    0,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    FILE_SC_KUNIMEI_TLB,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    FILE_SC_KANMON_TLB,
    FILE_SC_KANMON_TLB,
    FILE_SC_KANMON_TLB,
    FILE_SC_KANMON_TLB,
    FILE_SC_KANMON_TLB,
    FILE_SC_KANMON_TLB,
    FILE_SC_KANMON_TLB,
    FILE_SC_KANMON_TLB,
    0,
    0,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    FILE_SC_EDING_TLB,
    0,
    0,
    FILE_SC_MIZUKI_TLB,
    FILE_SC_KAGEYAMA_TLB,
    FILE_SC_DANSHIN_TLB,
    0,
    0,
    FILE_SC_GOJYO_TLB,
    FILE_SC_GOJYO_TLB,
    FILE_SC_GOJYO_TLB,
    0,
    0,
    FILE_SC_MEOTO_TLB,
    FILE_SC_MEOTO_TLB,
    FILE_SC_MEOTO_TLB,
    FILE_SC_MEOTO_TLB,
    FILE_SC_MEOTO_TLB,
    FILE_SC_MEOTO_TLB,
    FILE_SC_TEMP_TLB,
    FILE_SC_TEMP_TLB,
    FILE_SC_TEMP_TLB,
};

unsigned short g_scenario_unused_table[1018] = {
    0x0000, 0x0000, 0x0005, 0x0000, 0x000A, 0x0000, 0x000F, 0x0000, 0x0010, 0x0000, 0x0014, 0x0000,
    0x0015, 0x0000, 0x0016, 0x0000, 0x0017, 0x0000, 0x0019, 0x0000, 0x001E, 0x0000, 0x001F, 0x0000,
    0x0023, 0x0000, 0x0028, 0x0000, 0x0029, 0x0000, 0x002D, 0x0000, 0x002E, 0x0000, 0x0032, 0x0000,
    0x0033, 0x0000, 0x0034, 0x0000, 0x0064, 0x0000, 0x0065, 0x0000, 0x0066, 0x0000, 0x0067, 0x0000,
    0x0068, 0x0000, 0x0069, 0x0000, 0x006A, 0x0000, 0x006B, 0x0000, 0x006C, 0x0000, 0x006D, 0x0000,
    0x006E, 0x0000, 0x006F, 0x0000, 0x0070, 0x0000, 0x0071, 0x0000, 0x0072, 0x0000, 0x0073, 0x0000,
    0x0074, 0x0000, 0x0075, 0x0000, 0x0076, 0x0000, 0x0077, 0x0000, 0x0078, 0x0000, 0x0079, 0x0000,
    0x007A, 0x0000, 0x007B, 0x0000, 0x007C, 0x0000, 0x007D, 0x0000, 0x007E, 0x0000, 0x007F, 0x0000,
    0x0080, 0x0000, 0x0081, 0x0000, 0x0082, 0x0000, 0x0083, 0x0000, 0x0084, 0x0000, 0x0085, 0x0000,
    0x0086, 0x0000, 0x0087, 0x0000, 0x0088, 0x0000, 0x0089, 0x0000, 0x008A, 0x0000, 0x008B, 0x0000,
    0x008C, 0x0000, 0x008D, 0x0000, 0x008E, 0x0000, 0x008F, 0x0000, 0x0090, 0x0000, 0x0091, 0x0000,
    0x0092, 0x0000, 0x0093, 0x0000, 0x0094, 0x0000, 0x0095, 0x0000, 0x0096, 0x0000, 0x0097, 0x0000,
    0x0098, 0x0000, 0x0099, 0x0000, 0x009A, 0x0000, 0x009B, 0x0000, 0x009C, 0x0000, 0x009D, 0x0000,
    0x009E, 0x0000, 0x009F, 0x0000, 0x00A0, 0x0000, 0x00A1, 0x0000, 0x00C8, 0x0000, 0x00C9, 0x0000,
    0x00CA, 0x0000, 0x00CB, 0x0000, 0x00CC, 0x0000, 0x00CD, 0x0000, 0x00CE, 0x0000, 0x00CF, 0x0000,
    0x00D0, 0x0000, 0x00D1, 0x0000, 0x00D2, 0x0000, 0x00D3, 0x0000, 0x00D4, 0x0000, 0x00D5, 0x0000,
    0x00D6, 0x0000, 0x00D7, 0x0000, 0x00D8, 0x0000, 0x00D9, 0x0000, 0x00DA, 0x0000, 0x00DB, 0x0000,
    0x00DC, 0x0000, 0x00DD, 0x0000, 0x00DE, 0x0000, 0x00DF, 0x0000, 0x00E0, 0x0000, 0x00E1, 0x0000,
    0x00E2, 0x0000, 0x00FA, 0x0000, 0x00FB, 0x0000, 0x00FC, 0x0000, 0x00FD, 0x0000, 0x00FE, 0x0000,
    0x00FF, 0x0000, 0x0100, 0x0000, 0x0101, 0x0000, 0x0102, 0x0000, 0x0103, 0x0000, 0x0104, 0x0000,
    0x0105, 0x0000, 0x0106, 0x0000, 0x0107, 0x0000, 0x0108, 0x0000, 0x0109, 0x0000, 0x010E, 0x0000,
    0x010F, 0x0000, 0x0110, 0x0000, 0x0111, 0x0000, 0x0112, 0x0000, 0x0113, 0x0000, 0x0114, 0x0000,
    0x0115, 0x0000, 0x0116, 0x0000, 0x0117, 0x0000, 0x0118, 0x0000, 0x0119, 0x0000, 0x011A, 0x0000,
    0x011B, 0x0000, 0x011C, 0x0000, 0x011D, 0x0000, 0x011E, 0x0000, 0x011F, 0x0000, 0x0120, 0x0000,
    0x0121, 0x0000, 0x0122, 0x0000, 0x0123, 0x0000, 0x0124, 0x0000, 0x0125, 0x0000, 0x0126, 0x0000,
    0x0127, 0x0000, 0x0128, 0x0000, 0x0129, 0x0000, 0x012A, 0x0000, 0x012B, 0x0000, 0x012C, 0x0000,
    0x012D, 0x0000, 0x012E, 0x0000, 0x012F, 0x0000, 0x0130, 0x0000, 0x0131, 0x0000, 0x0132, 0x0000,
    0x0133, 0x0000, 0x0134, 0x0000, 0x0135, 0x0000, 0x0136, 0x0000, 0x0137, 0x0000, 0x0138, 0x0000,
    0x0139, 0x0000, 0x013A, 0x0000, 0x013B, 0x0000, 0x013C, 0x0000, 0x013D, 0x0000, 0x013E, 0x0000,
    0x013F, 0x0000, 0x0140, 0x0000, 0x0141, 0x0000, 0x014A, 0x0000, 0x014B, 0x0000, 0x014C, 0x0000,
    0x014D, 0x0000, 0x014E, 0x0000, 0x014F, 0x0000, 0x0150, 0x0000, 0x0151, 0x0000, 0x0152, 0x0000,
    0x0153, 0x0000, 0x0154, 0x0000, 0x0155, 0x0000, 0x0156, 0x0000, 0x0157, 0x0000, 0x0158, 0x0000,
    0x0159, 0x0000, 0x015A, 0x0000, 0x015B, 0x0000, 0x015C, 0x0000, 0x015D, 0x0000, 0x015E, 0x0000,
    0x015F, 0x0000, 0x0160, 0x0000, 0x0161, 0x0000, 0x0162, 0x0000, 0x0163, 0x0000, 0x0164, 0x0000,
    0x0165, 0x0000, 0x0166, 0x0000, 0x0167, 0x0000, 0x0168, 0x0000, 0x0169, 0x0000, 0x016A, 0x0000,
    0x016B, 0x0000, 0x016C, 0x0000, 0x0172, 0x0000, 0x0173, 0x0000, 0x0174, 0x0000, 0x0175, 0x0000,
    0x0176, 0x0000, 0x0177, 0x0000, 0x0178, 0x0000, 0x0179, 0x0000, 0x017A, 0x0000, 0x017B, 0x0000,
    0x0186, 0x0000, 0x0187, 0x0000, 0x0188, 0x0000, 0x0189, 0x0000, 0x018A, 0x0000, 0x018B, 0x0000,
    0x018C, 0x0000, 0x018D, 0x0000, 0x018E, 0x0000, 0x018F, 0x0000, 0x0190, 0x0000, 0x0191, 0x0000,
    0x0192, 0x0000, 0x0193, 0x0000, 0x0194, 0x0000, 0x0195, 0x0000, 0x0196, 0x0000, 0x0197, 0x0000,
    0x0198, 0x0000, 0x0199, 0x0000, 0x019A, 0x0000, 0x019B, 0x0000, 0x019C, 0x0000, 0x019D, 0x0000,
    0x019E, 0x0000, 0x019F, 0x0000, 0x01A0, 0x0000, 0x01A1, 0x0000, 0x01A2, 0x0000, 0x01A3, 0x0000,
    0x01AE, 0x0000, 0x01AF, 0x0000, 0x01B0, 0x0000, 0x01B1, 0x0000, 0x01B2, 0x0000, 0x01B3, 0x0000,
    0x01B4, 0x0000, 0x01B5, 0x0000, 0x01B6, 0x0000, 0x01B7, 0x0000, 0x01B8, 0x0000, 0x01B9, 0x0000,
    0x01BA, 0x0000, 0x01BB, 0x0000, 0x01BC, 0x0000, 0x01BD, 0x0000, 0x01BE, 0x0000, 0x01BF, 0x0000,
    0x01C0, 0x0000, 0x01C1, 0x0000, 0x01C2, 0x0000, 0x01C3, 0x0000, 0x01C4, 0x0000, 0x01C5, 0x0000,
    0x01CC, 0x0000, 0x01CD, 0x0000, 0x01CE, 0x0000, 0x01CF, 0x0000, 0x01D0, 0x0000, 0x01D1, 0x0000,
    0x01D2, 0x0000, 0x01D3, 0x0000, 0x01D4, 0x0000, 0x01D5, 0x0000, 0x01D6, 0x0000, 0x01D7, 0x0000,
    0x01D8, 0x0000, 0x01D9, 0x0000, 0x01DA, 0x0000, 0x01DB, 0x0000, 0x01DC, 0x0000, 0x01DD, 0x0000,
    0x01DE, 0x0000, 0x01DF, 0x0000, 0x01E0, 0x0000, 0x01EA, 0x0000, 0x01EB, 0x0000, 0x01EC, 0x0000,
    0x01ED, 0x0000, 0x01EE, 0x0000, 0x01EF, 0x0000, 0x01F0, 0x0000, 0x01F1, 0x0000, 0x01F2, 0x0000,
    0x01F3, 0x0000, 0x01F4, 0x0000, 0x01F5, 0x0000, 0x01F6, 0x0000, 0x01F7, 0x0000, 0x01F8, 0x0000,
    0x01F9, 0x0000, 0x01FA, 0x0000, 0x01FB, 0x0000, 0x01FC, 0x0000, 0x0212, 0x0000, 0x0213, 0x0000,
    0x0217, 0x0000, 0x021C, 0x0000, 0x021D, 0x0000, 0x021E, 0x0000, 0x021F, 0x0000, 0x0220, 0x0000,
    0x0221, 0x0000, 0x0222, 0x0000, 0x0223, 0x0000, 0x0224, 0x0000, 0x0225, 0x0000, 0x0226, 0x0000,
    0x0227, 0x0000, 0x0228, 0x0000, 0x0230, 0x0000, 0x0231, 0x0000, 0x0232, 0x0000, 0x0233, 0x0000,
    0x0234, 0x0000, 0x0235, 0x0000, 0x0236, 0x0000, 0x0237, 0x0000, 0x0238, 0x0000, 0x0239, 0x0000,
    0x023A, 0x0000, 0x023B, 0x0000, 0x023C, 0x0000, 0x023D, 0x0000, 0x023E, 0x0000, 0x023F, 0x0000,
    0x0240, 0x0000, 0x0241, 0x0000, 0x0242, 0x0000, 0x0244, 0x0000, 0x0245, 0x0000, 0x0246, 0x0000,
    0x0247, 0x0000, 0x0248, 0x0000, 0x0249, 0x0000, 0x024A, 0x0000, 0x024B, 0x0000, 0x024C, 0x0000,
    0x024D, 0x0000, 0x024E, 0x0000, 0x024F, 0x0000, 0x0250, 0x0000, 0x0251, 0x0000, 0x0252, 0x0000,
    0x0253, 0x0000, 0x0254, 0x0000, 0x0255, 0x0000, 0x0256, 0x0000, 0x0258, 0x0000, 0x0259, 0x0000,
    0x025A, 0x0000, 0x025B, 0x0000, 0x025C, 0x0000, 0x025D, 0x0000, 0x025E, 0x0000, 0x025F, 0x0000,
    0x0260, 0x0000, 0x0261, 0x0000, 0x0262, 0x0000, 0x0263, 0x0000, 0x0264, 0x0000, 0x0265, 0x0000,
    0x0266, 0x0000, 0x0267, 0x0000, 0x026C, 0x0000, 0x026D, 0x0000, 0x026E, 0x0000, 0x026F, 0x0000,
    0x0270, 0x0000, 0x0271, 0x0000, 0x0272, 0x0000, 0x0273, 0x0000, 0x0274, 0x0000, 0x027B, 0x0000,
    0x027C, 0x0000, 0x027D, 0x0000, 0x027E, 0x0000, 0x027F, 0x0000, 0x0280, 0x0000, 0x0281, 0x0000,
    0x0282, 0x0000, 0x0283, 0x0000, 0x0288, 0x0000, 0x028A, 0x0000, 0x028B, 0x0000, 0x028C, 0x0000,
    0x028D, 0x0000, 0x028E, 0x0000, 0x028F, 0x0000, 0x0290, 0x0000, 0x0291, 0x0000, 0x0292, 0x0000,
    0x0293, 0x0000, 0x0294, 0x0000, 0x0295, 0x0000, 0x0296, 0x0000, 0x0299, 0x0000, 0x029A, 0x0000,
    0x029B, 0x0000, 0x029C, 0x0000, 0x029D, 0x0000, 0x029E, 0x0000, 0x029F, 0x0000, 0x02A3, 0x0000,
    0x02A4, 0x0000, 0x02A5, 0x0000, 0x02A6, 0x0000, 0x02A7, 0x0000, 0x02A8, 0x0000, 0x02A9, 0x0000,
    0x02AA, 0x0000, 0x02AB, 0x0000, 0x02AC, 0x0000, 0x02AD, 0x0000, 0x02AE, 0x0000, 0x02AF, 0x0000,
    0x02B0, 0x0000, 0x02B1, 0x0000, 0x02B2, 0x0000, 0x02B3, 0x0000, 0x02B4, 0x0000, 0x02B5, 0x0000,
    0x02B6, 0x0000, 0x02B7, 0x0000, 0x02B8, 0x0000, 0x02B9, 0x0000, 0x02BA, 0x0000, 0x02BB, 0x0000,
    0x02BC, 0x0000, 0x02BD, 0x0000, 0x02BE, 0x0000, 0x02BF, 0x0000, 0x02C0, 0x0000, 0x02C1, 0x0000,
    0x02C2, 0x0000, 0x02C3, 0x0000, 0x02C4, 0x0000, 0x02C5, 0x0000, 0x02C6, 0x0000, 0x02C7, 0x0000,
    0x02C8, 0x0000, 0x02C9, 0x0000, 0x02CA, 0x0000, 0x02CB, 0x0000, 0x02CC, 0x0000, 0x02CD, 0x0000,
    0x02CE, 0x0000, 0x02CF, 0x0000, 0x02D0, 0x0000, 0x02D1, 0x0000, 0x02EE, 0x0000, 0x02EF, 0x0000,
    0x02F0, 0x0000, 0x02F1, 0x0000, 0x02F2, 0x0000, 0x02F3, 0x0000, 0x02F4, 0x0000, 0x02F5, 0x0000,
    0x02F8, 0x0000, 0x02F9, 0x0000, 0x02FA, 0x0000, 0x02FB, 0x0000, 0x02FC, 0x0000, 0x02FD, 0x0000,
    0x02FE, 0x0000, 0x02FF, 0x0000, 0x0300, 0x0000, 0x0301, 0x0000, 0x0302, 0x0000, 0x0303, 0x0000,
    0x0304, 0x0000, 0x0307, 0x0000, 0x0308, 0x0000, 0x0309, 0x0000, 0x030C, 0x0000, 0x030D, 0x0000,
    0x030E, 0x0000, 0x0311, 0x0000, 0x0312, 0x0000, 0x0313, 0x0000, 0x0314, 0x0000, 0x0315, 0x0000,
    0x0316, 0x0000, 0x0317, 0x0000, 0x0318, 0x0000, 0x0319, 0x0000, 0x0000, 0x0000,
};
// clang-format on

int scenario_wait_char(void)
{
    if (g_scenario_char_timer[0] >= 2) {
        g_scenario_char_timer[0]--;
        return 1;
    }

    return 0;
}

short *scenario_put_ctrl_code(int window, short *text)
{
    switch (*text) {
        case SCENARIO_CTRL_NEW_LINE:
            window_new_line(window);
            text++;
            break;

        case SCENARIO_CTRL_PAGE:
            scenario_start_page_wait();
            text++;
            break;

        case SCENARIO_CTRL_BUTTON:
            g_scenario_state[0] = SCENARIO_BUTTON;
            text++;
            break;

        case SCENARIO_CTRL_CLEAR:
            window_clear_text(g_scenario_window_id);
            text++;
            break;

        case SCENARIO_CTRL_OPEN:
            scenario_open_window();
            text++;
            break;

        case SCENARIO_CTRL_CLOSE:
            scenario_close_window();
            text++;
            break;

        case SCENARIO_CTRL_WHITE:
            window_set_pal(g_scenario_window_id, 0);
            text++;
            break;

        case SCENARIO_CTRL_YELLOW:
            window_set_pal(g_scenario_window_id, 2);
            text++;
            break;

        case SCENARIO_CTRL_RED:
            window_set_pal(g_scenario_window_id, 4);
            text++;
            break;

        case SCENARIO_CTRL_BLUE:
            window_set_pal(g_scenario_window_id, 6);
            text++;
            break;

        case SCENARIO_CTRL_GREEN:
            window_set_pal(g_scenario_window_id, 8);
            text++;
            break;

        case SCENARIO_CTRL_WHITE_2:
            window_set_pal(g_scenario_window_id, 0);
            text++;
            break;

        case SCENARIO_CTRL_BLINK:
            window_enable_blink(g_scenario_window_id);
            text++;
            break;

        case SCENARIO_CTRL_BLINK_END:
            window_disable_blink(g_scenario_window_id);
            text++;
            break;

        case SCENARIO_CTRL_NARROW:
#if defined(JAPAN_0) || defined(JAPAN_1)
            window_set_char_advance(g_scenario_window_id, 7);
#else
            window_set_char_advance(g_scenario_window_id, 9);
#endif

            text++;
            break;

        case SCENARIO_CTRL_WIDE:
#if defined(JAPAN_0) || defined(JAPAN_1)
            window_set_char_advance(g_scenario_window_id, 13);
#else
            window_set_char_advance(g_scenario_window_id, 9);
#endif

            text++;
            break;

        case SCENARIO_CTRL_SPIN:
            window_enable_spin(g_scenario_window_id);
            window_set_spin(g_scenario_window_id, 3.0f);
            text++;
            break;

        case SCENARIO_CTRL_SPIN_END:
            window_disable_spin(g_scenario_window_id);
            text++;
            break;

        case SCENARIO_CTRL_ZOOM:
            window_set_char_scale(g_scenario_window_id, 2.0f);
            window_enable_char_scale(g_scenario_window_id);
            text++;
            break;

        case SCENARIO_CTRL_ZOOM_END:
            window_disable_char_scale(g_scenario_window_id);
            text++;
            break;

        default:
            text++;
            break;
    }

    return text;
}

void scenario_start_page_wait(void)
{
    Window *window = g_window_windows[g_scenario_window_id];
    ScenarioButton *btn = &g_scenario_button;

    btn->x = window->x + window->width - window->text_left - 14;
    btn->y = window->y + window->strip_height * window->strip_count - window->text_top - 12;
    btn->texture = g_scenario_button_tex;
    btn->blink_pattern = 0xFF00FF;
    g_scenario_state[0] = SCENARIO_PAGE;
}

void scenario_draw_button(void)
{
    gSPDisplayList(g_glistp++, g_scenario_sprite_dl);
    gDPLoadTextureBlock(g_glistp++, g_scenario_button_tex, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 16, 0,
                        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK,
                        G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPTextureRectangle(
        g_glistp++, g_scenario_button.x << 2, g_scenario_button.y << 2,
        (g_scenario_button.x + 15) << 2, (g_scenario_button.y + 15) << 2, G_TX_RENDERTILE,
        (SCENARIO_WORK(g_scenario_task)->button_blink & 1) * 16 << 5, 0, 4 << 10, 1 << 10);
}

void scenario_wait_page()
{
    g_scenario_button.blink_pattern =
        (g_scenario_button.blink_pattern >> 1) | (g_scenario_button.blink_pattern << 31);

    if ((g_sys->game_loops_count & 0xF) == 0) {
        SCENARIO_WORK(g_scenario_task)->button_blink++;
    }

    if (g_scenario_controller.btn_pressed & A_BUTTON) {
        g_scenario_state[0] = SCENARIO_TEXT;
    } else if (g_scenario_controller.btn_pressed & B_BUTTON) {
        if (g_scenario_no_cancel == 0) {
            g_scenario_state[0] = SCENARIO_RUN;

            if (g_scenario_cancel_script == 0) {
                scenario_cancel();
            } else {
                g_scenario_script_pos = scenario_to_pointer(g_scenario_cancel_script);
            }
        }
    }
}

void scenario_wait_btn()
{
    if (g_scenario_controller.btn_pressed & A_BUTTON) {
        g_scenario_state[0] = SCENARIO_TEXT;
    } else if (g_scenario_controller.btn_pressed & B_BUTTON) {
        if (g_scenario_no_cancel == 0) {
            g_scenario_state[0] = SCENARIO_RUN;

            if (g_scenario_cancel_script == 0) {
                scenario_cancel();
            } else {
                g_scenario_script_pos = scenario_to_pointer(g_scenario_cancel_script);
            }
        }
    }
}

void scenario_open_window()
{
    window_open(g_scenario_window_id, g_scenario_window_x, g_scenario_window_y,
                g_scenario_window_from_x, g_scenario_window_from_y, g_scenario_window_style,
                g_scenario_window_effect);
    g_scenario_state[0] = SCENARIO_WINDOW_OPEN;
    scenario_wait_window_open();
}

void scenario_close_window()
{
    window_close(g_scenario_window_id);
    g_scenario_state[0] = SCENARIO_WINDOW_CLOSE;
    scenario_wait_window_close();
}

void scenario_wait_window_open()
{
    if (window_get_motion(g_scenario_window_id) == 0) {
        g_scenario_state[0] = SCENARIO_TEXT;
    }
}

void scenario_wait_window_close(void)
{
    if (window_get_motion(g_scenario_window_id) == 0) {
        g_scenario_state[0] = SCENARIO_TEXT;
    }
}

void scenario_wait_frames(void)
{
    g_scenario_progress.wait_frames--;
    if (g_scenario_progress.wait_frames <= 0) {
        g_scenario_state[0] = SCENARIO_RUN;
        g_scenario_progress.wait_frames = 0;
    }
}

void scenario_cancel(void)
{
    g_scenario_progress.last_char = -1;
    window_clear_all();
    g_scenario_face_id = SCENARIO_FACE_NONE;
    scenario_stop();
    g_scenario_delay[0] = 3;
}

int *scenario_start_menu(int *pos)
{
    int count;
    Window *window;

    if (g_scenario_menu_exec != NULL) {
        tsk_create(g_scenario_menu_exec, 0);
    }

    window = g_window_windows[g_scenario_window_id];

    for (count = 0; *pos != SCENARIO_OP_MENU_END; count++) {
        pos++;
        g_scenario_choices[count].x = window->x + window->cursor_x + window->text_left;
        g_scenario_choices[count].y = window->y + window->cursor_y + window->text_top;
        g_scenario_choices[count].prev = &g_scenario_choices[count - 1];
        g_scenario_choices[count].next = &g_scenario_choices[count + 1];

        scenario_put_text(g_scenario_window_id, (short *)scenario_to_pointer(*pos));
        pos++;
        g_scenario_choices[count].script = pos;
        pos += 2;
    }

    g_scenario_choices[0].prev = NULL;
    g_scenario_choices[count - 1].next = NULL;
    scenario_select_choice(g_scenario_choices);
    g_scenario_state[0] = SCENARIO_MENU;

    return pos;
}

void scenario_run_menu(void)
{
    int result = scenario_update_menu(g_scenario_choices);

    if (result == 1) {
        g_scenario_script_pos = g_scenario_cur_choice->script;
        g_scenario_state[0] = SCENARIO_RUN;
        g_scenario_menu_exec = NULL;
    } else if (result == -1) {
        g_scenario_state[0] = SCENARIO_RUN;
        g_scenario_menu_exec = NULL;
    }
}

int scenario_update_menu(ChoiceEntry *item)
{
    if (!(g_sys->game_loops_count & 1)) {
        SCENARIO_WORK(g_scenario_task)->cursor_blink += 2;
    }

    if (g_scenario_progress.choice_state == 0) {
        scenario_select_choice(item);
        return 0;
    }

    if (g_scenario_progress.choice_state == 1) {
        switch (scenario_move_cursor(g_scenario_cur_choice)) {
            case -1:
                g_scenario_cur_choice = g_scenario_cur_choice->prev;
                SdSet(0x2B1);
                break;
            case 1:
                g_scenario_cur_choice = g_scenario_cur_choice->next;
                SdSet(0x2B1);
                break;
        }

        if (g_scenario_controller.btn_pressed & A_BUTTON) {
            g_scenario_progress.choice_state = 0;

            if ((*flag_test)(SAVE_FLAG_SILENT_CHOICE) == 0) {
                SdSet(0x2B0);
            }

            return 1;
        }

        if ((g_scenario_controller.btn_pressed & B_BUTTON) && g_scenario_no_cancel == 0) {
            g_scenario_script_pos++;
            g_scenario_progress.choice_state = 0;
            g_scenario_menu_exec = NULL;
            return -1;
        }
    }

    return 0;
}

void scenario_select_choice(ChoiceEntry *item)
{
    g_scenario_cur_choice = item;
    g_scenario_progress.choice_state = 1;
    g_scenario_progress.held_frames = 0;
    g_scenario_progress.held_dir = 0;
}

void scenario_nop(void) {}

int scenario_read_stick(void)
{
    int dir = 0;
    int ret;

    if (g_scenario_controller.stick_raw_y > 40 || g_scenario_controller.stick_raw_x < -40
        || (g_scenario_controller.btn_pressed & (U_JPAD | L_JPAD))) {
        dir = U_JPAD;
    } else if (g_scenario_controller.stick_raw_y < -40 || g_scenario_controller.stick_raw_x > 40
               || (g_scenario_controller.btn_pressed & (D_JPAD | R_JPAD))) {
        dir = D_JPAD;
    }

    ret = dir;

    if (dir == g_scenario_progress.held_dir) {
        g_scenario_progress.held_dir = dir;

        if (g_scenario_progress.held_frames >= 10) {
            g_scenario_progress.held_frames = 0;
        } else {
            g_scenario_progress.held_frames++;
            ret = 0;
        }
    } else {
        g_scenario_progress.held_dir = dir;
        g_scenario_progress.held_frames = 0;
    }

    return ret;
}

int scenario_move_cursor(ChoiceEntry *item)
{
    unsigned short dir = scenario_read_stick();

    if (dir & U_JPAD) {
        if (item->prev != NULL) {
            return -1;
        }
    } else if (dir & D_JPAD) {
        if (item->next != NULL) {
            return 1;
        }
    }

    return 0;
}

void scenario_put_text(int window, short *text)
{
    for (;;) {
        if (*text >= 0) {
            window_add_char(window, *text);
            text++;
        } else {
            if (*text == -1) {
                break;
            }

            text = scenario_put_ctrl_code(window, text);
        }
    }
}

void scenario_nop_2(void) {}

void scenario_draw_cursor(int x, int y)
{
    gSPDisplayList(g_glistp++, g_scenario_sprite_dl);
    gDPLoadTextureBlock(g_glistp++, g_scenario_cursor_tex, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 64, 0,
                        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK,
                        G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

#if !defined(JAPAN_0) && !defined(JAPAN_1)
    y -= 2;
#endif

    {
        Gfx *rect = g_glistp++;

        rect->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL((x + 15) << 2, 12, 12)
                       | _SHIFTL((y + 15) << 2, 0, 12);
        rect->words.w1 =
            _SHIFTL(G_TX_RENDERTILE, 24, 3) | _SHIFTL(x << 2, 12, 12) | _SHIFTL(y << 2, 0, 12);
        gImmp1(g_glistp++, G_RDPHALF_1,
               _SHIFTL((SCENARIO_WORK(g_scenario_task)->cursor_blink & 3) * 16 << 5, 0, 16)
                   | _SHIFTL((SCENARIO_WORK(g_scenario_task)->cursor_blink & 4) * 4 << 5, 16, 16));
        gImmp1(g_glistp++, G_RDPHALF_2, _SHIFTL(4 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16));
    }
}

void scenario_draw_face(void)
{
    Window *window;
    int x;
    int y;

    if (scenario_get_face_addr(g_scenario_face_id, 0) == 0) {
        return;
    }

    window = g_window_windows[0];
    if (window != NULL && window->active != 0 && window->state == WINDOW_OPEN) {
        gSPDisplayList(g_glistp++, g_scenario_sprite_dl);
        gDPSetTextureLUT(g_glistp++, G_TT_NONE);
        gDPLoadTextureBlock(g_glistp++, scenario_get_face_addr(g_scenario_face_id, 0),
                            G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_MIRROR | G_TX_WRAP,
                            G_TX_MIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);

        x = g_scenario_window_x + 15;
        y = g_scenario_window_y + 30;
        gSPTextureRectangle(g_glistp++, x << 2, y << 2, (x + 31) << 2, (y + 31) << 2,
                            G_TX_RENDERTILE, (g_scenario_face_id & 1) ? 32 << 5 : 0, 32 << 5,
                            4 << 10, 1 << 10);
    }
}

void scenario_draw(void)
{
    if (g_scenario_state[0] == SCENARIO_MENU && g_scenario_progress.choice_state == 1) {
        scenario_draw_cursor(g_scenario_cur_choice->x, g_scenario_cur_choice->y);
    }
    if (g_scenario_state[0] == SCENARIO_PAGE) {
        scenario_draw_button();
    }
    if (g_scenario_face_id != SCENARIO_FACE_NONE) {
        scenario_draw_face();
    }
}

unsigned int scenario_get_face_addr(int face, int unused)
{
    short file;
    unsigned int addr;

    if (face == SCENARIO_FACE_NONE) {
        return 0;
    }

    file = g_scenario_face_file_ids[face / 2];
    if (wave_uty_get_addr(file) == -1) {
        PRINTF(("****顔ウェーブ未展開 (%d)。展開登録せよ*******\n", file));
        PRINTF(("次の行のコマンドを入力してください\n"));
        PRINTF(("echo \"%d %%ene_wave sc_face_%s\" | mail usr01630\n", file,
                g_scenario_face_names[face / 2]));
        wave_uty_load(file);
    }

    addr = wave_uty_get_addr(file);
    if (addr == -1) {
        return 0;
    }
    if (face / 2 < 4) {
        addr += face * 0x800 / 2;
    }

    return addr;
}

int scenario_get_choice_id(void)
{
    int i;
    ChoiceEntry *choice;
    ChoiceEntry *selected;

    if (g_scenario_state[0] != SCENARIO_MENU) {
        return -1;
    }

    for (i = 0, choice = g_scenario_choices; i < 10; i++, choice++) {
        selected = g_scenario_cur_choice;
        if (selected == choice) {
            break;
        }
    }

    return i;
}

void scenario_start_wait(Task *task, Obj *obj)
{
    g_ene_mgr.flags |= ENE_MGR_STOPPED;
    tsk_chg(scenario_wait_end);
}

void scenario_wait_end(Task *task, Obj *obj)
{
    if (g_scenario_script_pos == NULL) {
        g_ene_mgr.flags &= ~ENE_MGR_STOPPED;
        tsk_chg(task->Enext_exec);
    }
}

int scenario_is_running(void)
{
    return (g_scenario_script_pos == NULL) ? 0 : 1;
}

short scenario_get_last_char(int style)
{
    return (style == (g_scenario_window_style & ~1)) ? g_scenario_progress.last_char : -1;
}

void sc_wave_call(void)
{
    g_scenario_return_pos = (int)g_scenario_script_pos;
    g_scenario_return_file_id = g_scenario_file_id;
    g_scenario_file_id = g_scenario_arg_2;
    PRINTF(("wavecall: %d\n", g_scenario_file_id));
    g_scenario_progress.file_addr = wave_uty_get_addr(g_scenario_file_id);
    g_scenario_seg_id = rom_file_get_segment(g_scenario_file_id);
    g_scenario_addr_offset = scGetAddress(g_scenario_arg_1, g_scenario_file_id) - g_scenario_arg_1;
    g_scenario_script_pos = scenario_to_pointer(g_scenario_arg_1);
}

void sc_wave_return(void)
{
    g_scenario_file_id = g_scenario_return_file_id;
    g_scenario_progress.file_addr = wave_uty_get_addr(g_scenario_file_id);
    g_scenario_seg_id = rom_file_get_segment(g_scenario_file_id);
    g_scenario_addr_offset =
        scGetAddress(g_scenario_return_pos, g_scenario_file_id) - g_scenario_return_pos;
    g_scenario_script_pos = scenario_to_pointer(g_scenario_return_pos);
}

void sc_task_create(void)
{
    g_scenario_result = (int)tsk_create((TaskFunc)g_scenario_arg_1, 0);
}

void sc_ene_create(void)
{
    Task *task;

    task = tsk_create_model_file_from(g_ene_mgr.main_task, (TaskFunc)g_scenario_arg_1, 0,
                                      g_gfx_data_lit_tex_edge_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f,
                                      0.1f, 0.1f, 0, 0, 0);

    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    g_scenario_result = (int)task;
    tsk_chg_after_for(task, ene_util_after);
    tsk_chg_before_for(task, ene_util_before);
}

void sc_task_kill(void)
{
    tsk_kill_with_children((Task *)g_scenario_arg_1);
}

void sc_wait(void)
{
    g_scenario_progress.wait_frames = g_scenario_arg_1;
    g_scenario_state[0] = SCENARIO_WAIT;
}

void sc_number_put(void)
{
    static unsigned char number_ascii[24];
    static unsigned char *number_end;
    static short number_text[24];
    static short *number_text_end;

    sprintf((char *)number_ascii, "%d", g_scenario_arg_1);
    number_end = number_ascii;
    number_text_end = number_text;

    while (*number_end != '\0') {
        *number_text_end++ = *number_end++ - '0';
    }

    *number_text_end = -1;
    scenario_put_text(g_scenario_window_id, number_text);
}

void sc_add(void)
{
    g_scenario_result = g_scenario_arg_1 + g_scenario_arg_2;
}

void sc_sub(void)
{
    g_scenario_result = g_scenario_arg_1 - g_scenario_arg_2;
}

void sc_jump(void)
{
    scrunPrepare(*g_scenario_script_pos, g_scenario_file_id);
}

void sc_chr_get_1p(void)
{
    if (g_pl_tasks[1] != NULL) {
        g_scenario_result = g_pl_tasks[1]->Pcharacter;
    } else {
        g_scenario_result = -1;
    }
}

void sc_chr_get_2p(void)
{
    if (g_pl_tasks[2] != NULL) {
        g_scenario_result = g_pl_tasks[2]->Pcharacter;
    } else {
        g_scenario_result = -1;
    }
}

void scenario_set_wait_frames(int frames)
{
    g_scenario_progress.wait_frames = frames;
}

void sc_sd_play(void)
{
    SdSet2(g_scenario_arg_1);
}

void sc_sd_play_pan(void)
{
    SdSetPosVol(g_scenario_arg_1, g_scenario_arg_2, g_scenario_arg_3);
}

void sc_sd_stop(void)
{
    SdSet(g_scenario_arg_1 + SD_SE_FADE_OUT);
}

void sc_vib_set(void)
{
    vpak_set_duration(0, g_scenario_arg_1);
}

void sc_vib_start(void)
{
    vpak_action(0, VPAK_START, g_scenario_arg_1);
}

void sc_vib_stop(void)
{
    vpak_action(0, VPAK_STOP, 0);
}

void sc_wave_decode(void)
{
    PRINTF(("sc_wave_decode: この関数は近いうちに消えます\n"));
}
