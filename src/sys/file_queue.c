/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/file_queue.h"
#include "sys/rom_file.h"
#include "sys/sys.h"

unsigned char *file_queue_add(FileReq *req)
{
    FileReq **slot = &g_sys->file_reqs_table[g_sys->file_reqs_count++];

    *slot = req;
    return req->data;
}

void file_queue_run(void)
{
    FileReq **slot;
    FileReq *req;
    unsigned char i;

    for (i = 0; i < 8; i++) {
        slot = &g_sys->file_reqs_table[i];
        if (*slot != NULL) {
            req = *slot;

            while (1) {
                if (req->file_id & FILE_REQ_WAIT_SWAP) {
                    while (g_sys->cur_graphics_pool == g_sys->wave_uty_working_graphics_pool) {
                    }
                }

                rom_file_load(req->file_id & FILE_REQ_ID_MASK, req->data);

                if (req->file_id & FILE_REQ_LAST) {
                    break;
                }

                req++;
            }

            *slot = NULL;
        }
    }

    g_sys->file_reqs_count = 0;
}
