#ifndef PAUSE_CMAP_DATA_H
#define PAUSE_CMAP_DATA_H

#include "common.h"
#include "bomber/bomber.h"
#include "sys/yamamoto.h"

typedef struct CmapFloor {
    /* 0x00 */ unsigned char count;
    /* 0x04 */ int obj;
#if defined(JAPAN_0) || defined(JAPAN_1)
    FontChar name[4];
#else
    /* 0x08 */ FontChar *name;
#endif
} CmapFloor;  // size = 0xC, JP 0x10

typedef struct CmapCastle {
    /* 0x00 */ unsigned char floor_count;
#if defined(JAPAN_0) || defined(JAPAN_1)
    FontChar name[10];
#else
    /* 0x04 */ FontChar *name;
#endif
    /* 0x08 */ signed char mark_floor;
    /* 0x09 */ signed char mark_room;
    /* 0x0C */ CmapFloor floors[6];
} CmapCastle;  // size = 0x54, JP 0x78

typedef struct CmapFloorObj {
    /* 0x00 */ int unk_00;
    /* 0x04 */ int unk_04;
    /* 0x08 */ int rooms[1];
} CmapFloorObj;  // size = 0xC

FontChar *cmap_data_get_floor_name(int castle, int floor);
FontChar *cmap_data_get_castle_name(int castle);
unsigned char cmap_data_get_floor_count(int castle);
int cmap_data_get_mark_floor(int castle);
int cmap_data_get_mark_room(int castle);
unsigned char cmap_data_get_room_count(int castle, int floor);
void cmap_data_reset_color(Gfx *gfx);
int cmap_data_is_color(Gfx *gfx);
Gfx *cmap_data_find_color(int castle, int floor, int room);
void cmap_data_hide_unvisited(int obj, int count, unsigned char *bits);
int cmap_data_get_floor_model(int castle, int floor, unsigned char *bits);

#endif  // PAUSE_CMAP_DATA_H
