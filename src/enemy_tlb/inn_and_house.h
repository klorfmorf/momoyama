#ifndef ENEMY_TLB_INN_AND_HOUSE_H
#define ENEMY_TLB_INN_AND_HOUSE_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct InnWork {
    /* 0x00 */ int room;
    /* 0x04 */ unsigned char step;
    /* 0x05 */ unsigned char unk_05[1];
    /* 0x06 */ short timer;
    /* 0x08 */ AnimeCamera *key;
    /* 0x0C */ Task *cam;
    /* 0x10 */ int heal;
    /* 0x14 */ Task *sleeper;
} InnWork;  // size = 0x18

#define INN_WORK(task) ((InnWork *)&(task)->work.E.buf[0])

void inn_sleep_main(Task *task, ObjSolid *obj);
void inn_idle(Task *task, ObjSolid *obj);
Task *inn_sleeper_create(Task *task);
void inn_sleeper_pose(Task *task, int character, int room);
void inn_set_pos_rot(Task *task, float x, float y, float z, unsigned short rot_x,
                     unsigned short rot_y, unsigned short rot_z);
Task *inn_fan_woman_create(Task *task, float x, float y, float z, unsigned short rot_y);
void house_first_talk(Task *task, ObjSolid *obj);
void house_bought_init(Task *task, ObjSolid *obj);
void house_bought_talk(Task *task, ObjSolid *obj);
Task *house_bought_create(Task *task, int index);
void house_set_pos_yaw(Task *task, float x, float y, float z, unsigned short rot_y);

#endif  // ENEMY_TLB_INN_AND_HOUSE_H
