#ifndef ENEMY_TLB_WEAPON_UPGRADE_H
#define ENEMY_TLB_WEAPON_UPGRADE_H

#include "common.h"
#include "task.h"

typedef struct WeaponUpgradeWeaponWork {
    /* 0x00 */ unsigned char unk_00[2];
    /* 0x02 */ unsigned char moving;
    /* 0x03 */ unsigned char shrinking;
    /* 0x04 */ float target_x;
    /* 0x08 */ float target_y;
    /* 0x0C */ float target_z;
    /* 0x10 */ float speed;
    /* 0x14 */ float scale_rate;
} WeaponUpgradeWeaponWork;  // size = 0x18

#define WEAPON_UPGRADE_WEAPON_WORK(task) ((WeaponUpgradeWeaponWork *)&(task)->work.E.buf[0])

typedef struct MmimicEventWork {
    /* 0x00 */ Task *owner;
    /* 0x04 */ int timer;
    /* 0x08 */ int step;
    /* 0x0C */ unsigned short done;
    /* 0x0E */ unsigned short angle;
    /* 0x10 */ Task *flash;
    /* 0x14 */ Task *weapon;
    /* 0x18 */ Task *light;
} MmimicEventWork;  // size = 0x1C

#define MMIMIC_EVENT_WORK(task) ((MmimicEventWork *)&(task)->work.E.buf[0])

typedef struct WeaponUpgradeWork {
    /* 0x00 */ int step;
    /* 0x04 */ unsigned char unk_04[4];
    /* 0x08 */ int done;
    /* 0x0C */ Task *event;
} WeaponUpgradeWork;  // size = 0x10

#define WEAPON_UPGRADE_WORK(task) ((WeaponUpgradeWork *)&(task)->work.E.buf[0])

typedef struct WeaponUpgradeDemoWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ int done;
    /* 0x0C */ Task *weapon;
    /* 0x10 */ Task *light;
} WeaponUpgradeDemoWork;  // size = 0x14

#define WEAPON_UPGRADE_DEMO_WORK(task) ((WeaponUpgradeDemoWork *)&(task)->work.E.buf[0])

void weapon_upgrade_demo(Task *task, ObjSolid *obj);
void weapon_upgrade_weapon_main(Task *task, ObjSolid *obj);
void weapon_upgrade_weapon_float_to(Task *task, float x, float y, float z, float speed);
void weapon_upgrade_weapon_shrink(Task *task, float rate);
int weapon_upgrade_weapon_is_shrinking(Task *task);
void mmimic_main(Task *task, ObjSolid *obj);
void mmimic_event_start(Task *task, ObjSolid *obj);
void mmimic_event_main(Task *task, ObjSolid *obj);
int weapon_upgrade_turn_to(Task *task, int angle, int speed);
Gfx *weapon_upgrade_build_env_list(Task *task, int r, int g, int b, int alpha);

#endif  // ENEMY_TLB_WEAPON_UPGRADE_H
