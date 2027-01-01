/*
 * Author: unknown
 */

#include "sys/sprite.h"
#include "memory_map.h"
#include "sys/file_queue.h"
#include "sys/pic.h"
#include "sys/sys.h"
#include "files/enums.h"
#include "gfx/status_UNI_TEX/status_UNI_TEX.h"

// clang-format off

// <<<<< data >>>>>
static ObjSpriteTex sprite_tex[5] = {
    { 32, 32, 1, 0, 0, g_wave_uty_buffer, 0, 0 },
    { 32, 32, 9, 0, 0, g_wave_uty_buffer + 0x200, 0, 0 },
    { 32, 32, 16, 0, 0, g_wave_uty_buffer + 0x600, 0, 0 },
    { 64, 24, 1, 0, 0, g_wave_uty_buffer + 0xE00, 0, 0 },
    { 64, 48, 1, 0, 0, g_wave_uty_buffer + 0x1100, 0, 0 },
};

ObjSpriteTex g_status_textures[25] = {
    { 64, 32, 16, 0, 0, g_status_tex_kiseru_silver, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_kiseru_silver, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_kiseru_gold, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_koban, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_katana, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_bazooka, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_kunai, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_kunai_gold, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_kozuchi, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_kozuchi_gold, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_bomb, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_maneki_neko, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_maneki_neko, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_onigiri, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_onigiri_2, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_camera, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_face_goemon, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_face_yae, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_frame, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_panel_left, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_panel_right, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_item, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_item, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_armor, FILE_STATUS_UNI_TEX, 0 },
    { 64, 32, 16, 0, 0, g_status_tex_helmet, FILE_STATUS_UNI_TEX, 0 },
};

static ObjSpritePart parts[11] = {
    { 0xC000, 32, 32, 0, 0, 0, 0 },
    { 0x4000, 16, 16, 0, 0, 0, 0 },
    { 0x0000, 16, 16, 16, 0, 512, 0 },
    { 0x0000, 16, 16, 0, 16, 0, 512 },
    { 0x8000, 16, 16, 16, 16, 512, 512 },
    { 0xC000, 32, 32, 0, 0, 0, 1024 },
    { 0x4000, 32, 24, 0, -24, 0, 0 },
    { 0x0000, 32, 24, 32, -24, 1024, 0 },
    { 0x0000, 32, 24, 64, -24, 1024, 0 },
    { 0x8000, 32, 24, 96, -24, 31744, 0 },
    { 0xC000, 64, 48, 0, -24, 0, 0 },
};

// clang-format on

void sprite_init_textures(void)
{
    g_sys->sprite_tex_table = sprite_tex;
    file_queue_add(&g_sprite_req);
}

void sprite_set_unk_c5f7c(int value)
{
    g_sys->unk_c5f7c = value;
}

void sprite_set_frame(ObjSprite *sprite, unsigned short index, ObjSpriteFrame *table)
{
    ObjSpriteFrame *entry;

    entry = &table[index];
    sprite->parts = entry->parts;
}

void sprite_set_parts_and_textures(ObjSprite *sprite, ObjSpritePart *frame, ObjSpriteTex *textures)
{
    sprite->parts = frame;
    sprite->textures = textures;
    g_sys_real.sprite_tex_table = textures;
}

void sprite_set_parts(ObjSprite *sprite, ObjSpritePart *data)
{
    sprite->parts = data;
    sprite->textures = g_sys_real.sprite_tex_table;
}
