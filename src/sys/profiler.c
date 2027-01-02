/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/profiler.h"

// clang-format off

// <<<<< data >>>>>
int g_profiler_retraces_shown = 3;

float g_profiler_ticks_per_second = 45720360.0f;

// <<<<< bss >>>>>
OSTime g_profiler_rsp_start;
OSTime g_profiler_rsp_end;
OSTime g_profiler_cpu_start;
OSTime g_profiler_cpu_end;
OSTime g_profiler_retrace_time;
OSTime g_profiler_prev_retrace_time;
OSTime g_profiler_rdp_start;
OSTime g_profiler_rdp_end;
OSTime g_profiler_audio_rsp_start;
OSTime g_profiler_audio_rsp_end;
OSTime g_profiler_audio_cpu_start;
OSTime g_profiler_audio_cpu_end;
float  g_profiler_retrace_ticks;
float  g_profiler_rsp_shown;
float  g_profiler_rdp_shown;
float  g_profiler_audio_rsp_shown;
float  g_profiler_cpu_shown;
float  g_profiler_audio_cpu_shown;
float  g_profiler_unused;
float  g_profiler_rsp_ticks;
float  g_profiler_rdp_ticks;
float  g_profiler_audio_rsp_ticks;
float  g_profiler_audio_cpu_ticks;

// clang-format on

void profiler_measure_tick_rate(OSMesgQueue *mq)
{
    unsigned int start;
    unsigned int end;
    double ticks;
    double rate;

    if (mq->validCount >= mq->msgCount) {
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    }

    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    start = osGetCount();
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    end = osGetCount();

    if (osTvType == 0) {
        rate = 50.0;
    } else {
        rate = 60.0;
    }

    ticks = end - start;
    profiler_set_tick_rate((float)(rate * ticks));
}

void profiler_set_tick_rate(float ticks)
{
    g_profiler_ticks_per_second = ticks;
}

void profiler_reset(void)
{
    g_profiler_rsp_start = g_profiler_rsp_end = g_profiler_cpu_start = g_profiler_cpu_end =
        g_profiler_retrace_time = g_profiler_prev_retrace_time = g_profiler_rdp_start =
            g_profiler_rdp_end = g_profiler_audio_rsp_start = g_profiler_audio_rsp_end =
                g_profiler_audio_cpu_start = g_profiler_audio_cpu_end = 0;
    g_profiler_rsp_shown = g_profiler_rdp_shown = g_profiler_audio_rsp_shown =
        g_profiler_cpu_shown = g_profiler_audio_cpu_shown = g_profiler_unused = 0.0f;
    g_profiler_rsp_ticks = g_profiler_rdp_ticks = g_profiler_audio_rsp_ticks =
        g_profiler_audio_cpu_ticks = 0.0f;
}

void profiler_mark(unsigned int event)
{
    switch (event) {
        case PROFILER_RSP_RESUME:
            g_profiler_rsp_start = osGetTime();
            break;

        case PROFILER_RSP_END:
            g_profiler_rsp_end = osGetTime();
            g_profiler_rsp_ticks += (float)(g_profiler_rsp_end - g_profiler_rsp_start);
            g_profiler_rdp_start = osGetTime();
            break;

        case PROFILER_RSP_START:
            g_profiler_rsp_ticks = 0.0f;
            g_profiler_rsp_start = osGetTime();
            break;

        case PROFILER_RDP_RESUME:
            if (g_profiler_rdp_start == 0) {
                g_profiler_rdp_start = osGetTime();
            }
            break;

        case PROFILER_RDP_END:
            g_profiler_rdp_end = osGetTime();
            g_profiler_rdp_ticks = g_profiler_rdp_end - g_profiler_rdp_start;
            g_profiler_rdp_start = 0;
            break;

        case PROFILER_RDP_START:
            g_profiler_rdp_ticks = 0.0f;
            g_profiler_rdp_start = osGetTime();
            break;

        case PROFILER_AUDIO_RSP_START:
            g_profiler_audio_rsp_start = osGetTime();
            break;

        case PROFILER_AUDIO_RSP_END:
            g_profiler_audio_rsp_end = osGetTime();
            g_profiler_audio_rsp_ticks +=
                (float)(g_profiler_audio_rsp_end - g_profiler_audio_rsp_start);
            break;

        case PROFILER_CPU_START:
            if (g_profiler_cpu_start == 0) {
                g_profiler_cpu_start = osGetTime();
            }
            break;

        case PROFILER_CPU_END:
            g_profiler_cpu_end = osGetTime();
            g_profiler_cpu_shown = g_profiler_cpu_end - g_profiler_cpu_start;
            g_profiler_audio_cpu_shown = g_profiler_audio_cpu_ticks;
            g_profiler_audio_cpu_ticks = 0.0f;
            g_profiler_cpu_start = 0;
            break;

        case PROFILER_AUDIO_CPU_START:
            g_profiler_audio_cpu_start = osGetTime();
            break;

        case PROFILER_AUDIO_CPU_END:
            g_profiler_audio_cpu_end = osGetTime();
            g_profiler_audio_cpu_ticks +=
                (float)(g_profiler_audio_cpu_end - g_profiler_audio_cpu_start);
            break;

        case PROFILER_RETRACE:
            g_profiler_retrace_time = osGetTime();
            g_profiler_retrace_ticks = g_profiler_retrace_time - g_profiler_prev_retrace_time;
            g_profiler_prev_retrace_time = g_profiler_retrace_time;
            break;

        case PROFILER_TASK_DONE:
            g_profiler_rsp_shown = g_profiler_rsp_ticks;
            g_profiler_rdp_shown = g_profiler_rdp_ticks;
            g_profiler_audio_rsp_shown = g_profiler_audio_rsp_ticks;
            g_profiler_rsp_ticks = g_profiler_rdp_ticks = g_profiler_audio_rsp_ticks = 0.0f;
            break;
    }
}

