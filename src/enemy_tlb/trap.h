#ifndef ENEMY_TLB_TRAP_H
#define ENEMY_TLB_TRAP_H

#include "common.h"
#include "task.h"

typedef struct TrapYariStateWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[1];
    /* 0x02 */ short period;
} TrapYariStateWork;  // size = 0x4

typedef struct TrapYariSoundWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char toggle;
    /* 0x02 */ short timer;
    /* 0x04 */ float dist;
    /* 0x08 */ ObjSolid *model;
} TrapYariSoundWork;  // size = 0xC

#define TRAP_YARI_SOUND_WORK(task) ((TrapYariSoundWork *)&(task)->work.E.buf[0])

typedef struct TrapYariWork {
    /* 0x00 */ unsigned short type;
    /* 0x02 */ unsigned short phase;
    /* 0x04 */ TrapYariStateWork work;
} TrapYariWork;  // size = 0x8

#define TRAP_YARI_WORK(task) ((TrapYariWork *)&(task)->work.E.buf[0])

#define TRAP_DANGO_COUNT     g_ene_mgr.buf00.hu0

#define Espin_speed          work.E.buf[0].i
#define Espin_size           work.E.buf[1].b0

#define Edango_patrol_facing work.E.buf[0].u

void trap_naminori_unichikkun_float(Task *task, ObjSolid *obj);
void trap_naminori_unichikkun_init(Task *task, ObjSolid *obj);
void trap_nop(Task *task, ObjSolid *obj);
void trap_nop_2(Task *task, ObjSolid *obj);
void trap_dango_gene(Task *task, ObjSolid *obj);
void trap_dango_init(Task *task, ObjSolid *obj);
void trap_dango_scrub(Task *task, ObjSolid *obj);
void trap_dango_fall(Task *task, ObjSolid *obj);
void trap_dango_check_ground(Task *task, ObjSolid *obj);
void trap_dango_patrol_init(Task *task, ObjSolid *obj);
void trap_dango_patrol_wait(Task *task, ObjSolid *obj);
void trap_dango_patrol_turn(Task *task, ObjSolid *obj);
void trap_dango_patrol_move(Task *task, ObjSolid *obj);
void trap_nop_3(Task *task, ObjSolid *obj);
void trap_toge_spin(Task *task, ObjSolid *obj);
void trap_toge_init(Task *task, ObjSolid *obj);
void trap_nop_4(Task *task, ObjSolid *obj);
void trap_toge_chain_init(Task *task, ObjSolid *obj);
void trap_skipping_spin(Task *task, ObjSolid *obj);
void trap_skipping_init(Task *task, ObjSolid *obj);
void trap_lance_init(Task *task, ObjSolid *obj);
void trap_yari_sound_main(Task *task, ObjSolid *obj);
void trap_yari_report(ObjSolid *obj);
void trap_yari_main(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_TRAP_H
