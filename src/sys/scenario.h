#ifndef SYS_SCENARIO_H
#define SYS_SCENARIO_H

#include "common.h"
#include "scenario_ids.h"
#include "task.h"
#include "sys/joypad.h"

#define SCENARIO_OP_EQ          0x8002
#define SCENARIO_OP_NE          0x8003
#define SCENARIO_OP_LET         0x8004
#define SCENARIO_OP_IF          0x8006
#define SCENARIO_OP_END         0x8008
#define SCENARIO_OP_SET         0x8009
#define SCENARIO_OP_JUMP        0x800A
#define SCENARIO_OP_CALL        0x800B
#define SCENARIO_OP_LT          0x800C
#define SCENARIO_OP_GT          0x800D
#define SCENARIO_OP_LE          0x800E
#define SCENARIO_OP_GE          0x800F
#define SCENARIO_OP_TEXT        0x8010
#define SCENARIO_OP_MENU        0x8011
#define SCENARIO_OP_MENU_END    0x8012
#define SCENARIO_OP_ADD         0x8013
#define SCENARIO_OP_SUB         0x8014
#define SCENARIO_OP_COPY        0x8015
#define SCENARIO_OP_SET_PRINT   0x8016
#define SCENARIO_OP_SET_PRINT2  0x8017
#define SCENARIO_OP_FLAG_SET    0x8020
#define SCENARIO_OP_FLAG_CLEAR  0x8021
#define SCENARIO_OP_FLAG_JUMP   0x8022
#define SCENARIO_OP_EQ_VAR      0x8030
#define SCENARIO_OP_NE_VAR      0x8031
#define SCENARIO_OP_LT_VAR      0x8032
#define SCENARIO_OP_GT_VAR      0x8033
#define SCENARIO_OP_LE_VAR      0x8034
#define SCENARIO_OP_GE_VAR      0x8035
#define SCENARIO_FACE_NONE      0x100

#define SCENARIO_CTRL_WHITE     (-0x20)
#define SCENARIO_CTRL_YELLOW    (-0x21)
#define SCENARIO_CTRL_RED       (-0x22)
#define SCENARIO_CTRL_BLUE      (-0x23)
#define SCENARIO_CTRL_GREEN     (-0x24)
#define SCENARIO_CTRL_WHITE_2   (-0x25)
#define SCENARIO_CTRL_BLINK     (-0x32)
#define SCENARIO_CTRL_BLINK_END (-0x33)
#define SCENARIO_CTRL_NARROW    (-0x34)
#define SCENARIO_CTRL_WIDE      (-0x35)
#define SCENARIO_CTRL_SPIN      (-0x36)
#define SCENARIO_CTRL_SPIN_END  (-0x37)
#define SCENARIO_CTRL_ZOOM      (-0x38)
#define SCENARIO_CTRL_ZOOM_END  (-0x39)
#define SCENARIO_CTRL_NEW_LINE  (-0x3C)
#define SCENARIO_CTRL_PAGE      (-0x3D)
#define SCENARIO_CTRL_BUTTON    (-0x3E)
#define SCENARIO_CTRL_CLEAR     (-0x3F)
#define SCENARIO_CTRL_OPEN      (-0x46)
#define SCENARIO_CTRL_CLOSE     (-0x47)

typedef struct ScenarioProgress {
    /* 0x00 */ short *text;
    /* 0x04 */ unsigned short held_dir;
    /* 0x06 */ unsigned short held_frames;
    /* 0x08 */ short last_char;
    /* 0x0A */ unsigned short hurry;
    /* 0x0C */ int choice_state;
    /* 0x10 */ int wait_frames;
    /* 0x14 */ unsigned int file_addr;
} ScenarioProgress;  // size = 0x18

typedef struct ScenarioButton {
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ unsigned short *texture;
    /* 0x0C */ unsigned int blink_pattern;
} ScenarioButton;  // size = 0x10

typedef struct ChoiceEntry {
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ struct ChoiceEntry *prev;
    /* 0x0C */ struct ChoiceEntry *next;
    /* 0x10 */ int *script;
} ChoiceEntry;  // size = 0x14

typedef struct ScenarioWork {
    /* 0x00 */ unsigned char cursor_blink;
    /* 0x01 */ unsigned char button_blink;
} ScenarioWork;  // size = 0x2

#define SCENARIO_WORK(task) ((ScenarioWork *)(task)->work.words)

char *scenario_get_file_name(int id);
void scenario_task_main(Task *task, Obj *obj);
void scenario_task_init(Task *task, Obj *obj);
void scenario_create_task(void);
void scenario_kill_task(void);
void scenario_update_choosing(void);
void scenario_read_controller(void);
int scTalkStart(int index);
int scTalkStartPl(int index, int controller);
void scenario_stop(void);
void scenario_pause(void);
void scenario_resume(void);
int scrunPrepare(int script, int id);
int scrun(void);
int scenario_compare(int op, int a, int b);
int *scenario_let(int *pos);
void scenario_run_text(void);
int scGetAddress(int offset, int id);
int *scenario_to_pointer(int word);
short *scenario_put_char(int window, short *text);
int scenario_wait_char(void);
short *scenario_put_ctrl_code(int window, short *text);
void scenario_start_page_wait(void);
void scenario_draw_button(void);
void scenario_wait_page(void);
void scenario_wait_btn(void);
void scenario_open_window(void);
void scenario_close_window(void);
void scenario_wait_window_open(void);
void scenario_wait_window_close(void);
void scenario_wait_frames(void);
void scenario_cancel(void);
int *scenario_start_menu(int *pos);
void scenario_run_menu(void);
int scenario_update_menu(ChoiceEntry *item);
void scenario_select_choice(ChoiceEntry *item);
void scenario_nop(void);
int scenario_read_stick(void);
int scenario_move_cursor(ChoiceEntry *item);
void scenario_put_text(int window, short *text);
void scenario_nop_2(void);
void scenario_draw_cursor(int x, int y);
void scenario_draw_face(void);
void scenario_draw(void);
unsigned int scenario_get_face_addr(int face, int unused);
int scenario_get_choice_id(void);
void scenario_start_wait(Task *task, Obj *obj);
void scenario_wait_end(Task *task, Obj *obj);
int scenario_is_running(void);
short scenario_get_last_char(int style);
void sc_wave_call(void);
void sc_wave_return(void);
void sc_task_create(void);
void sc_ene_create(void);
void sc_task_kill(void);
void sc_wait(void);
void sc_number_put(void);
void sc_add(void);
void sc_sub(void);
void sc_jump(void);
void sc_chr_get_1p(void);
void sc_chr_get_2p(void);
void scenario_set_wait_frames(int frames);
void sc_sd_play(void);
void sc_sd_play_pan(void);
void sc_sd_stop(void);
void sc_vib_set(void);
void sc_vib_start(void);
void sc_vib_stop(void);
void sc_wave_decode(void);

extern Task *g_scenario_task;
extern unsigned int g_scenario_arg_1;
extern int g_scenario_arg_3;
extern int g_scenario_arg_4;
extern int g_scenario_result;
extern int g_scenario_no_cancel;
extern int g_scenario_char_wait;
extern int g_scenario_char_timer[2];
extern int g_scenario_chars_per_frame;
extern Controller g_scenario_controller;
extern int g_scenario_is_choosing;
extern int g_scenario_choice_id;
extern unsigned char g_scenario_delay[16];

#endif  // SYS_SCENARIO_H
