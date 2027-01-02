#ifndef SYS_SYS_H
#define SYS_SYS_H

#include "common.h"
#include "task.h"
#include "enemy/ene_main.h"
#include "enemy/ene_spawn.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/wave_queue.h"
#include "sys/joypad.h"
#include "sys/obj.h"
#include "sys/save.h"
#include "sys/string.h"

#define SPRITE_MAX 24
#define SOLID_MAX  192
#define MOJI_MAX   2
#define GBG_MAX    2
#define LAYER_MAX  12

typedef struct CamArea {
    /* 0x00 */ unsigned short type;
    /* 0x02 */ unsigned char pad_2;
    /* 0x03 */ unsigned char pad_3;
    /* 0x04 */ int max_x;
    /* 0x08 */ int min_x;
    /* 0x0C */ int max_y;
    /* 0x10 */ int min_y;
    /* 0x14 */ int max_z;
    /* 0x18 */ int min_z;
    /* 0x1C */ int rail_x;
    /* 0x20 */ int rail_y;
    /* 0x24 */ int rail_z;
} CamArea;  // size = 0x28

typedef struct StageEntry {
    /* 0x00 */ unsigned short cam_yaw_step;
    /* 0x02 */ short x;
    /* 0x04 */ short y;
    /* 0x06 */ short z;
    /* 0x08 */ unsigned short direction;
} StageEntry;  // size = 0xA

typedef struct SavedStageEntry {
    /* 0x00 */ unsigned short cam_yaw_step;
    /* 0x02 */ short x;
    /* 0x04 */ short y;
    /* 0x06 */ short z;
    /* 0x08 */ short direction;
} SavedStageEntry;  // size = 0xA

typedef struct Dynamic {
    /* 0x00000 */ Gfx display_lists[10640];
    /* 0x14C80 */ Mtx matrices[540];
    /* 0x1D380 */ Vp viewports[4];
    /* 0x1D3C0 */ Lights7 lights[5];
    /* 0x1D618 */ LookAt look_ats[4];
    /* 0x1D698 */ Hilite hilites[4];
} Dynamic;  // size = 0x1D6D8

