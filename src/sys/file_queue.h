#ifndef SYS_FILE_QUEUE_H
#define SYS_FILE_QUEUE_H

#include "common.h"

#define FILE_REQ_WAIT_SWAP 0x20000000
#define FILE_REQ_LAST      0x40000000
#define FILE_REQ_ID_MASK   0x0FFFFFFF

typedef struct FileReq {
    /* 0x00 */ int file_id;
    /* 0x04 */ unsigned char *data;
} FileReq;  // size = 0x8

unsigned char *file_queue_add(FileReq *req);
void file_queue_run(void);

#endif  // SYS_FILE_QUEUE_H
