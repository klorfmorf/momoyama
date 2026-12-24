#ifndef ENEMY_ENE_MAIN_H
#define ENEMY_ENE_MAIN_H

#include "common.h"
#include "task.h"
#include "enemy/ene_spawn.h"

#define ENE_MGR_STOPPED 0x01

typedef struct EneGrid {
    /* 0x00 */ unsigned short cell_x, cell_y, cell_z;
    /* 0x08 */ float center_x, center_y, center_z;
    /* 0x14 */ unsigned short size_x, size_y, size_z;
} EneGrid;  // size = 0x1C

typedef struct EneMgr {
    /* 0x00 */ unsigned short frame;
    /* 0x04 */ float cell_x;
    /* 0x08 */ float cell_y;
    /* 0x0C */ float cell_z;
    /* 0x10 */ float center_x;
    /* 0x14 */ float center_y;
    /* 0x18 */ float center_z;
    /* 0x1C */ int size_x;
    /* 0x20 */ int size_y;
    /* 0x24 */ int size_z;
    /* 0x28 */ int unk_28;
    /* 0x2C */ EneSpawn *spawns;
    /* 0x30 */ char **spawn_source_text;
    /* 0x34 */ EneSpawn *file_spawns;
    /* 0x38 */ EneSpawn **cells;
    /* 0x3C */ struct EneGrid *grid_header;

    /* 0x40 */ unsigned short file_id;
    /* 0x44 */ int spawn_radius;
    /* 0x48 */ int rand_state;
    /* 0x4C */ unsigned int ground_hit;
    /* 0x50 */ float ground_normal[3];
    /* 0x5C */ float push[3];
    /* 0x68 */ float velocity[3];
    /* 0x74 */ float saved_x;
    /* 0x78 */ float saved_y;
    /* 0x7C */ float saved_z;
    /* 0x80 */ float saved_vel_x;
    /* 0x84 */ float saved_vel_y;
    /* 0x88 */ float saved_vel_z;
    /* 0x8C */ Task *main_task;
    /* 0x90 */ Task *col_root;
    /* 0x94 */ Task *breakable_root;
    /* 0x98 */ Task *water_root;
    /* 0x9C */ Task *target_root;
    /* 0xA0 */ Task *touch_root;
    /* 0xA4 */ Task *enemy_root;
    /* 0xA8 */ Task *ride_root;
    /* 0xAC */ Task *attack_root;

    /* 0xB0 */ int limits[5];
    /* 0xC4 */ unsigned int spawn_count;
    /* 0xC8 */ unsigned int last_spawn_count;
    /* 0xCC */ unsigned int spawn_limit;
    /* 0xD0 */ unsigned char category;
    /* 0xD1 */ unsigned char unk_d1[3];
    /* 0xD4 */ unsigned int flags;
    /* 0xD8 */ unsigned char next_id;
    /* 0xD9 */ unsigned char unk_d9[0x27];
    /* 0x100 */ unsigned char lift_lock;
    /* 0x101 */ unsigned char unk_101[3];
    /* 0x104 */ float unk_104;
    /* 0x108 */ unsigned char search_id;
    /* 0x109 */ unsigned char unk_109;
    /* 0x10A */ unsigned short unk_10a;
    /* 0x10C */ unsigned char unk_10c[12];
    /* 0x118 */ float ride_x;
    /* 0x11C */ float ride_y;
    /* 0x120 */ float ride_z;
    /* 0x124 */ unsigned short ride_rx;
    /* 0x126 */ unsigned short ride_ry;
    /* 0x128 */ unsigned short ride_rz;
    /* 0x12A */ unsigned char unk_12a[2];
    /* 0x12C */ Task *pl_task;
    /* 0x130 */ ObjSolid *player;
    /* 0x134 */ unsigned short col_hits;
    /* 0x136 */ unsigned short col_mask;
    /* 0x138 */ unsigned char dead_count;
    /* 0x139 */ unsigned char boss_hit_sd_wait;
    /* 0x13A */ unsigned char plate_hit_sd_alt;
    /* 0x13B */ unsigned char hannya_hit_sd_alt;
    /* 0x13C */ unsigned char unk_13c[4];
    /* 0x140 */ float boss_x;
    /* 0x144 */ float boss_y;
    /* 0x148 */ float boss_z;
    /* 0x14C */ unsigned short boss_ry;
    /* 0x14E */ unsigned short talk_angle;
    /* 0x150 */ unsigned int talk_model;
    /* 0x154 */ unsigned short talk_speed;
    /* 0x156 */ unsigned short talk_ani_fg;
    /* 0x158 */ struct OCS_W *rec_steps;
    /* 0x15C */ struct OCS_BUTTON_W *rec_inputs;

    /* 0x160 */ unsigned char unk_160[0x14];
    /* 0x174 */ ObjSolid *baron_start_floor;
    /* 0x178 */ float ctrl_x;
    /* 0x17C */ float ctrl_y;
    /* 0x180 */ float ctrl_z;

    /* 0x184 */ WorkBuf buf00;
    /* 0x188 */ WorkBuf buf01;
    /* 0x18C */ WorkBuf buf02;
    /* 0x190 */ WorkBuf buf03;
    /* 0x194 */ WorkBuf buf04;
    /* 0x198 */ WorkBuf buf05;
    /* 0x19C */ WorkBuf buf06;
    /* 0x1A0 */ WorkBuf buf07;
    /* 0x1A4 */ WorkBuf buf08;

    /* 0x1A8 */ unsigned char unk_1a8[4];
} EneMgr;  // size = 0x1AC

int ene_main_files_changed(void);
void ene_main_load_files(void);
void Enemy_main(Task *task, ObjSolid *obj);
void ene_main_setup_stage(Task *task, ObjSolid *obj);
int ene_main_search_id(Task *task, int step);
void ene_main_run(Task *task, ObjSolid *obj);
void ene_main_next_mode(Task *task, ObjSolid *obj);

#endif  // ENEMY_ENE_MAIN_H
