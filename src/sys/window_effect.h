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
void window_effect_update_entry(WindowEntry *entry, float step);
void window_effect_accel_entry(WindowEntry *entry, float value);
void window_effect_accel_entry_2(WindowEntry *entry, float value);

#endif  // SYS_WINDOW_EFFECT_H
