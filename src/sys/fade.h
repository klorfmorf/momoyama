#ifndef SYS_FADE_H
#define SYS_FADE_H

#include "common.h"
#include "task.h"

typedef struct FadeWork {
    /* 0x00 */ int step;
    /* 0x04 */ int rise_frames;
    /* 0x08 */ int hold_frames;
    /* 0x0C */ int fall_frames;
    /* 0x10 */ unsigned int hold_timer;
    /* 0x14 */ int active;
    /* 0x18 */ float alpha;
    /* 0x1C */ float dalpha;
} FadeWork;  // size = 0x20

#define FADE_WORK(task) ((FadeWork *)(task)->work.words)

int fade_in(void *task);
int fade_in_by(Task *task, unsigned char step);
int fade_out(void *task);
int fade_out_by(Task *task, unsigned char step);
void fade_create_black(void *task);
void fade_create_clear(void *task);
void fade_create(Task *task);
void fade_create_color(Task *task);
Task *fade_start_color(Task *task, int r, int g, int b, int frames);
void fade_check_color(void *task);
Task *fade_start_color_timed(Task *parent, int r, int g, int b, int rise_frames, int hold_frames,
                             int fall_frames);
int fade_is_color_active(Task *task);
void fade_color_main(Task *task, Obj *obj);

#endif  // SYS_FADE_H
