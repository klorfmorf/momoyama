#ifndef SYS_PROFILER_H
#define SYS_PROFILER_H

#include "common.h"

#ifdef PROFILER
#define PROFILER_MARK(event) profiler_mark(event)
#else
#define PROFILER_MARK(event) ((void)0)
#endif

typedef enum ProfilerEvent {
    PROFILER_RSP_RESUME = 0,
    PROFILER_RSP_END = 1,
    PROFILER_RSP_START = 2,
    PROFILER_RDP_RESUME = 3,
    PROFILER_RDP_END = 4,
    PROFILER_RDP_START = 5,
    PROFILER_AUDIO_RSP_START = 6,
    PROFILER_AUDIO_RSP_END = 7,
    PROFILER_CPU_START = 8,
    PROFILER_CPU_END = 9,
    PROFILER_AUDIO_CPU_START = 10,
    PROFILER_AUDIO_CPU_END = 11,
    PROFILER_RETRACE = 12,
    PROFILER_TASK_DONE = 13
} ProfilerEvent;

void profiler_measure_tick_rate(OSMesgQueue *mq);
void profiler_set_tick_rate(float ticks);
void profiler_reset(void);
void profiler_mark(unsigned int event);
void profiler_draw(Gfx **gfxp);
void profiler_draw_retrace_marks(Gfx **gfxp, float spacing);
void profiler_draw_bar(Gfx **gfxp, unsigned int color, float x, float width, int row);

#endif  // SYS_PROFILER_H
