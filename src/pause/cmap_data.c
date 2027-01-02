/*
 * Author: Masahiro Yamamoto
 */

#include "pause/cmap_data.h"
#include "bomber/bomber.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/pause_uni/pause_uni.h"

// clang-format off

// <<<<< data >>>>>
#if defined(JAPAN_0) || defined(JAPAN_1)
CmapCastle g_cmap_data_list[5] = {
    { 3, { 0x003, 0x002, 0x123, 0x111, 0x112, 0x113 }, 2, 0,  // 大江戸城
      {
          { 10, (int)g_pause_uni_anim_324, { 0x0B1, 0x0BF } },  // 1F
          { 12, (int)g_pause_uni_anim_70C, { 0x0B2, 0x0BF } },  // 2F
          { 3, (int)g_pause_uni_anim_80C, { 0x0B3, 0x0BF } },  // 3F
      } },
    { 4, { 0x003, 0x012, 0x030, 0x01E, 0x03D, 0x113 }, 3, 0,  // おもちゃ城
      {
          { 1, (int)g_pause_uni_anim_1010, { 0x0BB, 0x0B1 } },  // B1
          { 13, (int)g_pause_uni_anim_C04, { 0x0B1, 0x0BF } },  // 1F
          { 11, (int)g_pause_uni_anim_F88, { 0x0B2, 0x0BF } },  // 2F
          { 1, (int)g_pause_uni_anim_FD8, { 0x0B3, 0x0BF } },  // 3F
      } },
    { 4, { 0x003, 0x020, 0x03B, 0x056, 0x036, 0x113 }, 3, 2,  // てんぷる城
      {
          { 6, (int)g_pause_uni_anim_1300, { 0x11D, 0x11F } },  // 西寺
          { 9, (int)g_pause_uni_anim_1710, { 0x11E, 0x11F } },  // 東寺
          { 7, (int)g_pause_uni_anim_1A60, { 0x0F2, 0x11F } },  // 中寺
          { 3, (int)g_pause_uni_anim_1B68, { 0x11C, 0x11F } },  // 北寺
      } },
    { 4, { 0x002, 0x068, 0x0A1, 0x02C, 0x035, 0x03B, 0x113 }, 3, 1,  // サブまりん城
      {
          { 1, (int)g_pause_uni_anim_1BB4, { 0x0B1, 0x0BF } },  // 1F
          { 9, (int)g_pause_uni_anim_1E3C, { 0x0B2, 0x0BF } },  // 2F
          { 14, (int)g_pause_uni_anim_2534, { 0x0B3, 0x0BF } },  // 3F
          { 2, (int)g_pause_uni_anim_25EC, { 0x0B4, 0x0BF } },  // 4F
      } },
    { 2, { 0x07D, 0x08E, 0x0AF, 0x096, 0x063, 0x086, 0x113 }, 0, 4,  // ミュージカル城
      {
          { 5, (int)g_pause_uni_anim_3404, { 0x0BB, 0x0B1 } },  // B1
          { 21, (int)g_pause_uni_anim_3210, { 0x0B1, 0x0BF } },  // 1F
      } },
};
#else
CmapCastle g_cmap_data_list[5] = {
    { 3, " Transformed Oedo\x01        Castle", 2, 0,
      {
          { 10, (int)g_pause_uni_anim_324, " 1F" },
          { 12, (int)g_pause_uni_anim_70C, " 2F" },
          { 3, (int)g_pause_uni_anim_80C, " 3F" },
      } },
    { 4, "      Ghost Toys\x01        Castle", 3, 0,
      {
          { 1, (int)g_pause_uni_anim_1010, " B1" },
          { 13, (int)g_pause_uni_anim_C04, " 1F" },
          { 11, (int)g_pause_uni_anim_F88, " 2F" },
          { 1, (int)g_pause_uni_anim_FD8, " 3F" },
      } },
    { 4, "  Festival Temple\x01        Castle", 3, 2,
      {
          { 6, (int)g_pause_uni_anim_1300, "  E" },
          { 9, (int)g_pause_uni_anim_1710, "  W" },
          { 7, (int)g_pause_uni_anim_1A60, "  S" },
          { 3, (int)g_pause_uni_anim_1B68, "  N" },
      } },
    { 4, "Gourmet Submarine\x01        Castle", 3, 1,
      {
          { 1, (int)g_pause_uni_anim_1BB4, " 1F" },
          { 9, (int)g_pause_uni_anim_1E3C, " 2F" },
          { 14, (int)g_pause_uni_anim_2534, " 3F" },
          { 2, (int)g_pause_uni_anim_25EC, " 4F" },
      } },
    { 2, "  Gorgeous Musical\x01        Castle", 0, 4,
      {
          { 5, (int)g_pause_uni_anim_3404, " B1" },
          { 21, (int)g_pause_uni_anim_3210, " 1F" },
      } },
};
#endif

