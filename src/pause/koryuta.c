/*
 * Author: Masahiro Yamamoto
 */

#include "pause/koryuta.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "pause/atlas.h"
#include "pause/atlas_place.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/okutani.h"
#include "sys/play.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/yamamoto.h"
#include "files/enums.h"
#include "gfx/atlas/atlas.h"

// clang-format off
// <<<<< bss >>>>>
Gfx g_koryuta_fade_dl[8];
// clang-format on

void koryuta_body_main(Task *body, ObjSolid *obj)
{
    float x;
    float y;
    float z;
    Vec3f dir;
    unsigned short rot[3];
    KoryutaBodyWork *L = KORYUTA_BODY_WORK(body);
    KoryutaBodyWork *next = KORYUTA_BODY_WORK(L->next);

    if (L->next != NULL) {
        x = (L->link.x + next->link.x) * 0.5;
        y = (L->link.y + next->link.y) * 0.5;
        z = (L->link.z + next->link.z) * 0.5;
        link3D_update(body);
        x = L->link.x - x;
        y = L->link.y - y;
        z = L->link.z - z;
        solid_atari_rotate_inverse(L->link.rx, L->link.ry, L->link.rz, &x, &y, &z);
        rot[0] = rot[1] = rot[2] = 0;

        dir.z = x;
        dir.x = y;
        dir.y = z;

        math_tilt_rotation(rot, &dir, 0, 0, 0);
        L->link.offset_rx += rot[2];
        L->link.offset_ry += rot[0];
        L->link.offset_rz += rot[1];
    }

    link3D_update(body);
}

void koryuta_body_update_all(Task *body)
{
    KoryutaBodyWork *L;

    while (1) {
        L = KORYUTA_BODY_WORK(body);
        link3D_update(body);

        if (L->next == NULL) {
            break;
        }

        body = L->next;
    }
}

void koryuta_body_scale(Task *body, float scale)
{
    KoryutaBodyWork *L = KORYUTA_BODY_WORK(body);
    ObjSolid *model = (ObjSolid *)body->obj_head;

    if (model != NULL) {
        model->sz = model->sy = model->sx = scale * 0.03;
    }

    L->link.offset_z = scale * -2.18;

    if (L->next != NULL) {
        koryuta_body_scale(L->next, scale);
    }
}

Task *koryuta_body_create(Task *task, int segment)
{
    Task *body = tsk_create_last_from(task, koryuta_body_main, 0);
    unsigned int id;

    if (body == NULL) {
        return NULL;
    }

    link3D_set_parent(body, task);
    link3D_set_pos(body, 0.0f, 0.0f, -2.18f);
    link3D_update(body);

    switch (segment) {
        default:
            return NULL;
        case 1:
            id = ANIME_MODEL(g_atlas_koryuta_body_1_dl);
            break;
        case 2:
            id = ANIME_MODEL(g_atlas_koryuta_body_2_dl);
            break;
        case 3:
            id = ANIME_MODEL(g_atlas_koryuta_body_2_dl);
            break;
        case 4:
            id = ANIME_MODEL(g_atlas_koryuta_body_2_dl);
            break;
        case 5:
            id = ANIME_MODEL(g_atlas_koryuta_body_3_dl);
            break;
        case 6:
            id = ANIME_MODEL(g_atlas_koryuta_body_4_dl);
            break;
        case 7:
            id = ANIME_MODEL(g_yamamoto_empty_dl);
            break;
    }

    okutani_add_solid(body, id, g_gfx_data_lit_opa_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.03f, 0.03f,
                      0.03f, FILE_ATLAS, 0);

    if (segment < 7) {
        KORYUTA_BODY_WORK(body)->next = koryuta_body_create(body, segment + 1);
    }

    return body;
}

void koryuta_head_main(Task *task, ObjSolid *obj)
{
    link3D_update(task);
}

void koryuta_head_scale(Task *task, float scale)
{
    Link3DWork *L = LINK3D_WORK(task);
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (model != NULL) {
        model->sz = model->sy = model->sx = scale * 0.03;
    }

    L->offset_z = scale * -2.18;
}

Task *koryuta_head_create(Task *task)
{
    Task *head = tsk_create_last_from(task, koryuta_head_main, 0);

    if (head == NULL) {
        return NULL;
    }

    link3D_set_parent(head, task);
    link3D_set_pos(head, 0.0f, 0.0f, -2.18f);
    link3D_update(head);
    okutani_add_solid(head, ANIME_MODEL(g_atlas_koryuta_head_dl), g_gfx_data_lit_opa_dl, 0.0f, 0.0f,
                      0.0f, 0, 0, 0, 0.03f, 0.03f, 0.03f, FILE_ATLAS, 0);

    return head;
}

