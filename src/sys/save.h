#ifndef SYS_SAVE_H
#define SYS_SAVE_H

#include "common.h"

typedef enum PlWeapon {
    WEAPON_NONE = 0,
    WEAPON_MAIN = 1,
    WEAPON_SUB_1 = 2,
    WEAPON_SUB_2 = 3
} PlWeapon;

typedef enum HealingItem {
    HEALING_ITEM_NONE = 0,
    HEALING_ITEM_SMALL = 1,
    HEALING_ITEM_BIG = 2,
    HEALING_ITEM_FULL = 3
} HealingItem;

typedef struct EntryPoint {
    /* 0x00 */ unsigned short stage_no;
    /* 0x02 */ unsigned short x;
    /* 0x04 */ unsigned short y;
    /* 0x06 */ unsigned short z;
    /* 0x08 */ unsigned short pl_yaw;
    /* 0x0A */ unsigned short cam_yaw;
} EntryPoint;  // size = 0xC

typedef struct SaveStats {
    /* 0x00 */ int pl_count;
    /* 0x04 */ int character;
    /* 0x08 */ int max_health;
    /* 0x0C */ int health;
    /* 0x10 */ int money;
    /* 0x14 */ int lives;
    /* 0x18 */ int healing_item;
    /* 0x1C */ int helmet;
    /* 0x20 */ int helmet_hits;
    /* 0x24 */ int armor;
    /* 0x28 */ int armor_hits;
    /* 0x2C */ int weapon;
} SaveStats;  // size = 0x30

typedef struct SaveFile {
    /* 0x000 */ unsigned char flags[100];
    /* 0x064 */ SaveStats stats;
    /* 0x094 */ int chr_joined[4];
    /* 0x0A4 */ int weapon_level[4];
    /* 0x0B4 */ int has_weapon_2[4];
    /* 0x0C4 */ int has_weapon_3[4];
    /* 0x0D4 */ int has_charge[4];
    /* 0x0E4 */ int has_ability[4];
    /* 0x0F4 */ int has_triton_shell;
    /* 0x0F8 */ int has_super_pass;
    /* 0x0FC */ int lucky_cats;
    /* 0x100 */ int fortune_dolls_found;
    /* 0x104 */ int has_achilles_heel;
    /* 0x108 */ int has_training_key;
    /* 0x10C */ int has_quality_cucumber;
    /* 0x110 */ int fish_caught[3];
    /* 0x11C */ unsigned char unk_11c[0x1C];
    /* 0x138 */ unsigned char area_map_flags[5][40];
    /* 0x200 */ int entry_id;
    /* 0x204 */ unsigned short stage_no;
    /* 0x206 */ unsigned char stage_group;
    /* 0x207 */ unsigned char pad_207;
    /* 0x208 */ short cam_yaw;
    /* 0x20A */ short x;
    /* 0x20C */ short y;
    /* 0x20E */ short z;
    /* 0x210 */ unsigned short pl_yaw;
    /* 0x212 */ unsigned char pad_212[2];
    /* 0x214 */ int seen_super_pass_scene;
    /* 0x218 */ int seen_great_stage_plan_scene;
    /* 0x21C */ int seen_sharon_scene;
    /* 0x220 */ int seen_time_bomb_scene;
    /* 0x224 */ int seen_time_bomb_2_scene;
    /* 0x228 */ int bomber_reached[4];
    /* 0x238 */ int stage_reached[5];
    /* 0x24C */ int unk_24c;
    /* 0x250 */ int has_miracle_item[4];
    /* 0x260 */ int sas_parts_found;
    /* 0x264 */ int play_seconds;
    /* 0x268 */ int has_large_map;
    /* 0x26C */ int has_area_map[5];
    /* 0x280 */ int has_area_marker[5];
    /* 0x294 */ int story_scene_count;
    /* 0x298 */ int unk_298;
    /* 0x29C */ int inpact_oil;
    /* 0x2A0 */ int inpact_money;
    /* 0x2A4 */ int map_point_reached[19];
    /* 0x2F0 */ int castle_key_held[5];
} SaveFile;  // size = 0x304

typedef struct PakSaveSlot {
    /* 0x000 */ unsigned int checksum;
    /* 0x004 */ SaveFile save;
} PakSaveSlot;  // size = 0x308

void save_start_game(void);
void save_init(void);
void save_restore_backup(void);
void save_prepare(void);
void save_update_play_time(void);
void save_check_lucky_cats(void);
void save_init_impact(void);

#endif  // SYS_SAVE_H
