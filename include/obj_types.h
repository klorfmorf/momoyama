#ifndef OBJ_TYPES_H
#define OBJ_TYPES_H

#include "common.h"

#define ANI_FG_LOOP   0x01
#define ANI_FG_END    0x02
#define ANI_FG_LOOPED 0x04
#define ANI_FG_TALK   0x08
#define ANI_FG_TALK_2 0x10
#define ANI_FG_SHADOW 0x20

typedef struct LoadedFile {
    /* 0x00 */ unsigned short file_id;
    /* 0x04 */ int data;
} LoadedFile;  // size = 0x8

typedef struct Obj {
    /* 0x00 */ struct Obj *next;
    /* 0x04 */ unsigned char kind;
    /* 0x05 */ unsigned char pri;
    /* 0x06 */ unsigned short s_pri;
} Obj;  // size = 0x8

struct Task;
struct ObjSolid;
struct ObjSprite;

typedef union WorkBuf {
    float fl;
    int i;
    unsigned int u;
    void *p;
    struct Task *task;
    struct ObjSolid *obj;
    struct ObjSprite *sprite;
    Gfx *gfx;
    short h[2];
    unsigned short hu[2];
    signed char sb[4];
    unsigned char b[4];

    struct {
        short h0, h1;
    };

    struct {
        unsigned short hu0, hu1;
    };

    struct {
        signed char sb0, sb1, sb2, sb3;
    };

    struct {
        unsigned char b0, b1, b2, b3;
    };
} WorkBuf;  // size = 0x4

typedef struct ObjSolid {
    /* 0x00 */ Obj header;
    /* 0x08 */ float tx, ty, tz;
    /* 0x14 */ unsigned short rx, ry, rz;
    /* 0x1C */ float sx, sy, sz;
    /* 0x28 */ float time;
    /* 0x2C */ unsigned int AModel;
    /* 0x30 */ Gfx *init_glist;
    /* 0x34 */ LoadedFile SegWave[6];
    /* 0x64 */ unsigned char hidden;
    /* 0x65 */ signed char cull;
    /* 0x68 */ float cull_size[2];
    /* 0x70 */ float blend;
    /* 0x74 */ struct ObjSolid *sibling;
    /* 0x78 */ struct ObjSolid *child;

    /* 0x7C */ unsigned char ani_fg;
    /* 0x7E */ unsigned short ani_tm;
    /* 0x80 */ WorkBuf work[6];
} ObjSolid;  // size = 0x98

typedef void (*TaskFunc)();

typedef struct Task Task;

#define OBJ_SET_POS(obj, x, y, z)  ((obj)->tx = (x), (obj)->ty = (y), (obj)->tz = (z))
#define OBJ_SET_ROT(obj, x, y)     ((obj)->rx = (x), (obj)->ry = (y))
#define OBJ_SET_ROT3(obj, x, y, z) ((obj)->rx = (x), (obj)->ry = (y), (obj)->rz = (z))

#endif  // OBJ_TYPES_H
