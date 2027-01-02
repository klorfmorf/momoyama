#ifndef SYS_MAIN_H
#define SYS_MAIN_H

#include "common.h"
#include "sys/sched.h"

void main_boot(void);
void main_idle_thread(void *arg);
void main_event_thread(void *arg);
void main_submit_gfx_task(void);
void main_game_thread(void *arg);
void main_draw_reset_wipe(void);
void main_set_segments(void);
void main_init_render_state(void);
void main_end_frame(void);
void main_clear_frame_buf(void);
void main_clear_depth_buf(void);
void main_read_rom(unsigned int rom, void *dst, int size);
void main_init_gfx_tasks(OSScTask *task, OSScMsg *msg, unsigned long long *ucode,
                         unsigned long long *ucode_data, int done);

extern int g_main_gfx_busy;
extern int g_main_retraces_since_frame;
extern unsigned long long g_main_boot_stack[0x2000 / sizeof(unsigned long long)];
extern OSThread g_main_idle_thread;
extern OSSched g_main_sched;
extern OSMesgQueue *g_main_sched_cmd_queue;

#endif  // SYS_MAIN_H
