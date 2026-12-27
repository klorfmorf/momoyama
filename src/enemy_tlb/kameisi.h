#ifndef ENEMY_TLB_KAMEISI_H
#define ENEMY_TLB_KAMEISI_H

#include "common.h"
#include "task.h"

typedef struct KameisiWork {
    /* 0x00 */ short timer;
    /* 0x02 */ unsigned char step;
    /* 0x03 */ unsigned char count;
    /* 0x04 */ Task *stone;
} KameisiWork;  // size = 0x8

#define KAMEISI_WORK(task) ((KameisiWork *)&(task)->work.E.buf[0])

typedef struct KameisiStoneWork {
    /* 0x00 */ signed char step;
    /* 0x01 */ unsigned char unk_01[1];
    /* 0x02 */ short timer;
    /* 0x04 */ float last_x;
    /* 0x08 */ float last_y;
    /* 0x0C */ float last_z;
} KameisiStoneWork;  // size = 0x10

#define KAMEISI_STONE_WORK(task) ((KameisiStoneWork *)&(task)->work.E.buf[0])

typedef struct KameisiGinnekoWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char landed;
} KameisiGinnekoWork;  // size = 0x4

#define KAMEISI_GINNEKO_WORK(task) ((KameisiGinnekoWork *)&(task)->work.E.buf[0])

Task *kameisi_create_child(Task *parent, TaskFunc func, unsigned char category,
                           unsigned short file_id);
void kameisi_ginneko(Task *task, ObjSolid *obj);
void kameisi_stone_main(Task *task, ObjSolid *obj);
void kameisi_get_pos(Task *task, float *x, float *y, float *z);
void kameisi_init(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_KAMEISI_H
