#ifndef SYS_WAVE_QUEUE_H
#define SYS_WAVE_QUEUE_H

#include "common.h"

#define WAVE_REQ_WAIT_SWAP 0x20000000
#define WAVE_REQ_LAST      0x40000000
#define WAVE_REQ_NO_MASK   0x0FFFFFFF

typedef struct WaveReq {
    /* 0x00 */ int wave_no;
    /* 0x04 */ unsigned char *data;
} WaveReq;  // size = 0x8

unsigned char *wave_queue_add(WaveReq *req);
void wave_queue_run(void);

#endif  // SYS_WAVE_QUEUE_H