void koryuta_main(Task *koryuta, ObjSolid *obj)
{
    KoryutaWork *L = KORYUTA_WORK(koryuta);
    float x = KORYUTA_WORK(koryuta)->link.x;
    float y = KORYUTA_WORK(koryuta)->link.y;
    float z = KORYUTA_WORK(koryuta)->link.z;
    float step_x = 0.0f, step_y = 0.0f, step_z = 0.1f;
    float dx;
    int angle;
    float dz;
    Vec3f dir;
    float scale;
    unsigned short rot[3];

    if (y < 0.0f || y > 60.0f) {
        SdSet(0x133 | SD_SE_FADE_OUT);
        L->done = 1;
    }

    if (y > 50.0f) {
        L->state = 7;
    }
    if (L->timer % 600 == 0 && L->done == 0) {
        sd_location_play_pos_yaw_range_2(0x28D, dracam_get_cam(L->camera), x, y, z, 1000.0f);
    }

    L->timer++;

    switch (L->state) {
        case 0:
            dracam_set_view(L->camera, 0xA00);
            dracam_set_view(L->camera, (160.0 - y * 80.0 / 40.0) * 16.0);
            step_x = 0.0f;
            step_y = 0.0f;
            step_z = 0.2f;
            dracam_move_pos(L->camera, L->from_x * 10.0f + 24.0f, 400.0f,
                            L->from_z * 10.0f + 10.0f - 30.0f);
            dracam_set_ipos(L->camera, L->from_x * 10.0f + 24.0f, L->from_y * 10.0f,
                            L->from_z * 10.0f - 30.0f);
            L->pitch = 896.0f;
            L->yaw += 8.0;

            if (L->link.offset_y > 40.0) {
                L->link.offset_x = 6.411954f;
                L->link.offset_y = 40.180973f;
                L->link.offset_z = 4.706219f;
                link3D_update(koryuta);
                koryuta_body_update_all(L->body);
                L->state = 1;

                return;
            }
            break;

        case 1:
            dracam_set_view(L->camera, 0x500);
            dracam_set_pos(L->camera, x * 10.0f - 10.0f, 450.0f, z * 10.0f + 43.0f);
            dracam_set_ipos(L->camera, x * 10.0f - 10.0f, y * 10.0f, z * 10.0f);

            if (L->pitch < 1024.0) {
                L->pitch += 4.0;
            } else {
                L->pitch = 1024.0f;

                if (L->link.x < L->to_x) {
                    L->start_yaw = L->yaw;
                    L->turn = 2.0f;
                } else {
                    L->turn = -2.0f;
                    L->start_yaw = L->yaw;
                }

                L->frames = 0;
                L->state = 2;
                L->yaw += L->turn;
            }
            break;

        case 2:
            dracam_move_view(L->camera, 2560.0f);
            dracam_move_pos(L->camera, x * 10.0f, 450.0f, z * 10.0f + 50.0f);
            dracam_move_ipos(L->camera, x * 10.0f, y * 10.0f, z * 10.0f);
            L->pitch += 2.0 * __sinf(L->frames * M_PI / 1.0 / 64.0) / 1.0;
            L->yaw += L->turn;

            if ((int)(ABS_DIFF(L->start_yaw, L->yaw)) % 1024 < 2) {
                L->turn *= 1.2;
                L->state = 3;
            }
            break;

        case 3:
            dracam_move_ipos(L->camera, x * 10.0f, y * 10.0f, z * 10.0f);
            dracam_move_pos(L->camera, x * 10.0f, y * 10.0f + 100.0f, z * 10.0f + 100.0f);
            L->pitch += 2.0 * 2.0 * __sinf(L->frames * M_PI / 1.0 / 64.0) / 1.0;

            // clang-format off
            x = 0.0f; y = 0.0f; z = 1.0f;
            // clang-format on
            solid_atari_rotate(L->link.offset_rx, L->link.offset_ry, L->link.offset_rz, &x, &y, &z);
            dx = L->to_x - L->link.x;

            dz = L->to_z - L->link.z;
            if (((x * dz < z * dx) ? -(x * dz - z * dx) : (x * dz - z * dx)) < 1.0f
                && x * dx > 0.0f) {
                L->state = 4;
            } else {
                L->yaw += L->turn;
            }

            PRINTF(("search_mode: %f \r", x * dz - z * dx));
            break;

        case 4:
            dracam_move_ipos(L->camera, x * 10.0f, y * 10.0f, z * 10.0f);
            dracam_move_pos(L->camera, x * 10.0f, y * 10.0f + 100.0f, z * 10.0f + 100.0f);
            dir.z = x - L->to_x;
            dir.x = y - L->to_y;
            dir.y = z - L->to_z;
            solid_atari_rotate_inverse(L->link.rx, L->link.ry, L->link.rz, &dir.z, &dir.x, &dir.y);

            rot[2] = L->link.rx;
            rot[0] = L->link.ry;
            rot[1] = L->link.rz;
            math_tilt_rotation(rot, &dir, 0, 0, 0);

            if (rot[2] < 2 || rot[2] > 0x3FE) {
                L->frames = 0;
                L->state = 5;
            } else if (rot[2] < 0x100) {
                L->pitch += 2.0;
            } else {
                L->pitch -= 2.0;
            }
            break;

        case 5:
            dracam_move_ipos(L->camera, x * 10.0f, y * 10.0f, z * 10.0f);
            dracam_move_pos(L->camera, x * 10.0f, y * 10.0f + 100.0f, z * 10.0f + 100.0f);
            L->pitch += 2.0 * 2.0 * __sinf(L->frames * M_PI / 1.0 / 64.0 + M_PI / 2) / 1.0;

            if (sqrtf((x - L->to_x) * (x - L->to_x) + (y - L->to_y) * (y - L->to_y)
                      + (z - L->to_z) * (z - L->to_z))
                < 5.0) {
                SdSet(0x133 | SD_SE_FADE_OUT);
                SdSet(0x28C);
                L->state = 6;
            }
            break;

        case 6:
            scale = sqrtf((x - L->to_x) * (x - L->to_x) + (y - L->to_y) * (y - L->to_y)
                          + (z - L->to_z) * (z - L->to_z));
            if (scale < 1.0 || y < 0.0f) {
                L->done = 1;
            }

            if (scale > 3.0) {
                scale = 1.0f;
            } else {
                scale = scale / 3.0;
            }

            koryuta_head_scale(L->head, scale);
            koryuta_body_scale(L->body, scale);
            step_x *= scale;
            step_y *= scale;
            step_z *= scale;

            dir.z = x - L->to_x;
            dir.x = y - L->to_y;
            dir.y = z - L->to_z;
            solid_atari_rotate_inverse(L->link.rx, L->link.ry, L->link.rz, &dir.z, &dir.x, &dir.y);

            rot[2] = L->link.rx;
            rot[0] = L->link.ry;
            rot[1] = L->link.rz;
            math_tilt_rotation(rot, &dir, 0, 0, 0);

            // clang-format off
            rot[2] &= 0x3FF; rot[0] &= 0x3FF; rot[1] &= 0x3FF;
            // clang-format on

            if (rot[2] < 4 || rot[2] > 0x3FC) {
            } else if (rot[2] < 0x200) {
                L->pitch += 4.0;
            } else {
                L->pitch -= 4.0;
            }

            if (rot[0] < 4 || rot[0] > 0x3FC) {
            } else if (rot[0] < 0x200) {
                L->yaw -= 4.0;
            } else {
                L->yaw += 4.0;
            }
            break;

        case 7:
            dracam_move_ipos(L->camera, x * 10.0f, y * 10.0f, z * 10.0f);
            dracam_move_pos(L->camera, x * 10.0f, y * 10.0f + 100.0f, z * 10.0f + 100.0f);
            dir.z = x - L->to_x;
            dir.x = y - L->to_y;
            dir.y = z - L->to_z;
            solid_atari_rotate_inverse(L->link.rx, L->link.ry, L->link.rz, &dir.z, &dir.x, &dir.y);

            rot[2] = L->link.rx;
            rot[0] = L->link.ry;
            rot[1] = L->link.rz;
            math_tilt_rotation(rot, &dir, 0, 0, 0);

            // clang-format off
            rot[2] &= 0x3FF; rot[0] &= 0x3FF; rot[1] &= 0x3FF;
            // clang-format on

            if (rot[2] < 4 || rot[2] > 0x3FC) {
            } else if (rot[2] < 0x200) {
                L->pitch += 4.0;
            } else {
                L->pitch -= 4.0;
            }

            if (rot[0] < 4 || rot[0] > 0x3FC) {
            } else if (rot[0] < 0x200) {
                L->yaw -= 4.0;
            } else {
                L->yaw += 4.0;
            }

            if (sqrtf((x - L->to_x) * (x - L->to_x) + (y - L->to_y) * (y - L->to_y)
                      + (z - L->to_z) * (z - L->to_z))
                < 5.0) {
                SdSet(0x133 | SD_SE_FADE_OUT);
                SdSet(0x28C);
                L->state = 6;
            }
            break;
    }

    angle = L->pitch + 0.5;
    L->link.offset_rx = angle & 0x3FF;
    angle = L->yaw + 0.5;
    L->link.offset_ry = angle & 0x3FF;
    angle = L->roll + 0.5;
    L->link.offset_rz = angle & 0x3FF;
    solid_atari_rotate(L->link.offset_rx, L->link.offset_ry, L->link.offset_rz, &step_x, &step_y,
                       &step_z);

    L->link.offset_x += step_x;
    L->link.offset_y += step_y;
    L->link.offset_z += step_z;

    link3D_update(koryuta);
    L->frames++;
}

