#ifndef BOMBER_BOMBER_COURSE_H
#define BOMBER_BOMBER_COURSE_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberCourseWork {
    /* 0x00 */ Gwords dl[3];
    /* 0x18 */ unsigned char unk_18[0x78];
    /* 0x90 */ BomberGame *game;
} BomberCourseWork;  // size = 0x94

#define BOMBER_COURSE_WORK(task) ((BomberCourseWork *)(task)->work.words)

typedef struct BomberCourseEndWork {
    /* 0x00 */ unsigned char countdown;
} BomberCourseEndWork;

#define BOMBER_COURSE_END_WORK(task) ((BomberCourseEndWork *)(task)->work.words)

void bomber_course_init(Task *task, ObjSolid *obj);
void bomber_course_main(Task *task, ObjSolid *obj);
void bomber_course_end_tiles(Task *task, ObjSolid *obj);
void bomber_course_after_end(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_COURSE_H
