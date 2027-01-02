/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "sys/main.h"
#include "memory_map.h"
#include "sys/anime.h"
#include "sys/wave_queue.h"
#include "sys/game_step.h"
#include "sys/gfx_data.h"
#include "sys/gfx_stack.h"
#include "sys/joypad.h"
#include "sys/obj.h"
#include "sys/obj_sort.h"
#include "sys/pak.h"
#include "sys/profiler.h"
#include "sys/rom_wave.h"
#include "sys/scenario.h"
#include "sys/sched.h"
#include "sys/sd_main.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/vpak.h"
#include "sys/window.h"
#include "waves/enums.h"

#ifdef EUROPE
extern s32 osViClock;

#define RESET_WIPE_SPEED 12
#else
#define RESET_WIPE_SPEED 10
#endif

// clang-format off

// <<<<< data >>>>>
OSMesg g_main_step_msg = NULL;

int g_main_step_retraces = 0;

int g_main_gfx_busy = 0;

int g_main_retraces_since_frame = 0;

int g_main_building_frame = 0;

int g_main_frames_ready = 0;

int g_main_stepping = 0;

unsigned short g_main_resetting = 0;

unsigned short g_main_reset_retraces = 0;

unsigned short g_main_reset_frames = 0;

// <<<<< bss >>>>>
unsigned long long g_main_boot_stack[0x2000 / sizeof(unsigned long long)];
OSThread           g_main_idle_thread;
unsigned long long g_main_idle_stack[0x4000 / sizeof(unsigned long long)];
OSThread           g_main_event_thread;
unsigned long long g_main_event_stack[0x4000 / sizeof(unsigned long long)];
OSThread           g_main_game_thread;
unsigned long long g_main_game_stack[0x2000 / sizeof(unsigned long long)];
OSMesgQueue        g_main_pi_queue;
OSMesg             g_main_pi_msgs[0xC8];
OSMesgQueue        g_main_dma_queue;
OSMesg             g_main_dma_msgs[1];
OSMesgQueue        g_main_sched_queue;
OSMesg             g_main_sched_msgs[8];
OSMesgQueue        g_main_step_queue;
OSMesg             g_main_step_msgs[1];
OSScMsg            g_main_gfx_done_msgs[2];
OSScTask           g_main_gfx_tasks[2];
OSSched            g_main_sched;
unsigned long long g_main_sched_stack[0x2000 / sizeof(unsigned long long)];
OSMesgQueue       *g_main_sched_cmd_queue;

// clang-format on

void main_boot(void)
{
#ifdef EUROPE
    osTvType = OS_TV_PAL;
    osViClock = VI_PAL_CLOCK;
#endif

    osInitialize();
    osCreateThread(&g_main_idle_thread, 1, main_idle_thread, NULL, &g_main_event_thread, 9);
    osStartThread(&g_main_idle_thread);
}

void main_idle_thread(void *arg)
{
    osCreatePiManager(OS_PRIORITY_PIMGR, &g_main_pi_queue, g_main_pi_msgs, 0xC8);
    osCreateThread(&g_main_event_thread, 3, main_event_thread, arg, &g_main_game_thread, 0xA);
    osStartThread(&g_main_event_thread);
    osCreateThread(&g_main_game_thread, 4, main_game_thread, arg, &g_main_pi_queue, 9);
    osStartThread(&g_main_game_thread);
    osSetThreadPri(NULL, 0);

    while (1) {
    }
}