void profiler_draw(Gfx **gfxp)
{
    float scale;
    float first;
    float second;
    float third;
    float x;

    scale = 240 / g_profiler_retraces_shown;
    gDPPipeSync((*gfxp)++);
    gDPSetCycleType((*gfxp)++, G_CYC_FILL);
    gSPClearGeometryMode((*gfxp)++, G_ZBUFFER);
    gDPSetRenderMode((*gfxp)++, G_RM_OPA_SURF, G_RM_OPA_SURF2);

    first = g_profiler_audio_rsp_shown / g_profiler_retrace_ticks * scale;
    profiler_draw_bar(gfxp, ((GPACK_RGBA5551(120, 0, 0, 1) << 16) | GPACK_RGBA5551(120, 0, 0, 1)),
                      40, first, 0);
    second = g_profiler_rsp_shown / g_profiler_retrace_ticks * scale;
    x = 40 + first;
    profiler_draw_bar(gfxp, ((GPACK_RGBA5551(0, 120, 0, 1) << 16) | GPACK_RGBA5551(0, 120, 0, 1)),
                      x, second, 0);
    third = g_profiler_rdp_shown / g_profiler_retrace_ticks * scale;
    profiler_draw_bar(gfxp, ((GPACK_RGBA5551(0, 0, 120, 1) << 16) | GPACK_RGBA5551(0, 0, 120, 1)),
                      x + second, third, 0);
    second = g_profiler_cpu_shown / g_profiler_retrace_ticks * scale;
    profiler_draw_bar(gfxp, ((GPACK_RGBA5551(0, 0, 120, 1) << 16) | GPACK_RGBA5551(0, 0, 120, 1)),
                      40, second, 4);
    profiler_draw_retrace_marks(gfxp, scale);
    gDPPipeSync((*gfxp)++);
}

void profiler_draw_retrace_marks(Gfx **gfxp, float spacing)
{
    int i;

    gDPPipeSync((*gfxp)++);
    gDPSetFillColor((*gfxp)++, 0x00010001);

    for (i = 0; i <= g_profiler_retraces_shown; i++) {
        gDPFillRectangle((*gfxp)++, (int)spacing * i + 0x28, 210, (int)spacing * i + 0x28, 220);
    }
}

void profiler_draw_bar(Gfx **gfxp, unsigned int color, float x, float width, int row)
{
    gDPPipeSync((*gfxp)++);

    if (width < 240) {
        gDPSetFillColor((*gfxp)++, color);
        gDPFillRectangle((*gfxp)++, x, row + 210, x + width, row + 210 + 3);
    } else {
        gDPSetFillColor((*gfxp)++,
                        ((GPACK_RGBA5551(120, 0, 0, 1) << 16) | GPACK_RGBA5551(120, 0, 0, 1)));
        gDPFillRectangle((*gfxp)++, 40, row + 210, 40 + 240, row + 210 + 3);
    }
}
