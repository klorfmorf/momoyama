#ifndef ENEMY_TLB_ROLLING_OBJECTS_H
#define ENEMY_TLB_ROLLING_OBJECTS_H

#include "common.h"
#include "task.h"

#define RUNCHER_ROCK    0
#define RUNCHER_CYOUTIN 1
#define RUNCHER_TAIKON  2

typedef struct RollingObjectsKonRockSubWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ signed char rolling;
    /* 0x02 */ short frame;
    /* 0x04 */ float last_vel_y;
} RollingObjectsKonRockSubWork;  // size = 0x8

typedef struct RollingObjectsKonRockWork {
    /* 0x00 */ int silent;
    /* 0x04 */ RollingObjectsKonRockSubWork work;
} RollingObjectsKonRockWork;  // size = 0xC

#define ROLLING_OBJECTS_KON_ROCK_WORK(task) ((RollingObjectsKonRockWork *)&(task)->work.E.buf[0])

#define Erock_last_vel_y                    work.E.buf[2].fl
#define Erock_rolling                       work.E.buf[3].h0

#define Edropper_yaw                        work.E.buf[0].hu0
#define Edropper_kind                       work.E.buf[1].b0
#define Edropper_delay                      work.E.buf[1].b1

#define Ehopper_drop                        work.E.buf[0].hu0
#define Ehopper_anim                        work.E.buf[0].hu1
#define Ehopper_count                       work.E.buf[1].hu0
#define Ehopper_dist                        work.E.buf[1].hu1
#define Ehopper_frame                       work.E.buf[2].hu0

void rolling_objects_rock_fall(Task *task, ObjSolid *obj);
void rolling_objects_rock_wait_edge(Task *task, ObjSolid *obj);
void rolling_objects_rock_init(Task *task, ObjSolid *obj);
void rolling_objects_runcher_rock(Task *task, ObjSolid *obj);
void rolling_objects_runcher_cyoutin(Task *task, ObjSolid *obj);
void rolling_objects_runcher_taikon(Task *task, ObjSolid *obj);
void rolling_objects_runcher_init(Task *task, ObjSolid *obj);
void rolling_objects_syaku_rest(Task *task, ObjSolid *obj);
void rolling_objects_syaku_hop(Task *task, ObjSolid *obj);
void rolling_objects_syaku_init(Task *task, ObjSolid *obj);
void rolling_objects_cyoutin_fall(Task *task, ObjSolid *obj);
void rolling_objects_cyoutin_wait_edge(Task *task, ObjSolid *obj);
void rolling_objects_cyoutin_init(Task *task, ObjSolid *obj);
void rolling_objects_taikon_fall(Task *task, ObjSolid *obj);
void rolling_objects_taikon_wait_edge(Task *task, ObjSolid *obj);
void rolling_objects_taikon_init(Task *task, ObjSolid *obj);
void rolling_objects_kon_rock_main(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_ROLLING_OBJECTS_H
