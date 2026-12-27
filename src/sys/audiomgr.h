#ifndef SYS_AUDIOMGR_H
#define SYS_AUDIOMGR_H

#include "common.h"
#include "sys/sched.h"

#define QUIT_MSG        32
#define AUDIO_STACKSIZE 0x4000
#if defined(JAPAN_0) || defined(JAPAN_1)
#define AUDIO_DMA_BUF_COUNT 24
#define AUDIO_DMA_BUF_SIZE  0x1000
#else
#define AUDIO_DMA_BUF_COUNT 32
#define AUDIO_DMA_BUF_SIZE  0xC00
#endif

typedef struct AMDMABuffer {
    /* 0x00 */ struct AMDMABuffer *next;
    /* 0x04 */ struct AMDMABuffer *prev;
    /* 0x08 */ unsigned int startAddr;
    /* 0x0C */ unsigned int lastFrame;
    /* 0x10 */ unsigned char *ptr;
} AMDMABuffer;  // size = 0x14

typedef struct AMDMAState {
    /* 0x00 */ unsigned char initialized;
    /* 0x04 */ AMDMABuffer *firstUsed;
    /* 0x08 */ AMDMABuffer *firstFree;
} AMDMAState;  // size = 0xC

typedef struct {
    /* 0x0 */ int outputRate;
    /* 0x4 */ unsigned int framesPerField;
    /* 0x8 */ int maxACMDSize;
} amConfig;  // size = 0xC

typedef union {
    struct {
        /* 0x0 */ short type;
    } gen;

    struct {
        /* 0x0 */ short type;
        /* 0x4 */ struct AudioInfo_s *info;
    } done;

    /* 0x0 */ OSScMsg app;
} AudioMsg;  // size = 0x20

typedef struct AudioInfo_s {
    /* 0x00 */ short *data;
    /* 0x04 */ short frameSamples;
    /* 0x08 */ OSScTask task;
    /* 0x70 */ AudioMsg msg;
} AudioInfo;  // size = 0x90

typedef struct {
    /* 0x0000 */ Acmd *ACMDList[2];
    /* 0x0008 */ AudioInfo *audioInfo[3];
    /* 0x0014 */ unsigned char pad_14[4];
    /* 0x0018 */ OSThread thread;
    /* 0x01C8 */ OSMesgQueue audioFrameMsgQ;
    /* 0x01E0 */ OSMesg audioFrameMsgBuf[64];
    /* 0x02E0 */ OSMesgQueue audioReplyMsgQ;
    /* 0x02F8 */ OSMesg audioReplyMsgBuf[64];
    /* 0x03F8 */ ALGlobals g;
} AMAudioMgr;  // size = 0x448

void amCreateAudioMgr(ALSynConfig *c, int priority, amConfig *amc);

#endif  // SYS_AUDIOMGR_H
