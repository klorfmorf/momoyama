#ifndef SYS_WINDOW_EFFECT_H
#define SYS_WINDOW_EFFECT_H

#include "common.h"
#include "sys/window.h"

typedef enum WindowEffect {
    WINDOW_EFFECT_WIPE = 1,
    WINDOW_EFFECT_ZOOM = 2,
    WINDOW_EFFECT_ZOOM_FAST = 3
} WindowEffect;

void window_effect_start_open(Window *w);
void window_effect_update_open(Window *w);
void window_effect_finish_open(Window *w);
void window_effect_start_close(Window *w);
void window_effect_update_close(Window *w);
void window_effect_move(Window *w);
void window_effect_center(Window *w);
void window_effect_update_pulse(Window *w);
void window_effect_start_pulse(int id);
void window_effect_stop_pulse(int id);
void window_effect_update_entry(WindowEntry *entry, float scale);
void window_effect_nop(int arg0, int arg1);
void window_effect_nop_2(int arg0, int arg1);

#endif  // SYS_WINDOW_EFFECT_H
