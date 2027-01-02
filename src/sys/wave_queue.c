/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/wave_queue.h"
#include "sys/rom_wave.h"
#include "sys/sys.h"

unsigned char *wave_queue_add(WaveReq *req)
{
    WaveReq **slot = &g_sys->wave_reqs_table[g_sys->wave_reqs_count++];

    *slot = req;
    return req->data;
}

void wave_queue_run(void)
{
    WaveReq **slot;
    WaveReq *req;
    unsigned char i;

    for (i = 0; i < 8; i++) {
        slot = &g_sys->wave_reqs_table[i];
        if (*slot != NULL) {
            req = *slot;

            while (1) {
                if (req->wave_no & WAVE_REQ_WAIT_SWAP) {
                    while (g_sys->cur_graphics_pool == g_sys->wave_uty_working_graphics_pool) {
                    }
                }

                rom_wave_load(req->wave_no & WAVE_REQ_NO_MASK, req->data);

                if (req->wave_no & WAVE_REQ_LAST) {
                    break;
                }

                req++;
            }

            *slot = NULL;
        }
    }

    g_sys->wave_reqs_count = 0;
}