int koryuta_is_done(Task *koryuta)
{
    KoryutaWork *L = KORYUTA_WORK(koryuta);

    return L->done;
}

Task *koryuta_create(Task *task, float x, float y, float z, float to_x, float to_y, float to_z)
{
    Task *koryuta = tsk_create_last_from(task, koryuta_main, 0);
    KoryutaWork *L;
    ObjSolid *node;

    if (koryuta == NULL) {
        return NULL;
    }

    L = KORYUTA_WORK(koryuta);
    link3D_set_pos(koryuta, x, y, z);
    L->pitch = L->link.offset_rx = 0x300;
    link3D_update(koryuta);
    atlas_make_fog_dl(0x3B6);

    L->head = koryuta_head_create(koryuta);
    L->body = koryuta_body_create(koryuta, 1);
    L->from_x = x;
    L->from_y = y;
    L->from_z = z;
    L->to_x = to_x;
    L->to_y = to_y + 2.0;
    L->to_z = to_z;
    L->camera = dracam_create(koryuta, 0);
    node = (ObjSolid *)L->camera->obj_tail;
    node->sx = node->sy = node->sz = 0.1f;
    SdSet(0x133);
    SdSet(0x132);

    return koryuta;
}

void dinfo_main(Task *dinfo, ObjSolid *obj)
{
    DinfoWork *L = DINFO_WORK(dinfo);
    Gfx *gfx = L->gfx;

    obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gfx = yamamoto_begin_fill(gfx);
#if defined(JAPAN_0) || defined(JAPAN_1)
    gfx = yamamoto_fill_rect(gfx, L->x, L->y, 114, 16, 0, 0, 0, 128);
#else
    gfx = yamamoto_fill_rect(gfx, L->x, L->y, 168, 16, 0, 0, 0, 128);
#endif

    yamamoto_set_font_pal(gfx, 0);
    gfx = yamamoto_begin_text(gfx);

#if defined(JAPAN_0) || defined(JAPAN_1)
    yamamoto_set_font_size(10, 12, 2, 4);
#else
    yamamoto_set_font_size(8, 12, 1, 4);
#endif

    gfx = yamamoto_draw_text(gfx, L->x + 5, L->y + 2, atlas_place_get_name(L->place));

    ANIME_WRITEBACK(obj->init_glist, (gfx + 1));
}

