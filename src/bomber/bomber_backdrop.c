/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_backdrop.h"
#include "bomber/bomber.h"
#include "bomber/bomber_util.h"
#include "sys/obj_alloc.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"
#include "gfx/haikei_sky/haikei_sky.h"
#include "gfx/haikei_space/haikei_space.h"
#include "gfx/haikei_sunset/haikei_sunset.h"

// clang-format off

// <<<<< data >>>>>
int g_bomber_backdrop_tex[4] = {
    (int)g_haikei_sunset_tex_1,
    (int)g_haikei_sky_tex_1,
    (int)g_haikei_space_tex_1,
    (int)g_haikei_sunset_tex_1,
};

int g_bomber_backdrop_pals[4] = {
    (int)(g_haikei_sunset_tex_1 + 640 * 240), (int)(g_haikei_sky_tex_1 + 640 * 240),
    (int)(g_haikei_space_tex_1 + 640 * 240), (int)(g_haikei_sunset_tex_1 + 640 * 240),
};
// clang-format on

void bomber_backdrop_init(Task *task, ObjSolid *obj)
{
    ObjSolid *model;
    ObjGbg *image;
    unsigned char *texels;
    int texels_offset;
    int palette_offset;
    unsigned char room = g_sys->stage_nai_no;
    unsigned int file_id;

    if (room == BOMBER_ROOM_HANGAR) {
        model = (ObjSolid *)obj_alloc_back(task, 2, 1);
        model->hidden = 1;
        tsk_chg(bomber_backdrop_end_wait);
        return;
    }

    image = (ObjGbg *)obj_alloc_back(task, 5, 1);
    if (image != NULL) {
        file_id = g_bomber_util_files[room][3];
        texels_offset = g_bomber_backdrop_tex[room];
        palette_offset = g_bomber_backdrop_pals[room];

        image->header.pri = 0;
        image->flags = 0x8 | 0x1;
        image->tex_width = 640;
        image->tex_height = 240;
        image->file_id = file_id;
        image->u = 0.0f;
        image->x = 0.0f;
        image->y = 0.0f;
        image->v = 64.0f;
        image->w = 319.0f;
        image->h = 239.0f;
        image->min_x = 0;
        image->max_x = 0;
        image->min_y = 319;
        image->max_y = 239;

        texels = (unsigned char *)GetAddress(texels_offset, file_id);
        image->tex_data = texels;
        image->pal_data = (unsigned char *)GetAddress(palette_offset, file_id);
        tsk_chg(bomber_backdrop_scroll);
    }
}

void bomber_backdrop_scroll(Task *task, ObjGbg *image)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    short angle = game->slope_pitch;
    float offset;

    angle += game->pl_pitch;
    angle += 0x800;
    angle &= 0xFFF;
    angle -= 0x800;
    offset = (double)angle / 4;
    image->v = 64.0 - offset;
    image->u += 0.5;
}

void bomber_backdrop_end_wait(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *player;
    float end;
    ObjGbg *image;

    if (!(game->flags & BOMBER_GAME_IN_GOAL)) {
        return;
    }

    end = game->goal_z;
    player = game->pl;
    end += 1250.0;

    if (end <= BOMBER_WORK(player)->z) {
        obj_alloc_free_all(task);
        image = (ObjGbg *)obj_alloc_back(task, 5, 1);
        if (image != NULL) {
            image->header.pri = 0;
            image->file_id = FILE_HAIKEI_SPACE;
            image->flags = 0x10 | 0x8 | 0x1;
            image->tex_width = 640;
            image->tex_height = 240;
            image->u = 0.0f;
            image->v = 0.0f;
            image->x = 0.0f;
            image->y = 0.0f;
            image->w = 319.0f;
            image->h = 239.0f;
            image->alpha = 1;

            image->min_x = 0;
            image->max_x = 0;
            image->min_y = 319;
            image->max_y = 239;
            image->tex_data =
                (unsigned char *)GetAddress((int)g_haikei_space_tex_1, FILE_HAIKEI_SPACE);
            image->pal_data = (unsigned char *)GetAddress((int)(g_haikei_space_tex_1 + 640 * 240),
                                                          FILE_HAIKEI_SPACE);
            tsk_chg(bomber_backdrop_fade_in);
        }
    }
}

void bomber_backdrop_fade_in(Task *task, ObjGbg *image)
{
    BomberGame *game;
    Task *player;
    float distance;
    unsigned short alpha;

    if (image->alpha == 0) {
        return;
    }

    game = BOMBER_WORK(task)->game;
    distance = game->goal_z;
    player = game->pl;
    distance += 1250.0;

    distance = BOMBER_WORK(player)->z - distance;
    alpha = (unsigned int)distance * 256 / 2048;
    alpha++;
    if (alpha & 0xFF00) {
        alpha = 0;
        image->flags &= ~0x10;
    }

    image->alpha = alpha;
}
