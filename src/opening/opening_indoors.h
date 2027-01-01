#ifndef OPENING_OPENING_INDOORS_H
#define OPENING_OPENING_INDOORS_H

#include "common.h"
#include "task.h"
#include "opening/opening.h"

typedef enum OpeningIndoorsAnim {
    OPENING_INDOORS_IDLE = 7,
    OPENING_DANCIN_KEEP = 1,
    OPENING_DANCIN_GESTURE = 6,
    OPENING_LILY_LAUGH_LOOP = 4,
    OPENING_LILY_LAUGH = 6,
    OPENING_BARON_REPORT = 6,
    OPENING_PRINCESS_TURN_TO_BEAM = 6
} OpeningIndoorsAnim;

typedef enum OpeningIndoorsAct {
    OPENING_ACT_LOOP = 1,
    OPENING_ACT_KEEP = 7,
    OPENING_ACT_ONCE = 8
} OpeningIndoorsAct;

typedef struct OpeningIndoorsWork {
    /* 0x00 */ unsigned char act;
    /* 0x01 */ unsigned char loop;
    /* 0x04 */ float anim_speed;
} OpeningIndoorsWork;  // size = 0x8

#define OPENING_INDOORS_WORK(task) ((OpeningIndoorsWork *)(task)->work.words)

typedef struct OpeningIndoorsBaronWork {
    /* 0x00 */ float frames;
    /* 0x04 */ unsigned char loop;
    /* 0x08 */ float anim_speed;
    /* 0x0C */ unsigned short angle;
    /* 0x0E */ short turn_frames;
    /* 0x10 */ short turn_step;
    /* 0x12 */ unsigned char unk_12[0x2];
} OpeningIndoorsBaronWork;  // size = 0x14

#define OPENING_INDOORS_BARON_WORK(task) ((OpeningIndoorsBaronWork *)(task)->work.words)

void opening_indoors_dancin_main(Task *dancin, ObjSolid *obj);
void opening_indoors_dancin_set_anim(Task *dancin, int anim);
void opening_indoors_dancin_face(Task *dancin, float x, float z);
Task *opening_indoors_dancin_create(Task *task, float x, float y, float z);
void opening_indoors_lily_main(Task *lily, ObjSolid *obj);
void opening_indoors_lily_set_anim(Task *lily, int anim);
void opening_indoors_lily_face(Task *lily, float x, float z);
Task *opening_indoors_lily_create(Task *task, float x, float y, float z);
void opening_indoors_baron_main(Task *baron, ObjSolid *obj);
void opening_indoors_baron_set_anim(Task *baron, int anim);
void opening_indoors_baron_set_frames(Task *baron, float frames);
void opening_indoors_baron_turn_to(Task *baron, float x, float z);
Task *opening_indoors_baron_create(Task *task, float x, float y, float z);
void opening_indoors_princess_main(Task *princess, ObjSolid *obj);
void opening_indoors_princess_set_anim(Task *princess, int anim);
void opening_indoors_princess_face(Task *princess, float x, float z);
Task *opening_indoors_princess_create(Task *task, float x, float y, float z);
void opening_indoors_lord_main(Task *lord, ObjSolid *obj);
void opening_indoors_lord_set_anim(Task *lord, int anim);
void opening_indoors_lord_face(Task *lord, float x, float z);
Task *opening_indoors_lord_create(Task *task, float x, float y, float z);
void opening_indoors_kurobei_main(Task *kurobei, ObjSolid *obj);
void opening_indoors_kurobei_set_anim(Task *kurobei, int anim);
void opening_indoors_kurobei_face(Task *kurobei, float x, float z);
Task *opening_indoors_kurobei_create(Task *task, float x, float y, float z);

#endif  // OPENING_OPENING_INDOORS_H