typedef struct Sys {
    /* 0x00000 */ Dynamic graphics_buf[2];
    /* 0x3ADB0 */ short cur_frame_buf;
    /* 0x3ADB2 */ short cur_graphics_pool;
    /* 0x3ADB4 */ short wave_uty_working_graphics_pool;
    /* 0x3ADB6 */ short disable_graphics_tasks;
    /* 0x3ADB8 */ unsigned short frames_elapsed;
    /* 0x3ADBA */ unsigned short fill_color_red;
    /* 0x3ADBC */ unsigned short fill_color_green;
    /* 0x3ADBE */ unsigned short fill_color_blue;
    /* 0x3ADC0 */ unsigned short fill_color_alpha;
    /* 0x3ADC2 */ unsigned short frame_buf_bits_per_pixel;
    /* 0x3ADC4 */ short clear_depth_buf;
    /* 0x3ADC6 */ unsigned char unk_3adc6[2];
    /* 0x3ADC8 */ short dont_process_draw_lists;
    /* 0x3ADCA */ unsigned char retraces_per_game_step;
    /* 0x3ADCB */ unsigned char unk_3adcb;
    /* 0x3ADCC */ unsigned short retrace_count;
    /* 0x3ADCE */ unsigned short game_loops_count;
    /* 0x3ADD0 */ unsigned short demo_frame_count;
    /* 0x3ADD2 */ unsigned short mode_frame_count;
    /* 0x3ADD4 */ unsigned char stepw;
    /* 0x3ADD5 */ unsigned char stepw_end;
    /* 0x3ADD6 */ unsigned char step_sub;
    /* 0x3ADD7 */ unsigned char step_sub_end;
    /* 0x3ADD8 */ unsigned char step_sub2;
    /* 0x3ADD9 */ unsigned char step_sub2_end;
    /* 0x3ADDA */ unsigned char demo_state;
    /* 0x3ADDB */ unsigned char unk_3addb;
    /* 0x3ADDC */ unsigned char unk_3addc;
    /* 0x3ADDD */ unsigned char unk_3addd;
    /* 0x3ADDE */ unsigned char mode;
    /* 0x3ADDF */ unsigned char mode_end;
    /* 0x3ADE0 */ unsigned char pause_state;
    /* 0x3ADE1 */ unsigned char pause_close_state;
    /* 0x3ADE2 */ unsigned char title_menu_choice;
    /* 0x3ADE3 */ unsigned char unk_3ade3;
    /* 0x3ADE4 */ unsigned char stage_group;
    /* 0x3ADE5 */ unsigned char sound_mode;
    /* 0x3ADE6 */ unsigned short area;
    /* 0x3ADE8 */ unsigned int SIRO_NO;
    /* 0x3ADEC */ unsigned short floor;
    /* 0x3ADEE */ unsigned short room;
    /* 0x3ADF0 */ unsigned short floor_split;
    /* 0x3ADF2 */ unsigned short stage_no;
    /* 0x3ADF4 */ unsigned short stage_nai_no;
    /* 0x3ADF6 */ unsigned char table_stage_group;
    /* 0x3ADF7 */ unsigned char unk_3adf7;
    /* 0x3ADF8 */ unsigned short table_stage_nai_no;
    /* 0x3ADFA */ unsigned char prev_stage_group;
    /* 0x3ADFB */ unsigned char unk_3adfb;
    /* 0x3ADFC */ unsigned short prev_stage_no;
    /* 0x3ADFE */ unsigned short prev_stage_nai_no;
    /* 0x3AE00 */ unsigned short exit_trigger;
    /* 0x3AE02 */ unsigned char stage_exit_sd_count;
    /* 0x3AE03 */ unsigned char unk_3ae03;
    /* 0x3AE04 */ unsigned int bgm;
    /* 0x3AE08 */ unsigned int prev_bgm;
    /* 0x3AE0C */ unsigned char enter_voice_pending;
    /* 0x3AE0D */ unsigned char sketch_view;
    /* 0x3AE0E */ unsigned char unk_3ae0e;
    /* 0x3AE0F */ unsigned char unk_3ae0f;
    /* 0x3AE10 */ unsigned char unk_3ae10;
    /* 0x3AE11 */ unsigned char unk_3ae11;
    /* 0x3AE12 */ unsigned char unk_3ae12;
    /* 0x3AE13 */ unsigned char unk_3ae13;
    /* 0x3AE14 */ unsigned short pak_status;
    /* 0x3AE16 */ unsigned short demo_mode;
    /* 0x3AE18 */ unsigned short demo_id;
    /* 0x3AE1A */ unsigned char unk_3ae1a;
    /* 0x3AE1B */ unsigned char unk_3ae1b;
    /* 0x3AE1C */ AnimeCamera *skybox_fallback_view;
    /* 0x3AE20 */ unsigned char pl_event_mode;
    /* 0x3AE21 */ unsigned char unk_3ae21;
    /* 0x3AE22 */ unsigned char event_input_locked;
    /* 0x3AE23 */ unsigned char pl_input_locked;
    /* 0x3AE24 */ unsigned short task_disabled_status;
    /* 0x3AE26 */ unsigned short paused;
    /* 0x3AE28 */ unsigned char culling_disabled;
    /* 0x3AE29 */ unsigned char stage_change_flags;
    /* 0x3AE2A */ unsigned char unk_3ae2a;
    /* 0x3AE2B */ unsigned char unk_3ae2b;
    /* 0x3AE2C */ unsigned int stage_change_cam_dist;
    /* 0x3AE30 */ unsigned short stage_change_cam_yaw_step;
    /* 0x3AE32 */ unsigned char unk_3ae32;
    /* 0x3AE33 */ unsigned char unk_3ae33;
    /* 0x3AE34 */ unsigned char unk_3ae34;
    /* 0x3AE35 */ unsigned char unk_3ae35;
    /* 0x3AE36 */ unsigned char unk_3ae36;
    /* 0x3AE37 */ unsigned char unk_3ae37;
    /* 0x3AE38 */ unsigned char no_enter_walk;
    /* 0x3AE39 */ unsigned char unk_3ae39;
    /* 0x3AE3A */ unsigned short demo_wave;
    /* 0x3AE3C */ int demo_offset;
    /* 0x3AE40 */ unsigned short cam_type;
    /* 0x3AE42 */ unsigned char unk_3ae42;
    /* 0x3AE43 */ unsigned char unk_3ae43;
    /* 0x3AE44 */ int cam_rail_x;
    /* 0x3AE48 */ int cam_rail_y;
    /* 0x3AE4C */ int cam_rail_z;
    /* 0x3AE50 */ CamArea cam_areas[10];
    /* 0x3AFE0 */ unsigned short next_stage_no;
    /* 0x3AFE2 */ StageEntry next_pos;
    /* 0x3AFEC */ SavedStageEntry cont_pos;
    /* 0x3AFF6 */ SavedStageEntry prev_pos;
    /* 0x3B000 */ int minimap_x;
    /* 0x3B004 */ int minimap_y;
    /* 0x3B008 */ unsigned int minimap_scale;
    /* 0x3B00C */ unsigned char unk_3b00c[4];
    /* 0x3B010 */ unsigned char stage_pl_idle_type;
    /* 0x3B011 */ unsigned char unk_3b011;
    /* 0x3B012 */ unsigned char unk_3b012;
    /* 0x3B013 */ unsigned char unk_3b013;
    /* 0x3B014 */ ObjSprite *fade;
    /* 0x3B018 */ ObjSprite *color_fade;
    /* 0x3B01C */ unsigned char unk_3b01c;
    /* 0x3B01D */ unsigned char wait_frames;
    /* 0x3B01E */ unsigned short stage_wave_base;
    /* 0x3B020 */ short stage_wave_end;
    /* 0x3B022 */ unsigned short stage_wave_list[6];
    /* 0x3B02E */ unsigned char temp_wave_slot;
    /* 0x3B02F */ unsigned char unk_3b02f;
    /* 0x3B030 */ unsigned int temp_wave_slot_addr;
    /* 0x3B034 */ unsigned int pause_wave_clobber_end;
    /* 0x3B038 */ unsigned char pause_wave_reload_idx;
    /* 0x3B039 */ unsigned char unk_3b039;
    /* 0x3B03A */ unsigned char unk_3b03a;
    /* 0x3B03B */ unsigned char unk_3b03b;
    /* 0x3B03C */ void (*load_waves_function)(void);
    /* 0x3B040 */ unsigned int pak_save_slot;
    /* 0x3B044 */ unsigned char unk_3b044[4];
    /* 0x3B048 */ int stage_select_digit;
    /* 0x3B04C */ unsigned char unk_3b04c[4];
    /* 0x3B050 */ unsigned char unk_3b050[4];
    /* 0x3B054 */ unsigned int unk_3b054;
    /* 0x3B058 */ unsigned char unk_3b058[28];
    /* 0x3B074 */ unsigned char wave_reqs_count;
    /* 0x3B075 */ unsigned char unk_3b075;
    /* 0x3B076 */ unsigned char unk_3b076;
    /* 0x3B077 */ unsigned char unk_3b077;
    /* 0x3B078 */ Controller controller[5];
    /* 0x3B0F0 */ Controller pl_controller[4];
    /* 0x3B150 */ Controller controller_copy;
    /* 0x3B168 */ TextLabel text_label[80];
    /* 0x3B668 */ ObjMoji mojis[MOJI_MAX];
    /* 0x3BB08 */ unsigned char unknown_data[524288];
    /* 0xBBB08 */ ObjGbg backgrounds[GBG_MAX];
    /* 0xBBB90 */ ObjSolid solids[SOLID_MAX];
    /* 0xC2D90 */ unsigned short common_wave_no;
    /* 0xC2D92 */ unsigned char unk_c2d92;
    /* 0xC2D93 */ unsigned char unk_c2d93;
    /* 0xC2D94 */ ObjSprite sprites[SPRITE_MAX];
    /* 0xC3394 */ ObjLayer layers[LAYER_MAX];
    /* 0xC5D04 */ unsigned char stop_processing_draw_lists;
    /* 0xC5D05 */ unsigned char unk_c5d05;
    /* 0xC5D06 */ short sprite_color_r;
    /* 0xC5D08 */ short sprite_color_g;
    /* 0xC5D0A */ short sprite_color_b;
    /* 0xC5D0C */ short sprite_color_a;
    /* 0xC5D0E */ unsigned char unk_c5d0e;
    /* 0xC5D0F */ unsigned char unk_c5d0f;
    /* 0xC5D10 */ ObjSpriteFlags sprite_override_flags;

    /* 0xC5D14 */ unsigned char unk_c5d14[4];
    /* 0xC5D18 */ unsigned short tlut_buf[256];
    /* 0xC5F18 */ unsigned short pal_slot_refs[16];
    /* 0xC5F38 */ unsigned short *pal_slot_srcs[16];
    /* 0xC5F78 */ void *sprite_tex_table;
    /* 0xC5F7C */ unsigned int unk_c5f7c;
    /* 0xC5F80 */ WaveReq *wave_reqs_table[8];
    /* 0xC5FA0 */ unsigned char decode_buf[8192];
    /* 0xC7FA0 */ unsigned char wave_load_state;
    /* 0xC7FA1 */ unsigned char unk_c7fa1;
    /* 0xC7FA2 */ unsigned char unk_c7fa2;
    /* 0xC7FA3 */ unsigned char unk_c7fa3;
    /* 0xC7FA4 */ AmemBlock memory_blocks[1920];
    /* 0xCF7A4 */ unsigned char unk_cf7a4[12];
    /* 0xCF7B0 */ int *default_pal;
    /* 0xCF7B4 */ unsigned char unk_cf7b4[88];
    /* 0xCF80C */ unsigned int tlb_physical_addresses[32];
    /* 0xCF88C */ unsigned char pl_exists;
    /* 0xCF88D */ unsigned char pl_dead;
    /* 0xCF88E */ unsigned short minimap_yaw;
    /* 0xCF890 */ short kill_plane_y;
    /* 0xCF892 */ unsigned char unk_cf892;
    /* 0xCF893 */ unsigned char unk_cf893;
    /* 0xCF894 */ ObjSolid *stage_exit_pl;
    /* 0xCF898 */ unsigned char trigger_id;
    /* 0xCF899 */ unsigned char unk_cf899;
    /* 0xCF89A */ unsigned char unk_cf89a;
    /* 0xCF89B */ unsigned char unk_cf89b;
    /* 0xCF89C */ Task *pl_attach_task;
    /* 0xCF8A0 */ unsigned char used_stage_select;
    /* 0xCF8A1 */ unsigned char pause_show_map;
    /* 0xCF8A2 */ unsigned char pause_disabled;
    /* 0xCF8A3 */ unsigned char unk_cf8a3;
    /* 0xCF8A4 */ int agame_clr_fg;
    /* 0xCF8A8 */ int song_flag_1;
    /* 0xCF8AC */ int song_flag_2;
    /* 0xCF8B0 */ unsigned int started_mermaid_or_faint;
    /* 0xCF8B4 */ unsigned char minimap_open;
    /* 0xCF8B5 */ unsigned char unk_cf8b5;
    /* 0xCF8B6 */ unsigned char unk_cf8b6;
    /* 0xCF8B7 */ unsigned char unk_cf8b7;
    /* 0xCF8B8 */ Task *menu_tasks[8];
    /* 0xCF8D8 */ void *pl_mgr_task;
    /* 0xCF8DC */ void *dummy_task;
    /* 0xCF8E0 */ Task *enemy_main_task;
    /* 0xCF8E4 */ void *skybox_mgr_task;
    /* 0xCF8E8 */ Task *stage_lighting_task;
    /* 0xCF8EC */ Task *script_task;
    /* 0xCF8F0 */ Task *gauge_task;
    /* 0xCF8F4 */ void *stage_graphics_task;
    /* 0xCF8F8 */ ObjSolid *stage_solid;
    /* 0xCF8FC */ ObjSolid *stage_add_solid;
    /* 0xCF900 */ unsigned int unk_cf900;
    /* 0xCF904 */ unsigned int unk_cf904;
} Sys;  // size = 0xCF908

void sys_init(void);
void sys_clear_mem(unsigned char *dst, int size);
void sys_copy_mem(unsigned char *src, unsigned char *dst, int size);

extern Sys g_sys_real;
extern Sys *g_sys;
extern Gfx *g_glistp;
extern char g_rom_busy;
extern SaveStats g_stats;
extern SaveFile g_save;
extern SaveFile g_save_backup;
extern unsigned char g_pak_header[0x18];
extern EneMgr g_ene_mgr;
extern EneSpawn *g_ene_spawn;
extern unsigned char g_ene_event_done[8];
extern EneDef *g_ene_def;
extern int g_scenario_status;
extern unsigned long long g_rsp_yield_data[];
extern unsigned long long g_rsp_output[];

#endif  // SYS_SYS_H
