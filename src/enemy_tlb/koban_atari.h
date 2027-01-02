#ifndef ENEMY_TLB_KOBAN_ATARI_H
#define ENEMY_TLB_KOBAN_ATARI_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct KobanAtariWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *cam;
    /* 0x08 */ AnimeCamera *key;
    /* 0x0C */ unsigned char life;
    /* 0x0D */ unsigned char unk_0d[3];
} KobanAtariWork;  // size = 0x10

#define KOBAN_ATARI_WORK(task) ((KobanAtariWork *)&(task)->work.E.buf[0])

void koban_atari_init(Task *task, ObjSolid *obj);
void koban_atari_wait_hit(Task *task, ObjSolid *obj);
void koban_atari_dracam_set(Task *task, ObjSolid *obj);
void koban_atari_demo(Task *task, ObjSolid *obj);
void koban_atari_demo_end(Task *task, ObjSolid *obj);
int koban_atari_is_hit(Task *task);

#endif  // ENEMY_TLB_KOBAN_ATARI_H
