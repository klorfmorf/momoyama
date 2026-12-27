#ifndef ENEMY_TLB_ENEMIES_5_H
#define ENEMY_TLB_ENEMIES_5_H

#include "common.h"
#include "task.h"

typedef struct FlamejetWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[1];
    /* 0x02 */ short timer;
} FlamejetWork;  // size = 0x4

#define FLAMEJET_WORK(task)   ((FlamejetWork *)&(task)->work.E.buf[0])

#define Eunichikkun_floor_y   work.E.buf[0].fl

#define Eflame_jet            work.E.buf[0].task
#define Eflame_kind           work.E.buf[6].u
#define Eflamejet_flame_alpha work.E.buf[7].b1

void unichikkun_init(Task *task, ObjSolid *obj);
void unichikkun_near(Task *task, ObjSolid *obj);
void unichikkun_shrink(Task *task, ObjSolid *obj);
void unichikkun_grow(Task *task, ObjSolid *obj);
void unichikkun_hold(Task *task, ObjSolid *obj);
void unichikkun_shrink_back(Task *task, ObjSolid *obj);
void unichikkun_hide(Task *task, ObjSolid *obj);
void unichikkun_mid(Task *task, ObjSolid *obj);
void unichikkun_mid_wait(Task *task, ObjSolid *obj);
void unichikkun_far(Task *task, ObjSolid *obj);
void unichikkun_turn(Task *task, ObjSolid *obj);
void unichikkun_hit(Task *task, ObjSolid *obj);
void unichikkun_jump(Task *task, ObjSolid *obj);
void unichikkun_hit_shrink(Task *task, ObjSolid *obj);
void unichikkun_rest(Task *task, ObjSolid *obj);
void unichikkun_ocs_init(Task *task, ObjSolid *obj);
void unichikkun_ocs_control(Task *task, ObjSolid *obj);
void tatunootosigo_init(Task *task, ObjSolid *obj);
void tatunootosigo_aim(Task *task, ObjSolid *obj);
void tatunootosigo_shoot(Task *task, ObjSolid *obj);
void tatunootosigo_wait_anim(Task *task, ObjSolid *obj);
void tatunootosigo_rest(Task *task, ObjSolid *obj);
void tatunootosigo_far_step(Task *task, ObjSolid *obj);
void tatunootosigo_move(Task *task, ObjSolid *obj);
void tatunootosigo_bullet_init(Task *task, ObjSolid *obj);
void tatunootosigo_bullet_fly(Task *task, ObjSolid *obj);
void takosanba_init(Task *task, ObjSolid *obj);
void takosanba_near(Task *task, ObjSolid *obj);
void takosanba_wait_anim(Task *task, ObjSolid *obj);
void takosanba_retreat(Task *task, ObjSolid *obj);
void takosanba_stop(Task *task, ObjSolid *obj);
void takosanba_emerge(Task *task, ObjSolid *obj);
void takosanba_shoot(Task *task, ObjSolid *obj);
void takosanba_wait(Task *task, ObjSolid *obj);
void takosanba_sink(Task *task, ObjSolid *obj);
void takosanba_far(Task *task, ObjSolid *obj);
void takosanba_next(Task *task, ObjSolid *obj);
void takosanba_bullet_init(Task *task, ObjSolid *obj);
void takosanba_bullet_fly(Task *task, ObjSolid *obj);
void flamejet_flame_init(Task *task, ObjSolid *obj);
void flamejet_flame_main(Task *task, ObjSolid *obj);
void flamejet_main(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_ENEMIES_5_H
