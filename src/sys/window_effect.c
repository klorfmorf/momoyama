/*
 * Author: unknown
 */

#include "sys/window_effect.h"
#include "sys/sd_main.h"
#include "sys/window.h"

void window_effect_start_open(Window *w)
{
    switch (w->effect) {
        case WINDOW_EFFECT_WIPE:
            w->state = WINDOW_OPENING;
            w->clip_x0 = w->width / 2;
            w->clip_x1 = w->width / 2;
            w->clip_y0 = (w->strip_height * w->strip_count) / 2;
            w->clip_y1 = (w->strip_height * w->strip_count) / 2;
            break;

        case WINDOW_EFFECT_ZOOM:
            w->state = WINDOW_OPENING;
            w->scale = w->rest_scale = 0.1f;
            window_effect_move(w);
            break;

        case WINDOW_EFFECT_ZOOM_FAST:
            w->state = WINDOW_OPENING;
            w->scale = w->rest_scale = 0.1f;
            window_effect_move(w);
            break;

        default:
            window_effect_finish_open(w);
            break;
    }
}

void window_effect_update_open(Window *w)
{
    switch (w->effect) {
        case WINDOW_EFFECT_WIPE:
            w->clip_x0 -= 20;
            w->clip_y0 -= 10;
            w->clip_x1 += 20;
            w->clip_y1 += 10;

            if (w->clip_x0 < 0 && w->clip_y0 < 0) {
                window_effect_finish_open(w);
            }
            break;

        case WINDOW_EFFECT_ZOOM:
            w->scale += 0.1;
            window_effect_move(w);

            if (w->scale >= 1.0) {
                w->scale = w->rest_scale = 1.0f;
                w->x = w->target_x;
                w->y = w->target_y;
                window_effect_finish_open(w);
            }
            break;

        case WINDOW_EFFECT_ZOOM_FAST:
            w->scale += 0.2;
            window_effect_move(w);

            if (w->scale >= 1.0) {
                w->scale = w->rest_scale = 1.0f;
                w->x = w->target_x;
                w->y = w->target_y;
                window_effect_finish_open(w);
            }
            break;

        default:
            window_effect_finish_open(w);
            break;
    }
}

void window_effect_finish_open(Window *w)
{
    if (!(w->style & 1)) {
        SdSet2(0x249);
    }

    w->state = WINDOW_OPEN;
    w->flags &= ~WINDOW_CLIP;
}

void window_effect_start_close(Window *w)
{
    switch (w->effect) {
        case WINDOW_EFFECT_WIPE:
            w->clip_x0 = 0;
            w->clip_y0 = 0;
            w->clip_x1 = w->width;
            w->clip_y1 = w->strip_height * w->strip_count;
            w->state = WINDOW_CLOSING;
            break;

        case WINDOW_EFFECT_ZOOM:
            w->state = WINDOW_CLOSING;
            w->target_x = w->x;
            w->target_y = w->y;
            break;

        case WINDOW_EFFECT_ZOOM_FAST:
            w->state = WINDOW_CLOSING;
            w->target_x = w->x;
            w->target_y = w->y;
            break;

        default:
            window_clear(w->id);
            w->x = w->target_x;
            w->y = w->target_y;
            break;
    }
}

void window_effect_update_close(Window *w)
{
    switch (w->effect) {
        case WINDOW_EFFECT_WIPE:
            w->clip_x0 += 20;
            w->clip_y0 += 10;
            w->clip_x1 -= 20;
            w->clip_y1 -= 10;

            if (w->width / 2 < w->clip_x0 && w->strip_height / 2 < w->clip_y0) {
                window_clear(w->id);
            }
            break;

        case WINDOW_EFFECT_ZOOM:
            w->scale -= 0.1;
            window_effect_move(w);

            if (w->scale <= 0.0f) {
                window_clear(w->id);
            }
            break;

        case WINDOW_EFFECT_ZOOM_FAST:
            w->scale -= 0.2;
            window_effect_move(w);

            if (w->scale <= 0.0f) {
                window_clear(w->id);
            }
            break;

        default:
            window_clear(w->id);
            break;
    }
}

void window_effect_move(Window *w)
{
    int half_w = w->width / 2;
    float center_x = w->target_x + half_w;
    int half_h = (w->strip_height * w->strip_count) / 2;
    float center_y = w->target_y + half_h;
    float pos_x = w->from_x + (center_x - w->from_x) * w->scale;
    float pos_y = w->from_y + (center_y - w->from_y) * w->scale;

    w->x = pos_x - half_w * w->scale;
    w->y = pos_y - half_h * w->scale;
}

void window_effect_center(Window *w)
{
    int half_w = w->width / 2;
    float center_x = w->target_x + half_w;
    int half_h = (w->strip_height * w->strip_count) / 2;
    float center_y = w->target_y + half_h;

    w->x = center_x - half_w * w->scale;
    w->y = center_y - half_h * w->scale;
}

void window_effect_update_pulse(Window *w)
{
    if (w->flags & WINDOW_PULSE) {
        if (w->scale < w->rest_scale - 0.07) {
            w->scale_speed = 0.01f;
        }
        if (w->rest_scale + 0.07 < w->scale) {
            w->scale_speed = -0.01f;
        }

        w->scale += w->scale_speed;
        window_effect_center(w);
    }
}

void window_effect_start_pulse(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->flags |= WINDOW_PULSE;
        w->scale_speed = 0.01f;
    }
}

void window_effect_stop_pulse(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->flags &= ~WINDOW_PULSE;
        w->scale_speed = 0.0f;
    }
}

void window_effect_update_entry(WindowEntry *entry, float step)
{
#if defined(JAPAN_0) || defined(JAPAN_1)
    entry->angle_step = step;
    entry->angle += step;
#endif
}

void window_effect_accel_entry(WindowEntry *entry, float value)
{
#if defined(JAPAN_0) || defined(JAPAN_1)
    entry->angle_step += value;
    if (entry->angle_step > 100.0f) {
        entry->angle_step = 100.0f;
    }
    entry->angle += entry->angle_step;
#endif
}

void window_effect_accel_entry_2(WindowEntry *entry, float value)
{
#if defined(JAPAN_0) || defined(JAPAN_1)
    entry->angle_step += value;
    if (entry->angle_step > 100.0f) {
        entry->angle_step = 100.0f;
    }
    entry->angle += entry->angle_step;
#endif
}
