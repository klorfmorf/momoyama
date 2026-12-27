#ifndef SYS_SCHED_H
#define SYS_SCHED_H

#include "common.h"

#define OS_SC_RETRACE_MSG   1
#define OS_SC_DONE_MSG      2
#define OS_SC_PRE_NMI_MSG   4
#define OS_SC_MAX_MESGS     8

#define OS_SC_NEEDS_RDP     0x0001
#define OS_SC_NEEDS_RSP     0x0002
#define OS_SC_DRAM_DLIST    0x0004
#define OS_SC_PARALLEL_TASK 0x0010
#define OS_SC_LAST_TASK     0x0020
#define OS_SC_SWAPBUFFER    0x0040
#define OS_SC_RCP_MASK      0x0003
#define OS_SC_TYPE_MASK     0x0007

typedef struct {
    /* 0x00 */ short type;
    /* 0x02 */ char misc[30];
} OSScMsg;  // size = 0x20

typedef struct OSScTask_s {
    /* 0x00 */ struct OSScTask_s *next;
    /* 0x04 */ unsigned int state;
    /* 0x08 */ unsigned int flags;
    /* 0x0C */ void *frame_buf;
    /* 0x10 */ OSTask list;
    /* 0x50 */ OSMesgQueue *msgQ;
    /* 0x54 */ OSMesg msg;
    /* 0x58 */ OSTime startTime;
    /* 0x60 */ OSTime totalTime;
} OSScTask;  // size = 0x68

typedef struct SCClient_s {
    /* 0x00 */ struct SCClient_s *next;
    /* 0x04 */ OSMesgQueue *msgQ;
} OSScClient;  // size = 0x8

typedef struct {
    /* 0x000 */ OSScMsg retraceMsg;
    /* 0x020 */ OSScMsg prenmiMsg;
    /* 0x040 */ OSMesgQueue interruptQ;
    /* 0x058 */ OSMesg intBuf[OS_SC_MAX_MESGS];
    /* 0x078 */ OSMesgQueue cmdQ;
    /* 0x090 */ OSMesg cmdMsgBuf[OS_SC_MAX_MESGS];
    /* 0x0B0 */ OSMesgQueue unknownQ;
    /* 0x0C8 */ OSMesg unknownBuf[OS_SC_MAX_MESGS];
    /* 0x0E8 */ OSThread thread;
    /* 0x298 */ OSScClient *clientList;
    /* 0x29C */ OSScTask *audioListHead;
    /* 0x2A0 */ OSScTask *gfxListHead;
    /* 0x2A4 */ OSScTask *audioListTail;
    /* 0x2A8 */ OSScTask *gfxListTail;
    /* 0x2AC */ OSScTask *curRSPTask;
    /* 0x2B0 */ OSScTask *curRDPTask;
    /* 0x2B4 */ unsigned int frameCount;
    /* 0x2B8 */ int doAudio;
} OSSched;  // size = 0x2C0

void osCreateScheduler(OSSched *sc, void *stack, OSPri priority, u8 mode, u8 numFields);
void osScAddClient(OSSched *sc, OSScClient *c, OSMesgQueue *msgQ);
void osScRemoveClient(OSSched *sc, OSScClient *c);
OSMesgQueue *osScGetCmdQ(OSSched *sc);
OSMesgQueue *osScGetUnknownQ(OSSched *sc);
OSMesgQueue *osScGetInterruptQ(OSSched *sc);
OSScTask *__scTaskReady(OSScTask *t);
#ifdef EUROPE
void SetViMode(void);
#endif

#endif  // SYS_SCHED_H