void main_event_thread(void *arg)
{
    OSScClient client;
    OSScMsg *msg = NULL;
    unsigned int delay = 0x300000;
    int i;
    unsigned char *p;
    int retraces;

    sys_init();
#ifndef EUROPE
    PRINTF(("SYSDW = %0x\n", g_sys));
#endif

#ifndef JAPAN_0
    rom_wave_unmap_all();

#endif

    main_init_gfx_tasks(g_main_gfx_tasks, g_main_gfx_done_msgs, (u64 *)gspF3DEX_fifoTextStart,
                        (u64 *)gspF3DEX_fifoDataStart, 0x8000);

    osCreateMesgQueue(&g_main_dma_queue, g_main_dma_msgs, 1);
    osCreateMesgQueue(&g_main_sched_queue, g_main_sched_msgs, 8);
    osCreateMesgQueue(&g_main_step_queue, g_main_step_msgs, 1);

    rom_wave_load(WAVE_FRAME_BUFS, g_frame_bufs);
    rom_wave_load(WAVE_WAVE_UTY_BUF, g_wave_uty_buf);
#ifndef EUROPE
    PRINTF(("DEBUG code[%p]-[%p]\n", g_frame_bufs, g_wave_uty_buf));
#endif

#ifdef PROFILER
    profiler_reset();
#endif

#if defined(JAPAN_0) || defined(JAPAN_1)
    osCreateScheduler(&g_main_sched, g_main_sched_stack + 0x2000 / sizeof(unsigned long long), 13,
                      OS_VI_NTSC_LAF1, 1);
#elif defined(EUROPE)
    osCreateScheduler(&g_main_sched, g_main_sched_stack + 0x2000 / sizeof(unsigned long long), 13,
                      OS_VI_FPAL_LAN1, 1);
#else
    if (osTvType == OS_TV_MPAL) {
        osCreateScheduler(&g_main_sched, g_main_sched_stack + 0x2000 / sizeof(unsigned long long),
                          13, OS_VI_MPAL_LAN1, 1);
    } else {
        osCreateScheduler(&g_main_sched, g_main_sched_stack + 0x2000 / sizeof(unsigned long long),
                          13, OS_VI_NTSC_LAN1, 1);
    }
#endif

    g_sys->clear_depth_buf = 1;
    g_sys->retraces_per_game_step = 2;
    g_sys->cur_graphics_pool = 0;
    g_sys->frames_elapsed = 0;
    g_sys->cur_frame_buf = 1;
    g_sys->disable_graphics_tasks = 0;

    osScAddClient(&g_main_sched, &client, &g_main_sched_queue);
    g_main_sched_cmd_queue = osScGetCmdQ(&g_main_sched);

    osViSetSpecialFeatures(OS_VI_GAMMA_OFF | OS_VI_GAMMA_DITHER_OFF | OS_VI_DIVOT_ON
                           | OS_VI_DITHER_FILTER_ON);

    joypad_init();

    PRINTF(("SOUND 1\n"));

    while (--delay != 0) {
    }

    SdSysInit();

    delay = 0x2FFFFF;
wait:

    if (--delay != 0) {
        goto wait;
    }

    PRINTF(("SOUND 2\n"));

    g_sys_real.pak_status = pak_start();
    if (g_sys_real.pak_status != 0 || pak_recheck() != 0 || pak_find_file() != 0
        || pak_read_file_state() != 0 || pak_read_header(g_pak_header) != 0) {
        p = g_pak_header;
        i = 0;
        while (i < (int)sizeof(ContPakHeader)) {
            *p++ = 0;
            i++;
        }
    }

#ifdef EUROPE
    osViSetYScale(0.832f);
#endif

    while (1) {
        osRecvMesg(&g_main_sched_queue, (OSMesg *)&msg, OS_MESG_BLOCK);

        switch (msg->type) {
            case 0:
                break;

            case OS_SC_RETRACE_MSG:
                g_sys_real.retrace_count++;

                retraces = g_main_retraces_since_frame;
                g_main_retraces_since_frame = retraces + 1;

                if (g_main_resetting == 0) {
                    g_main_step_retraces++;
                    if (g_main_step_retraces >= g_sys->retraces_per_game_step
                        && g_main_stepping == 0) {
                        osSendMesg(&g_main_step_queue, &g_main_step_msg, OS_MESG_NOBLOCK);
                        g_main_step_retraces = 0;
                    }
                } else {
                    main_draw_reset_wipe();
                }
                break;

            case OS_SC_DONE_MSG:
                g_main_gfx_busy = 0;

                if (g_main_resetting == 0 && g_main_building_frame == 0) {
                    main_submit_gfx_task();
                }
                break;

            case OS_SC_PRE_NMI_MSG:
                SdSet2(SD_FADE_OUT_SLOW_2);
                g_main_frames_ready = 0;
                g_main_resetting = 1;
                break;
        }
    }
}

