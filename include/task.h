#ifndef TASK_H
#define TASK_H

#include "common.h"
#include "atk_work.h"
#include "boss3d_work.h"
#include "cam_work.h"
#include "ene_work.h"
#include "obj_types.h"
#include "pl_work.h"

#define TASK_STATUS_GAME_UPDATE    0x01
#define TASK_STATUS_MENU_UPDATE    0x02
#define TASK_STATUS_SUSPEND_UPDATE 0x04
#define TASK_STATUS_SUSPEND_DRAW   0x10
#define TASK_STATUS_MENU_DRAW      0x40
#define TASK_STATUS_GAME_DRAW      0x80
#define TASK_STATUS_UPDATE_MASK    0x07
#define TASK_STATUS_DRAW_MASK      0xD0
#define TASK_EXEC_OFF              0x800000

#define HIT_FLAG_HITTABLE          0x01
#define HIT_FLAG_ATK               0x02
#define HIT_FLAG_ITEMS             0x04

typedef enum HitKind {
    HIT_KIND_NONE = 0,
    HIT_KIND_BODY = 1,
    HIT_KIND_TALK = 2,
    HIT_KIND_S_ITEM = 4,
    HIT_KIND_M_ITEM = 5,
    HIT_KIND_SHOT = 6,
    HIT_KIND_PICKUP = 7,
    HIT_KIND_TREASURE = 8,
    HIT_KIND_FATAL = 9,
    HIT_KIND_PL_NONE = 20,
    HIT_KIND_PL_BLUNT_1 = 21,
    HIT_KIND_PL_BLUNT_2 = 22,
    HIT_KIND_PL_BLUNT_3 = 23,
    HIT_KIND_PL_BLADE_1 = 25,
    HIT_KIND_PL_ICE = 26,
    HIT_KIND_PL_FIRE = 27,
    HIT_KIND_PL_BOMB = 28,
    HIT_KIND_PL_HAMMER = 29,
    HIT_KIND_PL_CAMERA = 30,
    HIT_KIND_PL_KOBAN = 31,
    HIT_KIND_PL_DASH = 32,
    HIT_KIND_PL_BLUNT_4 = 34,
    HIT_KIND_PL_BLADE_2 = 35,
    HIT_KIND_PL_BLADE_3 = 36,
    HIT_KIND_IMPACT_KOBAN = 50,
    HIT_KIND_IMPACT_MISSILE = 51,
    HIT_KIND_BOSS_BOMB = 52,
    HIT_KIND_IMPACT_PUNCH = 60,
    HIT_KIND_IMPACT_HARD_PUNCH = 61,
    HIT_KIND_IMPACT_RUSH = 62,
    HIT_KIND_IMPACT_KICK = 70,
    HIT_KIND_IMPACT_PIPE_SWING = 80,
    HIT_KIND_IMPACT_PIPE_HEAD = 81,
    HIT_KIND_BOSS_TAIL = 82,
    HIT_KIND_BOSS_HEADBUTT = 84,
    HIT_KIND_IMPACT_NGA_HOU = 90,
    HIT_KIND_IMPACT_NGA_HOU_BURST = 91
} HitKind;

typedef union TaskWork {
    WorkBuf words[37];
    PlWork P;
    CamWork C;
    EneWork E;
    Boss3dWork BS;
    PlAtkWork PA;
} TaskWork;  // size = 0x94

struct Task {
    /* 0x00 */ struct Task *next;
    /* 0x04 */ struct Task *prev;
    /* 0x08 */ TaskFunc exec[3];
    /* 0x14 */ TaskFunc prev_exec;
    /* 0x18 */ Obj *obj_head;
    /* 0x1C */ Obj *obj_tail;
    /* 0x20 */ unsigned short level;
    /* 0x22 */ unsigned short status;
    /* 0x24 */ short timer;
    /* 0x28 */ LoadedFile file;
    /* 0x30 */ unsigned char hit_flags;
    /* 0x31 */ unsigned char pad_31;
    /* 0x32 */ unsigned char pad_32;
    /* 0x33 */ unsigned char pad_33;
    /* 0x34 */ struct Task *hit;
    /* 0x38 */ struct Task *hit_by;
    /* 0x3C */ unsigned short width;
    /* 0x3E */ unsigned short height;
    /* 0x40 */ short offset_y;
    /* 0x42 */ short offset_z;
    /* 0x44 */ unsigned char hit_idx;
    /* 0x45 */ unsigned char pad_45;
    /* 0x46 */ unsigned char pad_46;
    /* 0x47 */ unsigned char pad_47;
    /* 0x48 */ unsigned int hit_ref;
    /* 0x4C */ unsigned char hit_kind;
    /* 0x4D */ unsigned char pad_4d;
    /* 0x4E */ unsigned short atk_radius;
    /* 0x50 */ short atk_offset_y;
    /* 0x52 */ short atk_offset_z;
    /* 0x54 */ float *contact;
    /* 0x58 */ unsigned int anim_se;
    /* 0x5C */ TaskWork work;
};  // size = 0xF0

#endif  // TASK_H