Gfx g_cmap_data_color_cmd[] = { gsDPSetPrimColor(0, 0, 0, 0, 255, 255) };
// clang-format on

FontChar *cmap_data_get_floor_name(int castle, int floor)
{
    return g_cmap_data_list[castle].floors[floor].name;
}

FontChar *cmap_data_get_castle_name(int castle)
{
    return g_cmap_data_list[castle].name;
}

unsigned char cmap_data_get_floor_count(int castle)
{
    return g_cmap_data_list[castle].floor_count;
}

int cmap_data_get_mark_floor(int castle)
{
    return g_cmap_data_list[castle].mark_floor;
}

int cmap_data_get_mark_room(int castle)
{
    return g_cmap_data_list[castle].mark_room;
}

unsigned char cmap_data_get_room_count(int castle, int floor)
{
    if (floor >= g_cmap_data_list[castle].floor_count) {
        return 0;
    }

    return g_cmap_data_list[castle].floors[floor].count;
}

void cmap_data_reset_color(Gfx *gfx)
{
    int i;

    if (gfx != NULL) {
        for (i = 0; i < 2; i++) {
            ((unsigned int *)gfx)[i] = ((unsigned int *)g_cmap_data_color_cmd)[i];
        }
    }
}

int cmap_data_is_color(Gfx *gfx)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (((unsigned int *)gfx)[i] != ((unsigned int *)g_cmap_data_color_cmd)[i]) {
            return 0;
        }
    }

    return 1;
}

Gfx *cmap_data_find_color(int castle, int floor, int room)
{
    CmapFloorObj *obj =
        (CmapFloorObj *)GetAddress(g_cmap_data_list[castle].floors[floor].obj, WAVE_PAUSE_UNI);
    int *item = (int *)GetAddress(obj->rooms[room], WAVE_PAUSE_UNI);
    Gfx *gfx = (Gfx *)GetAddress(*item, WAVE_PAUSE_UNI);
    int i = 0;

    while (!cmap_data_is_color(&gfx[i])) {
        i++;
    }

    return &gfx[i];
}

void cmap_data_hide_unvisited(int obj, int count, unsigned char *bits)
{
    CmapFloorObj *floor;
    int byte;
    int i;
    unsigned char bit = 1;

    floor = (CmapFloorObj *)GetAddress(obj, WAVE_PAUSE_UNI);
    byte = 0;

    for (i = 0; i < count; i++) {
        if (!(bits[byte] & bit)) {
            floor->rooms[i] = 0;
        }

        bit <<= 1;

        if (bit == 0) {
            bit = 1;
            byte++;
        }
    }
}

int cmap_data_get_floor_model(int castle, int floor, unsigned char *bits)
{
    int obj = g_cmap_data_list[castle].floors[floor].obj;

    cmap_data_hide_unvisited(obj, g_cmap_data_list[castle].floors[floor].count, bits);
    return obj;
}