void main_submit_gfx_task(void)
{
    OSScTask *task;

    if (g_sys->disable_graphics_tasks == 0 && g_main_frames_ready != 0) {
        task = &g_main_gfx_tasks[g_sys->cur_graphics_pool];
        task->frame_buf = g_frame_bufs[g_sys->cur_frame_buf];
        g_main_gfx_busy = 1;
        g_main_frames_ready = 0;
        g_main_retraces_since_frame = 0;
        g_sys->cur_graphics_pool ^= 1;
        g_sys->frames_elapsed++;

        g_sys->cur_frame_buf++;
        if (g_sys->cur_frame_buf >= 3) {
            g_sys->cur_frame_buf = 0;
        }

        osSendMesg(osScGetInterruptQ(&g_main_sched), task, OS_MESG_BLOCK);
    }
}

void main_game_thread(void *arg)
{
    short i;

    while (1) {
        osRecvMesg(&g_main_step_queue, &g_main_step_msg, OS_MESG_BLOCK);
        g_main_stepping = 1;
        g_main_building_frame = 1;
        PROFILER_MARK(PROFILER_CPU_START);
        osContStartReadData(&g_joypad_si_queue);
        g_glistp = (Gfx *)&g_sys->graphics_buf[g_sys->cur_graphics_pool];
        main_set_segments();
        main_init_render_state();

        if (g_sys->clear_depth_buf != 0) {
            main_clear_depth_buf();
        }

        main_clear_frame_buf();
        joypad_update();
        game_step_main();

        if (g_sys->dont_process_draw_lists == 0) {
            obj_sort_clear_layers(g_sys->layers);
            obj_sort_collect_objs(g_sys->layers);
            anime_init_frame();

            if (g_sys_real.culling_disabled == 0) {
                obj_sort_cull_solids();
            }

            for (i = 0; i < LAYER_MAX; i++) {
                obj_sort_layer(&g_sys->layers[i]);
                obj_draw_layer(&g_sys->layers[i]);
            }

            main_init_render_state();
            string_draw_all();
            window_draw_all();
            scenario_draw();
            vpak_update();
        }

#ifdef PROFILER
        main_init_render_state();
        profiler_draw(&g_glistp);
        profiler_mark(PROFILER_CPU_END);
#endif

        main_end_frame();
        g_main_building_frame = 0;
        g_rom_busy = 1;
        wave_queue_run();
        g_rom_busy = 0;
        g_sys->game_loops_count++;
        g_main_stepping = 0;
    }
}