void dinfo_delete(Task *dinfo)
{
    DinfoWork *L = DINFO_WORK(dinfo);

    if (dinfo != NULL) {
        if (L->gfx != NULL) {
            amem_free(g_sys->memory_blocks, L->gfx);
        }

        tsk_kill_with_children(dinfo);
    }
}

void dinfo_set_place(Task *dinfo, int place)
{
    DinfoWork *L = DINFO_WORK(dinfo);

    L->place = place;
}

Task *dinfo_create(Task *task, int x, int y, int draw_list)
{
    Task *dinfo = tsk_create_last_from(task, dinfo_main, 0);
    DinfoWork *L;

    if (dinfo == NULL) {
        return NULL;
    }

    yamamoto_alloc_solid_front(dinfo, draw_list);
    L = DINFO_WORK(dinfo);
#if defined(JAPAN_0) || defined(JAPAN_1)
    L->gfx = amem_alloc(g_sys->memory_blocks, 930);
#else
    L->gfx = amem_alloc(g_sys->memory_blocks, 2500);
#endif
    if (L->gfx == NULL) {
        PRINTF(("Error: not enough memory in dinfo_create\n"));
        dinfo_delete(dinfo);
        return NULL;
    }

    L->x = x;
    L->y = y;
    return dinfo;
}

