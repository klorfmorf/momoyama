/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/profiler.h"

// clang-format off

// <<<<< data >>>>>
static int retraces_shown = 3;

static float ticks_per_second = 45720360.0f;

// <<<<< bss >>>>>
static OSTime rsp_start;
static OSTime rsp_end;
static OSTime cpu_start;
static OSTime cpu_end;
static OSTime retrace_time;
static OSTime prev_retrace_time;
static OSTime rdp_start;
static OSTime rdp_end;
static OSTime audio_rsp_start;
static OSTime audio_rsp_end;
static OSTime audio_cpu_start;
static OSTime audio_cpu_end;
static float  retrace_ticks;
static float  rsp_shown;
static float  rdp_shown;
static float  audio_rsp_shown;
static float  cpu_shown;
static float  audio_cpu_shown;
static float  unused;
static float  rsp_ticks;
static float  rdp_ticks;
static float  audio_rsp_ticks;
static float  audio_cpu_ticks;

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
    ticks_per_second = ticks;
}

void profiler_reset(void)
{
    rsp_start = rsp_end = cpu_start = cpu_end = retrace_time = prev_retrace_time = rdp_start =
        rdp_end = audio_rsp_start = audio_rsp_end = audio_cpu_start = audio_cpu_end = 0;
    rsp_shown = rdp_shown = audio_rsp_shown = cpu_shown = audio_cpu_shown = unused = 0.0f;
    rsp_ticks = rdp_ticks = audio_rsp_ticks = audio_cpu_ticks = 0.0f;
}

void profiler_mark(unsigned int event)
{
    switch (event) {
        case PROFILER_RSP_RESUME:
            rsp_start = osGetTime();
            break;

        case PROFILER_RSP_END:
            rsp_end = osGetTime();
            rsp_ticks += (float)(rsp_end - rsp_start);
            rdp_start = osGetTime();
            break;

        case PROFILER_RSP_START:
            rsp_ticks = 0.0f;
            rsp_start = osGetTime();
            break;

        case PROFILER_RDP_RESUME:
            if (rdp_start == 0) {
                rdp_start = osGetTime();
            }
            break;

        case PROFILER_RDP_END:
            rdp_end = osGetTime();
            rdp_ticks = rdp_end - rdp_start;
            rdp_start = 0;
            break;

        case PROFILER_RDP_START:
            rdp_ticks = 0.0f;
            rdp_start = osGetTime();
            break;

        case PROFILER_AUDIO_RSP_START:
            audio_rsp_start = osGetTime();
            break;

        case PROFILER_AUDIO_RSP_END:
            audio_rsp_end = osGetTime();
            audio_rsp_ticks += (float)(audio_rsp_end - audio_rsp_start);
            break;

        case PROFILER_CPU_START:
            if (cpu_start == 0) {
                cpu_start = osGetTime();
            }
            break;

        case PROFILER_CPU_END:
            cpu_end = osGetTime();
            cpu_shown = cpu_end - cpu_start;
            audio_cpu_shown = audio_cpu_ticks;
            audio_cpu_ticks = 0.0f;
            cpu_start = 0;
            break;

        case PROFILER_AUDIO_CPU_START:
            audio_cpu_start = osGetTime();
            break;

        case PROFILER_AUDIO_CPU_END:
            audio_cpu_end = osGetTime();
            audio_cpu_ticks += (float)(audio_cpu_end - audio_cpu_start);
            break;

        case PROFILER_RETRACE:
            retrace_time = osGetTime();
            retrace_ticks = retrace_time - prev_retrace_time;
            prev_retrace_time = retrace_time;
            break;

        case PROFILER_TASK_DONE:
            rsp_shown = rsp_ticks;
            rdp_shown = rdp_ticks;
            audio_rsp_shown = audio_rsp_ticks;
            rsp_ticks = rdp_ticks = audio_rsp_ticks = 0.0f;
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

    scale = 240 / retraces_shown;
    gDPPipeSync((*gfxp)++);
    gDPSetCycleType((*gfxp)++, G_CYC_FILL);
    gSPClearGeometryMode((*gfxp)++, G_ZBUFFER);
    gDPSetRenderMode((*gfxp)++, G_RM_OPA_SURF, G_RM_OPA_SURF2);

    first = audio_rsp_shown / retrace_ticks * scale;
    profiler_draw_bar(gfxp, ((GPACK_RGBA5551(120, 0, 0, 1) << 16) | GPACK_RGBA5551(120, 0, 0, 1)),
                      40, first, 0);
    second = rsp_shown / retrace_ticks * scale;
    x = 40 + first;
    profiler_draw_bar(gfxp, ((GPACK_RGBA5551(0, 120, 0, 1) << 16) | GPACK_RGBA5551(0, 120, 0, 1)),
                      x, second, 0);
    third = rdp_shown / retrace_ticks * scale;
    profiler_draw_bar(gfxp, ((GPACK_RGBA5551(0, 0, 120, 1) << 16) | GPACK_RGBA5551(0, 0, 120, 1)),
                      x + second, third, 0);
    second = cpu_shown / retrace_ticks * scale;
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

    for (i = 0; i <= retraces_shown; i++) {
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