void main_draw_reset_wipe(void)
{
    unsigned short x;

#ifdef EUROPE
    if (g_main_reset_retraces < 15) {
#else
    if (g_main_reset_retraces < 18) {
#endif
        g_main_reset_retraces++;

        if ((g_main_gfx_busy | g_main_stepping) == 0) {
            if (g_main_reset_frames == 0) {
                switch (g_sys->cur_frame_buf) {
                    case 0:
                        sys_copy_mem(g_frame_bufs[0], g_frame_bufs[1], sizeof(g_frame_bufs[0]));
                        sys_copy_mem(g_frame_bufs[0], g_frame_bufs[2], sizeof(g_frame_bufs[0]));
                        break;

                    case 1:
                        sys_copy_mem(g_frame_bufs[1], g_frame_bufs[0], sizeof(g_frame_bufs[0]));
                        sys_copy_mem(g_frame_bufs[1], g_frame_bufs[2], sizeof(g_frame_bufs[0]));
                        break;

                    case 2:
                        sys_copy_mem(g_frame_bufs[2], g_frame_bufs[0], sizeof(g_frame_bufs[0]));
                        sys_copy_mem(g_frame_bufs[2], g_frame_bufs[1], sizeof(g_frame_bufs[0]));
                        break;
                }
            }

            g_main_reset_frames++;
#ifdef EUROPE
            g_main_reset_frames++;
#endif
            g_glistp = (Gfx *)&g_sys->graphics_buf[g_sys->cur_graphics_pool];
            main_set_segments();
            main_init_render_state();

            gDPSetScissor(g_glistp++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
            gDPPipeSync(g_glistp++);
            gDPSetCycleType(g_glistp++, G_CYC_FILL);
            gDPSetColorImage(g_glistp++, G_IM_FMT_RGBA, g_sys->frame_buf_bits_per_pixel,
                             SCREEN_WIDTH, OS_K0_TO_PHYSICAL(g_frame_bufs[g_sys->cur_frame_buf]));
            gDPSetFillColor(g_glistp++,
                            GPACK_RGBA5551(0, 0, 0, 1) << 16 | GPACK_RGBA5551(0, 0, 0, 1));

            x = g_main_reset_frames * RESET_WIPE_SPEED;
            if (x >= SCREEN_WIDTH / 2) {
                x = SCREEN_WIDTH / 2;
            }

            gDPFillRectangle(g_glistp++, 0, 0, x, SCREEN_HEIGHT - 1);
            x = SCREEN_WIDTH - g_main_reset_frames * RESET_WIPE_SPEED;
            if (x >= SCREEN_WIDTH) {
                x = SCREEN_WIDTH - 1;
            }
            if (x < SCREEN_WIDTH / 2 + 1) {
                x = SCREEN_WIDTH / 2;
            }

            gDPFillRectangle(g_glistp++, x, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);
            x = g_main_reset_frames * RESET_WIPE_SPEED;
            if (x >= 118) {
                x = 118;
            }

            gDPFillRectangle(g_glistp++, 0, 0, SCREEN_WIDTH - 1, x);
            x = SCREEN_HEIGHT - g_main_reset_frames * RESET_WIPE_SPEED;
            if (x >= SCREEN_HEIGHT) {
                x = SCREEN_HEIGHT - 1;
            }
            if (x < 123) {
                x = 122;
            }

            gDPFillRectangle(g_glistp++, 0, x, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);
            gDPPipeSync(g_glistp++);
            main_end_frame();
            main_submit_gfx_task();
            g_main_gfx_busy = 0;
        }

#ifdef EUROPE
    } else {
        osViSetMode(&osViModeTable[OS_VI_PAL_LAN1]);
        osViSetYScale(1.0f);
        osViBlack(TRUE);
        osWritebackDCacheAll();
        SdSet2(SD_ALL_OFF);
        g_sys->fill_color_red = 0;
        g_sys->fill_color_green = 0;
        g_sys->fill_color_blue = 0;

        if (vpak_init(0) == 0) {
            vpak_action(0, VPAK_STOP, 0);
        }
    }
#else
        if (g_main_reset_frames == 17) {
            osViSetYScale(1.0f);
            SdSet2(SD_ALL_OFF);
            g_sys->fill_color_red = 0;
            g_sys->fill_color_green = 0;
            g_sys->fill_color_blue = 0;

#if !defined(JAPAN_0) && !defined(JAPAN_1)
            if (vpak_init(0) == 0) {
                vpak_action(0, VPAK_STOP, 0);
            }
#endif
        }
    }
#endif
}

void main_set_segments(void)
{
    gSPSegment(g_glistp++, 0, 0);
    gSPSegment(g_glistp++, 1, OS_K0_TO_PHYSICAL(g_depth_buf));
    gSPSegment(g_glistp++, 2, OS_K0_TO_PHYSICAL(g_frame_bufs[g_sys->cur_frame_buf]));
    gSPSegment(g_glistp++, 4, OS_K0_TO_PHYSICAL(&g_sys->graphics_buf[g_sys->cur_graphics_pool]));
    gSPSegment(g_glistp++, 5, OS_K0_TO_PHYSICAL(g_ascii_buf));
    gSPSegment(g_glistp++, 6, 0x325800);
    gSPSegment(g_glistp++, 9, 0x325800);
}

void main_init_render_state(void)
{
    gSPDisplayList(g_glistp++, g_gfx_data_screen_init_dl);
}

void main_end_frame(void)
{
    OSScTask *task;

    gDPFullSync(g_glistp++);
    gSPEndDisplayList(g_glistp++);
    osWritebackDCache(&g_sys->graphics_buf[g_sys->cur_graphics_pool], sizeof(Dynamic));

    task = &g_main_gfx_tasks[g_sys->cur_graphics_pool];
    task->list.t.data_ptr = (unsigned long long *)&g_sys->graphics_buf[g_sys->cur_graphics_pool];
    task->list.t.data_size =
        (g_glistp - (Gfx *)&g_sys->graphics_buf[g_sys->cur_graphics_pool]) * sizeof(Gfx);
    task->list.t.ucode_boot_size = (unsigned int)rspbootTextEnd - (unsigned int)rspbootTextStart;
    task->list.t.output_buff = g_rsp_output;
    task->list.t.output_buff_size = (unsigned long long *)((unsigned int)g_rsp_output + 0x2380);
    task->flags = OS_SC_NEEDS_RDP | OS_SC_NEEDS_RSP | OS_SC_LAST_TASK | OS_SC_SWAPBUFFER;
    g_main_frames_ready++;

    if (g_main_gfx_busy == 0) {
        main_submit_gfx_task();
    }
}

void main_clear_frame_buf(void)
{
    gDPPipeSync(g_glistp++);
    gDPSetCycleType(g_glistp++, G_CYC_FILL);
    gDPSetColorImage(g_glistp++, G_IM_FMT_RGBA, g_sys->frame_buf_bits_per_pixel, SCREEN_WIDTH,
                     OS_K0_TO_PHYSICAL(g_frame_bufs[g_sys->cur_frame_buf]));
    gDPSetFillColor(g_glistp++,
                    GPACK_RGBA5551(g_sys->fill_color_red, g_sys->fill_color_green,
                                   g_sys->fill_color_blue, g_sys->fill_color_alpha)
                            << 16
                        | GPACK_RGBA5551(g_sys->fill_color_red, g_sys->fill_color_green,
                                         g_sys->fill_color_blue, g_sys->fill_color_alpha));
    gDPFillRectangle(g_glistp++, 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);
    gDPPipeSync(g_glistp++);
    gDPSetCycleType(g_glistp++, G_CYC_1CYCLE);
}

void main_clear_depth_buf(void)
{
    gSPDisplayList(g_glistp++, g_gfx_data_clear_depth_dl);
}

void main_read_rom(unsigned int rom, void *dst, int size)
{
    unsigned short i = 0x1000;
    OSIoMesg io;
    OSMesg msg = NULL;

    osInvalDCache(dst, size);
    osInvalICache(dst, size);
    osPiStartDma(&io, 0, 0, rom, dst, size, &g_main_dma_queue);
    osRecvMesg(&g_main_dma_queue, &msg, OS_MESG_BLOCK);
    while (i--) {
    }
}

void main_init_gfx_tasks(OSScTask *task, OSScMsg *msg, unsigned long long *ucode,
                         unsigned long long *ucode_data, int done)
{
    int i;

    for (i = 0; i != 2; i++) {
        task->frame_buf = g_frame_bufs[i];
        task->next = NULL;
        task->state = 0;
        task->flags = 0;
        task->list.t.type = M_GFXTASK;
        task->list.t.flags = OS_TASK_DP_WAIT;
        task->list.t.ucode_boot = (u64 *)rspbootTextStart;
        task->list.t.ucode_boot_size = 0;
        task->list.t.ucode = ucode;
        task->list.t.ucode_size = SP_UCODE_SIZE;
        task->list.t.ucode_data = ucode_data;
        task->list.t.ucode_data_size = SP_UCODE_DATA_SIZE;
        task->list.t.dram_stack = g_gfx_stack_rsp_dram_stack;
        task->list.t.dram_stack_size = SP_DRAM_STACK_SIZE8;
        task->list.t.output_buff = g_rsp_output;
        task->list.t.output_buff_size = NULL;
        task->list.t.data_ptr = NULL;
        task->list.t.data_size = 0;
        task->list.t.yield_data_ptr = g_rsp_yield_data;
        task->list.t.yield_data_size = OS_YIELD_DATA_SIZE;
        task->msgQ = &g_main_sched_queue;
        task->msg = &msg[i];
        task++;
    }

    if (done) {
        msg[0].type = OS_SC_DONE_MSG;
        msg[1].type = OS_SC_DONE_MSG;
    } else {
        msg[0].type = 0;
        msg[1].type = 0;
    }
}