void koryuta_fade_out(Task *atlas, ObjSolid *obj)
{
    AtlasWork *L = ATLAS_WORK(atlas);
    unsigned char entry_point;
    Gfx *gfx;

    if (L->fade >= 10) {
        warp_to_entry_point(atlas_place_get_entry_point(L->place));
        entry_point = atlas_place_get_entry_point(L->place);
        PRINTF(("\x8F\xAC\x97\xB3\x91\xBE\x82\xC5\x94\xF2\x82\xF1\x82\xBE\x8F\xEA\x8F\x8A[%d] \n",
                entry_point));
        L->fade = 9;
        g_sys->pause_close_state = PAUSE_CLOSE_DONE;
    }

    L->fade_obj->init_glist = (Gfx *)((unsigned int)g_koryuta_fade_dl | ANIME_GLIST_COPY);
    gfx = yamamoto_begin_fill(g_koryuta_fade_dl);
    gfx = yamamoto_fill_rect(gfx, 0, 0, 320, 240, 0, 0, 0, L->fade * 28);

    ANIME_WRITEBACK(L->fade_obj->init_glist, (gfx + 1));
    L->fade++;
}

void koryuta_wait_flight(Task *atlas, ObjSolid *obj)
{
    AtlasWork *L = ATLAS_WORK(atlas);

    if (koryuta_is_done(L->flight) == 1) {
        dinfo_delete(L->info);
        L->fade = 0;
        tsk_chg(koryuta_fade_out);
    }
}

void koryuta_select_place(Task *atlas, ObjSolid *obj)
{
    float x;
    float y;
    float z;
    unsigned int held;
    AtlasWork *L = ATLAS_WORK(atlas);
    float from_x;
    float from_y;
    float from_z;

    held = g_sys->controller[0].btn_held_down;

    if (g_sys->controller[0].stick_raw_x < -40) {
        held |= L_JPAD;
    } else if (g_sys->controller[0].stick_raw_x > 40) {
        held |= R_JPAD;
    }

    if (held == L->last_buttons) {
        L->held_frames++;
    } else {
        L->held_frames = 1;
    }

    if ((held & A_BUTTON) && L->held_frames == 1 && L->flight == NULL) {
        atlas_place_get_pos(L->place, L->count, &x, &y, &z);
        atlas_place_get_stage_pos(L->stage, L->stage_x, L->stage_y, &from_x, &from_y, &from_z);
        tsk_kill_with_children(L->cam);
        atlas_map_hide(L->map);
        L->flight = koryuta_create(atlas, from_x, from_y, from_z, x, y, z);
        tsk_chg(koryuta_wait_flight);

        return;
    }

    if ((held & U_CBUTTONS) && !(L->last_buttons & U_CBUTTONS)) {
        L->zoom--;
    } else if ((held & D_CBUTTONS) && !(L->last_buttons & D_CBUTTONS)) {
        L->zoom++;
    }

    if (L->zoom < 0) {
        L->zoom = 0;
    }
    if (L->zoom >= 4) {
        L->zoom = 3;
    }

    atlas_cam_zoom_to(L->cam, L->zoom);

    if ((held & L_JPAD)
        && (L->held_frames == 1 || (L->held_frames > 20 && !(L->held_frames & 7)))) {
        do {
            if (--L->place < 0) {
                L->place = 14;
            }
        } while (!atlas_place_get_pos(L->place, L->count, &x, &y, &z));
    } else if ((held & R_JPAD)
               && (L->held_frames == 1 || (L->held_frames > 20 && !(L->held_frames & 7)))) {
        do {
            if (++L->place >= 15) {
                L->place = 0;
            }
        } while (!atlas_place_get_pos(L->place, L->count, &x, &y, &z));
    } else if (!atlas_place_get_pos(L->place, L->count, &x, &y, &z)) {
        z = y = x = 0.0f;
    }

    atlas_map_set_cursor(L->map, x, y + 1.0, z);
    atlas_cam_move_to(L->cam, x * 10.0, z * 10.0);
    dinfo_set_place(L->info, L->place);
    L->last_buttons = held;
}

void koryuta_fly_to_place(Task *atlas, ObjSolid *obj)
{
    AtlasWork *L = ATLAS_WORK(atlas);
    float to_x;
    float to_y;
    float to_z;
    float x;
    float y;
    float z;

    if (L->cam != NULL) {
        tsk_kill_with_children(L->cam);
        L->cam = NULL;
    }

    atlas_map_hide(L->map);
    atlas_place_get_pos_any(L->place, 0, &to_x, &to_y, &to_z);
    atlas_place_get_stage_pos(L->stage, L->stage_x, L->stage_y, &x, &y, &z);
    L->flight = koryuta_create(atlas, x, y, z, to_x, to_y, to_z);
    tsk_chg(koryuta_wait_flight);
}
