/*
 * Author: Masahiro Yamamoto
 */

#include "pause/status.h"
#include "math_types.h"
#include "enemy_tlb/fish.h"
#include "bomber/bomber.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/obj.h"
#include "sys/play.h"
#include "sys/ripple.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "files/enums.h"
#include "gfx/pause_uni/pause_uni.h"
#include "gfx/status/status.h"
#include "gfx/status_UNI_TEX/status_UNI_TEX.h"

// clang-format off

// <<<<< data >>>>>
static unsigned short files[6] = { FILE_STATUS, FILE_STATUS_UNI_TEX, FILE_PAUSE_UNI, FILE_DIARY_UNI, 0 };

#if defined(JAPAN_0) || defined(JAPAN_1)
static unsigned short goe_magic[] = { 0x0F, 0x3C, 0x19, 0x3F, 0x15, 0x1C, 0x15, 0x27, 0x1F, 0 };

static unsigned short ebi_magic[] = { 0x02, 0x1E, 0x50, 0x61, 0xA0, 0x6A, 0x8B, 0 };

static unsigned short yae_magic[] = { 0x23, 0x3B, 0x41, 0x3F, 0x2A, 0x3B, 0x43, 0 };

static unsigned short sas_magic[] = { 0x03, 0x03, 0x28, 0x17, 0x10, 0 };
#else
static unsigned char goe_magic[] = { 3, 3, 3, 3, 3, 3, 3, 3, 3, 0 };

static unsigned char ebi_magic[] = { 2, 3, 3, 3, 3, 3, 3, 0 };

static unsigned char yae_magic[] = { 3, 3, 3, 3, 3, 3, 3, 0 };

static unsigned char sas_magic[] = { 3, 3, 3, 3, 3, 0 };
#endif

// <<<<< bss >>>>>
static int icons;
static int fish;
static int fish_yellow;
static int cucumber;
static int miracle_star;
static int miracle_flower;
static int lucky_cat;
static int lucky_cat_2;
static int item_title;
static int miracle_frame;
static int miracle_back;
static int frame_top;
static int frame_top_2;
static int frame_bottom;
static int frame_side;
static int sasuke_waist;
static int sasuke_legs;
static int goemon;
static int ebisumaru;
static int sasuke;
static int yae;
static int pl_edges;
static int hata;
static int kiseru_silver;
static int kiseru_gold;
static int koban;
static int katana;
static int bazooka;
static int kunai;
static int kunai_gold;
static int kozuchi;
static int kozuchi_gold;
static int bomb;
static int maneki_neko;
static int onigiri;
static int onigiri_2;
static int camera;
static int armor;
static int helmet;
static int panel_right;
// clang-format on

void status_load_tex(void)
{
    wave_uty_load_list(files);
    icons = yamamoto_alloc_tex(64, 32, 16, 0, g_pause_uni_tex_3, FILE_PAUSE_UNI);
    fish = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_1, FILE_STATUS);
    fish_yellow = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_2, FILE_STATUS);
    cucumber = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_3, FILE_STATUS);
    miracle_star = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_4, FILE_STATUS);
    miracle_flower = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_5, FILE_STATUS);
    lucky_cat = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_6, FILE_STATUS);
    lucky_cat_2 = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_7, FILE_STATUS);
    item_title = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_8, FILE_STATUS);
    miracle_frame = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_9, FILE_STATUS);
    miracle_back = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_10, FILE_STATUS);
    frame_top = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_11, FILE_STATUS);
    frame_top_2 = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_12, FILE_STATUS);
    frame_bottom = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_13, FILE_STATUS);
    frame_side = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_14, FILE_STATUS);
    sasuke_waist = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_15, FILE_STATUS);
    sasuke_legs = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_16, FILE_STATUS);
    goemon = yamamoto_alloc_tex(32, 64, 16, 0, g_status_tex_17, FILE_STATUS);
    ebisumaru = yamamoto_alloc_tex(32, 64, 16, 0, g_status_tex_18, FILE_STATUS);
    sasuke = yamamoto_alloc_tex(32, 64, 16, 0, g_status_tex_19, FILE_STATUS);
    yae = yamamoto_alloc_tex(32, 64, 16, 0, g_status_tex_20, FILE_STATUS);
    pl_edges = yamamoto_alloc_tex(32, 64, 16, 0, g_status_tex_21, FILE_STATUS);
    hata = yamamoto_alloc_tex(64, 64, 0, 15, g_status_tex_22, FILE_STATUS);
    kiseru_silver =
        yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_kiseru_silver, FILE_STATUS_UNI_TEX);
    kiseru_gold = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_kiseru_gold, FILE_STATUS_UNI_TEX);
    koban = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_koban, FILE_STATUS_UNI_TEX);
    katana = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_katana, FILE_STATUS_UNI_TEX);
    bazooka = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_bazooka, FILE_STATUS_UNI_TEX);
    kunai = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_kunai, FILE_STATUS_UNI_TEX);
    kunai_gold = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_kunai_gold, FILE_STATUS_UNI_TEX);
    kozuchi = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_kozuchi, FILE_STATUS_UNI_TEX);
    kozuchi_gold =
        yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_kozuchi_gold, FILE_STATUS_UNI_TEX);
    bomb = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_bomb, FILE_STATUS_UNI_TEX);
    maneki_neko = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_maneki_neko, FILE_STATUS_UNI_TEX);
    onigiri = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_onigiri, FILE_STATUS_UNI_TEX);
    onigiri_2 = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_onigiri_2, FILE_STATUS_UNI_TEX);
    camera = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_camera, FILE_STATUS_UNI_TEX);
    armor = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_armor, FILE_STATUS_UNI_TEX);
    helmet = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_helmet, FILE_STATUS_UNI_TEX);
    panel_right = yamamoto_alloc_tex(64, 32, 16, 0, g_status_tex_panel_right, FILE_STATUS_UNI_TEX);
}

void status_free_tex(void)
{
    yamamoto_free_tex(icons);
    yamamoto_free_tex(fish);
    yamamoto_free_tex(fish_yellow);
    yamamoto_free_tex(cucumber);
    yamamoto_free_tex(miracle_star);
    yamamoto_free_tex(miracle_flower);
    yamamoto_free_tex(lucky_cat);
    yamamoto_free_tex(lucky_cat_2);
    yamamoto_free_tex(item_title);
    yamamoto_free_tex(miracle_frame);
    yamamoto_free_tex(miracle_back);
    yamamoto_free_tex(frame_top);
    yamamoto_free_tex(frame_top_2);
    yamamoto_free_tex(frame_bottom);
    yamamoto_free_tex(frame_side);
    yamamoto_free_tex(sasuke_waist);
    yamamoto_free_tex(sasuke_legs);
    yamamoto_free_tex(goemon);
    yamamoto_free_tex(ebisumaru);
    yamamoto_free_tex(sasuke);
    yamamoto_free_tex(yae);
    yamamoto_free_tex(pl_edges);
    yamamoto_free_tex(hata);
    yamamoto_free_tex(kiseru_silver);
    yamamoto_free_tex(kiseru_gold);
    yamamoto_free_tex(koban);
    yamamoto_free_tex(katana);
    yamamoto_free_tex(bazooka);
    yamamoto_free_tex(kunai);
    yamamoto_free_tex(kunai_gold);
    yamamoto_free_tex(kozuchi);
    yamamoto_free_tex(kozuchi_gold);
    yamamoto_free_tex(bomb);
    yamamoto_free_tex(maneki_neko);
    yamamoto_free_tex(onigiri);
    yamamoto_free_tex(onigiri_2);
    yamamoto_free_tex(camera);
    yamamoto_free_tex(armor);
    yamamoto_free_tex(helmet);
}

void status_put_fish_count(int index, int x, int y, int frame)
{
    int id;
    int s;
    int t;

    switch (frame) {
        case 1:
            id = fish;
            s = 48;
            t = 0;
            break;

        case 2:
            id = fish;
            s = 48;
            t = 16;
            break;

        case 3:
            id = fish_yellow;
            s = 24;
            t = 0;
            break;

        case 4:
            id = fish_yellow;
            s = 40;
            t = 0;
            break;

        case 5:
            id = fish_yellow;
            s = 24;
            t = 16;
            break;

        case 6:
            id = fish_yellow;
            s = 40;
            t = 16;
            break;

        case 7:
            id = cucumber;
            s = 48;
            t = 0;
            break;

        case 8:
            id = cucumber;
            s = 48;
            t = 16;
            break;

        default:
            return;
    }

    write_sprite(index, x, y, 16, 16, id, s, t);
}

void status_put_healing(int index, int x, int y, int frame)
{
    int id;
    int s;

    switch (frame) {
        case 1:
            id = onigiri;
            s = 0;
            break;
        case 2:
            id = onigiri;
            s = 24;
            break;
        case 3:
            id = onigiri_2;
            s = 0;
            break;
        default:
            return;
    }

    write_sprite(index, x, y, 24, 24, id, s, 0);
}

void status_put_helmet(int index, int x, int y, int frame)
{
    int id;
    int s;

    switch (frame) {
        case 1:
            id = bomb;
            s = 24;
            break;
        case 2:
            id = helmet;
            s = 0;
            break;
        case 3:
            id = helmet;
            s = 24;
            break;
        default:
            return;
    }

    write_sprite(index, x, y, 24, 24, id, s, 0);
}

void status_put_armor(int index, int x, int y, int frame)
{
    int id;
    int s;

    switch (frame) {
        case 1:
            id = onigiri_2;
            s = 24;
            break;
        case 2:
            id = armor;
            s = 0;
            break;
        case 3:
            id = armor;
            s = 24;
            break;
        default:
            return;
    }

    write_sprite(index, x, y, 24, 24, id, s, 0);
}

void status_put_goe_wpn(int index, int x, int y, int frame)
{
    int id;
    int s;

    switch (frame) {
        case 0:
            id = kiseru_silver;
            s = 0;
            break;
        case 1:
            id = kiseru_silver;
            s = 24;
            break;
        case 2:
            id = kiseru_gold;
            s = 0;
            break;
        default:
            return;
    }

    write_sprite(index, x, y, 24, 24, id, s, 0);
}

void status_put_ebi_wpn(int index, int x, int y, int frame)
{
    int id;
    int s;

    switch (frame) {
        case 0:
            id = kozuchi;
            s = 0;
            break;
        case 1:
            id = kozuchi;
            s = 24;
            break;
        case 2:
            id = kozuchi_gold;
            s = 0;
            break;
        default:
            return;
    }

    write_sprite(index, x, y, 24, 24, id, s, 0);
}

void status_put_sas_wpn(int index, int x, int y, int frame)
{
    int id;
    int s;

    switch (frame) {
        case 0:
            id = kunai;
            s = 0;
            break;
        case 1:
            id = kunai;
            s = 24;
            break;
        case 2:
            id = kunai_gold;
            s = 0;
            break;
        default:
            return;
    }

    write_sprite(index, x, y, 24, 24, id, s, 0);
}

void status_put_yae_wpn(int index, int x, int y, int frame)
{
    int id;
    int s;

    switch (frame) {
        case 0:
            id = katana;
            s = 0;
            break;
        case 1:
            id = katana;
            s = 24;
            break;
        case 2:
            id = bazooka;
            s = 0;
            break;
        default:
            return;
    }

    write_sprite(index, x, y, 24, 24, id, s, 0);
}

void status_put_lucky_cats(int index, int x, int y, int frame)
{
    int id;
    int s;

    switch (frame) {
        case 1:
            id = lucky_cat;
            s = 0;
            break;
        case 2:
            id = lucky_cat;
            s = 24;
            break;
        case 3:
            id = lucky_cat_2;
            s = 0;
            break;
        case 4:
            id = maneki_neko;
            s = 24;
            break;
        default:
            return;
    }

    write_sprite(index, x, y, 24, 24, id, s, 0);
}

void status_put_pl_frame(int index, int x, int y)
{
    write_sprite(index, x, y, 32, 32, frame_top, 0, 0);
    write_sprite(index, x + 32, y, 32, 4, frame_bottom, 0, 0);
    write_sprite(index, x + 64, y, 32, 32, frame_top, 32, 0);
    write_sprite(index, x, y + 32, 4, 28, frame_side, 16, 0);
    write_sprite(index, x + 92, y + 32, 4, 28, frame_side, 16, 0);
    write_sprite(index, x, y + 60, 32, 18, frame_top_2, 0, 8);
    write_sprite(index, x, y + 78, 32, 18, frame_bottom, 0, 14);
    write_sprite(index, x + 32, y + 60, 32, 4, frame_bottom, 0, 0);
    write_sprite(index, x + 32, y + 92, 32, 4, frame_bottom, 0, 0);
    write_sprite(index, x + 64, y + 60, 32, 18, frame_top_2, 32, 8);
    write_sprite(index, x + 64, y + 78, 32, 18, frame_bottom, 32, 14);
}

void status_put_supply_frame(int index, int x, int y)
{
    write_sprite(index, x, y, 32, 20, frame_top_2, 0, 8);
    write_sprite(index, x, y + 20, 32, 20, frame_bottom, 0, 12);
    write_sprite(index, x + 32, y, 24, 4, frame_bottom, 0, 0);
    write_sprite(index, x + 32, y + 36, 24, 4, frame_bottom, 0, 0);
    write_sprite(index, x + 56, y, 32, 20, frame_top_2, 32, 8);
    write_sprite(index, x + 56, y + 20, 32, 20, frame_bottom, 32, 12);
    write_sprite(index, x + 16, y - 3, 48, 16, item_title, 0, 0);
    write_sprite(index, x + 64, y - 3, 16, 16, miracle_star, 48, 0);
}

void status_put_item_frame(int index, int x, int y)
{
    write_sprite(index, x, y, 32, 24, frame_top_2, 0, 8);
    write_sprite(index, x, y + 24, 4, 32, frame_side, 8, 0);
    write_sprite(index, x, y + 56, 4, 32, frame_side, 8, 0);
    write_sprite(index, x, y + 88, 32, 24, frame_bottom, 0, 8);
    write_sprite(index, x + 32, y, 24, 4, frame_bottom, 0, 0);
    write_sprite(index, x + 32, y + 108, 24, 4, frame_bottom, 0, 0);
    write_sprite(index, x + 56, y, 32, 24, frame_top_2, 32, 8);
    write_sprite(index, x + 84, y + 24, 4, 32, frame_side, 0, 0);
    write_sprite(index, x + 84, y + 56, 4, 32, frame_side, 0, 0);
    write_sprite(index, x + 56, y + 88, 32, 24, frame_bottom, 32, 8);
    write_sprite(index, x + 16, y - 3, 48, 16, item_title, 0, 0);
    write_sprite(index, x + 64, y - 3, 16, 16, miracle_star, 48, 16);
}

void status_put_miracle_item_frame(int index, int x, int y)
{
    write_sprite(index, x + 4, y + 4, 16, 32, miracle_frame, 48, 0);
    write_sprite(index, x + 20, y + 4, 64, 32, miracle_back, 0, 0);
    write_sprite(index, x, y, 16, 16, miracle_frame, 0, 0);
    write_sprite(index, x, y + 24, 16, 16, miracle_frame, 0, 16);
    write_sprite(index, x + 72, y, 16, 16, miracle_frame, 16, 0);
    write_sprite(index, x + 72, y + 24, 16, 16, miracle_frame, 16, 16);
    write_sprite(index, x, y + 16, 4, 8, miracle_frame, 32, 0);
    write_sprite(index, x + 84, y + 16, 4, 8, miracle_frame, 32, 0);
    write_sprite(index, x + 16, y, 56, 4, frame_top_2, 0, 0);
    write_sprite(index, x + 16, y + 36, 56, 4, frame_top_2, 0, 0);
}

void status_put_goe(int index, int x, int y)
{
    write_sprite(index, x, y, 32, 56, goemon, 0, 0);
    write_sprite(index, x + 32, y, 8, 56, pl_edges, 0, 0);
    status_put_goe_wpn(index, x + 41, y + 3, g_save.wpn_level[0]);

    if (g_save.has_wpn_3[0] != 0) {
        if (g_save.has_charge[0] != 0) {
            write_sprite(index, x + 64, y + 3, 24, 24, koban, 24, 0);
        } else {
            write_sprite(index, x + 64, y + 3, 24, 24, koban, 0, 0);
        }
    }

    if (g_save.has_wpn_2[0] != 0) {
        write_sprite(index, x + 52, y + 30, 24, 24, kiseru_gold, 24, 0);
    }
}

void status_put_ebi(int index, int x, int y)
{
    write_sprite(index, x, y, 32, 56, ebisumaru, 0, 0);
    write_sprite(index, x + 32, y, 8, 56, pl_edges, 8, 0);
    status_put_ebi_wpn(index, x + 40, y + 3, g_save.wpn_level[1]);

    if (g_save.has_wpn_3[1] != 0) {
        write_sprite(index, x + 64, y + 3, 24, 24, camera, 0, 0);
    }
    if (g_save.has_wpn_2[1] != 0) {
        write_sprite(index, x + 52, y + 30, 24, 24, kozuchi_gold, 24, 0);
    }
}

void status_put_sas(int index, int x, int y)
{
    if (g_save.chr_joined[2] != 0 || g_save.sas_parts_found != 0) {
        write_sprite(index, x, y, 32, 56, sasuke, 0, 0);
        write_sprite(index, x + 32, y, 8, 56, pl_edges, 16, 0);
    }

    if (g_save.chr_joined[2] != 0) {
        status_put_sas_wpn(index, x + 40, y + 3, g_save.wpn_level[2]);

        if (g_save.has_wpn_2[2] != 0) {
            write_sprite(index, x + 64, y + 3, 24, 24, bomb, 0, 0);
        }
        if (g_save.has_wpn_3[2] != 0) {
            write_sprite(index, x + 52, y + 30, 24, 24, kunai_gold, 24, 0);
        }
    }
}

void status_put_yae(int index, int x, int y)
{
    write_sprite(index, x, y, 32, 56, yae, 0, 0);
    write_sprite(index, x + 32, y, 8, 56, pl_edges, 24, 0);
    status_put_yae_wpn(index, x + 41, y + 3, g_save.wpn_level[3]);

    if (g_save.has_wpn_2[3] != 0) {
        write_sprite(index, x + 52, y + 30, 24, 24, panel_right, 40, 0);
    }
    if (g_save.has_wpn_3[3] != 0) {
        write_sprite(index, x + 63, y + 3, 24, 24, bazooka, 24, 0);
    }
}

void status_put_supplies(int index, int x, int y)
{
    status_put_healing(index, x, y, g_stats.healing_item);
    status_put_helmet(index, x + 26, y, g_stats.helmet);
    status_put_armor(index, x + 52, y, g_stats.armor);
}

void status_put_items(int index, int x, int y)
{
    if (g_save.has_triton_shell != 0) {
        write_sprite(index, x, y, 24, 24, frame_side, 24, 0);
    }

    status_put_lucky_cats(index, x + 26, y, g_save.lucky_cats);

    if (g_save.has_training_key != 0) {
        write_sprite(index, x + 52, y, 24, 24, icons, 32, 0);
    }
    if (g_save.has_super_pass != 0) {
        write_sprite(index, x, y + 30, 24, 24, camera, 24, 0);
    }
    if (g_save.has_achilles_heel != 0) {
        write_sprite(index, x + 26, y + 30, 24, 24, cucumber, 24, 0);
    }
    if (g_save.has_quality_cucumber != 0) {
        write_sprite(index, x + 52, y + 30, 24, 24, cucumber, 0, 0);
    }

    if (g_save.fish_caught[FISH_RED] != 0) {
        write_sprite(index, x, y + 60, 24, 24, fish, 0, 0);
        status_put_fish_count(index, x + 10, y + 68, g_save.fish_caught[FISH_RED]);
    }

    if (g_save.fish_caught[FISH_BLUE] != 0) {
        write_sprite(index, x + 26, y + 60, 24, 24, fish, 24, 0);
        status_put_fish_count(index, x + 36, y + 68, g_save.fish_caught[FISH_BLUE]);
    }

    if (g_save.fish_caught[FISH_YELLOW] != 0) {
        write_sprite(index, x + 52, y + 60, 24, 24, fish_yellow, 0, 0);
        status_put_fish_count(index, x + 62, y + 68, g_save.fish_caught[FISH_YELLOW]);
    }

    if (g_save.sas_parts_found >= 2) {
        write_sprite(index, x, y + 60, 24, 24, lucky_cat_2, 24, 0);
    }
}

void status_put_miracle_items(int index, int x, int y)
{
    if (g_save.has_miracle_item[0] != 0) {
        write_sprite(index, x, y, 20, 24, miracle_star, 0, 0);
    }
    if (g_save.has_miracle_item[1] != 0) {
        write_sprite(index, x + 20, y, 20, 24, miracle_star, 24, 0);
    }
    if (g_save.has_miracle_item[2] != 0) {
        write_sprite(index, x + 40, y, 20, 24, miracle_flower, 0, 0);
    }
    if (g_save.has_miracle_item[3] != 0) {
        write_sprite(index, x + 60, y, 20, 24, miracle_flower, 24, 0);
    }
}

void status_put_all(int index)
{
    status_put_pl_frame(index, 0, 0);
    status_put_pl_frame(index, 96, 0);
    status_put_pl_frame(index, 0, 96);
    status_put_pl_frame(index, 96, 96);
    status_put_supply_frame(index, 192, 0);
    status_put_item_frame(index, 192, 40);
    status_put_miracle_item_frame(index, 192, 152);

    if (g_save.chr_joined[0] == 1) {
        status_put_goe(index, 4, 4);
    }
    if (g_save.chr_joined[1] == 1) {
        status_put_ebi(index, 100, 4);
    }

    status_put_sas(index, 4, 100);

    if (g_save.chr_joined[3] == 1) {
        status_put_yae(index, 100, 100);
    }

    status_put_supplies(index, 198, 11);
    status_put_items(index, 198, 56);
    status_put_miracle_items(index, 196, 160);
    yamamoto_finish_sp_screen(index);
}

void status_nop(void) {}

void status_update_hata(Task *task)
{
    RippleSurface *surface = task->Ebuf00P;
    int i;
    int j;
    float wave;

    for (i = 0; i < surface->rows + 2; i++) {
        for (j = 0; j < surface->cols + 2; j++) {
            wave = trig_sin(
                (int)((g_sys->game_loops_count * 1.4 * 2 + j * 5 + ((surface->rows - i) * 5 + 5))
                      * 9.0)
                & 0x3FF);
            surface->heights[RIPPLE_CELL(surface, j, i)] =
                (trig_sin((int)((g_sys->game_loops_count * 1.4 * 2 + j * 8
                                 + ((surface->rows - i) * 8 + 8))
                                * 14.0)
                          & 0x3FF)
                 + wave)
                * 200.0f;
        }
    }
}

void Yripple_hata(Task *task, ObjSolid *obj)
{
    static RippleSurface surface;
    static float accels[17 * 17];
    static float velocities[17 * 17];
    static float heights[17 * 17];
    static float divisors[17 * 17];
    static Vec3f normals[16 * 32];
    static Vtx vtx0[15 * 15];
    static unsigned char dl0[0xF08];
    static Vtx vtx1[15 * 15];
    static unsigned char dl1[0xF08];
    ObjSolid *model;

    ripple_init_surface(&surface);
    PRINTF(("Yripple_hata: in \n"));
    task->Ebuf00P = &surface;
    task->Etimer = 0;

    surface.cols = 15;
    surface.rows = 15;
    surface.width = 2000;
    surface.depth = 2000;
    surface.flags = RIPPLE_CI4 | RIPPLE_STATIC_BUFFERS | RIPPLE_COPY_GLIST | RIPPLE_DOUBLE_BUF
                  | RIPPLE_NO_SIMULATE | RIPPLE_TEXTURED | RIPPLE_SMOOTH;
    surface.texture = (unsigned short *)GetAddress(g_status_tex_22, FILE_STATUS);
    surface.palette = (unsigned short *)GetAddress((g_status_tex_22 + 64 * 64 / 2), FILE_STATUS);

    if (surface.texture == NULL) {
        PRINTF(("*************************_status_wave が展開されていません\n"));
        wave_uty_load(FILE_STATUS);
        surface.texture = (unsigned short *)GetAddress(g_status_tex_22, FILE_STATUS);
        surface.palette =
            (unsigned short *)GetAddress((g_status_tex_22 + 64 * 64 / 2), FILE_STATUS);
    }

    surface.tex_scale_t = surface.tex_scale_s = 5.0f;
    surface.damping = 0.02f;
    surface.time_step = 0.04f;
    surface.exec = NULL;
    surface.update = status_update_hata;
    surface.accelerations = accels;
    surface.velocities = velocities;
    surface.heights = heights;
    surface.divisors = divisors;
    surface.normals = normals;
    surface.vertices[0] = vtx0;
    surface.vertices[1] = vtx1;
    surface.glists[0] = dl0;
    surface.glists[1] = dl1;

    model = yamamoto_alloc_solid_front(task, 9);
    model->rx = 0x100;
    model->ry = 0;
    model->rz = 0;
    model->header.pri = 3;
    model->sx = model->sy = model->sz = 0.2f;
    model->tx = 10.0f;
    model->ty = 0.0f;
    model->tz = -300.0f;

    tsk_chg(ripple_start);
    PRINTF(("Yripple_hata: out \n"));
}

void status_main(Task *status, ObjSolid *obj)
{
    StatusWork *L = STATUS_WORK(status);
    ObjSprite *node = (ObjSprite *)status->obj_tail;
    int x = node->x;
    int y = node->y;
    Gfx *gfx = L->gfx;
    int mark_x;
    int mark_y;

    L->text_obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);

#if defined(JAPAN_0) || defined(JAPAN_1)
    yamamoto_set_font_pal(gfx, 0);
    gfx = yamamoto_begin_text(gfx);

    if (g_save.has_ability[0] != 0) {
        yamamoto_set_font_size(8, 12, 0, 4);
        gfx = yamamoto_draw_text(gfx, x + 13, y + 77, (unsigned char *)goe_magic);
    }

    yamamoto_set_font_size(10, 12, 0, 4);

    if (g_save.has_ability[1] != 0) {
        gfx = yamamoto_draw_text(gfx, x + 109, y + 77, (unsigned char *)ebi_magic);
    }
    if (g_save.has_ability[2] != 0) {
        gfx = yamamoto_draw_text(gfx, x + 13, y + 173, (unsigned char *)sas_magic);
    }
    if (g_save.has_ability[3] != 0) {
        gfx = yamamoto_draw_text(gfx, x + 109, y + 173, (unsigned char *)yae_magic);
    }

    yamamoto_set_font_size(14, 8, 0, 4);
    mark_x = x + 41;
    mark_y = y + 66;
    gfx = yamamoto_draw_char(gfx, mark_x, mark_y, 0x110);
    gfx = yamamoto_draw_char(gfx, mark_x + 96, mark_y, 0x110);
    gfx = yamamoto_draw_char(gfx, mark_x, mark_y + 96, 0x110);
    gfx = yamamoto_draw_char(gfx, mark_x + 96, mark_y + 96, 0x110);
#else
    gfx = yamamoto_set_font_pal(gfx, 0);
    gfx = yamamoto_begin_text(gfx);
    yamamoto_set_font_size(8, 12, 1, 2);

    if (g_save.has_ability[0] != 0) {
        yamamoto_set_font_size(7, 12, 1, 2);
        gfx = yamamoto_draw_text(gfx, x + 3, y + 77, (unsigned char *)" Sudden Impact");
    }

    yamamoto_set_font_size(8, 12, 1, 2);

    if (g_save.has_ability[1] != 0) {
        gfx = yamamoto_draw_text(gfx, x + 99, y + 77, (unsigned char *)"   Mini-Ebisu");
    }
    if (g_save.has_ability[2] != 0) {
        gfx = yamamoto_draw_text(gfx, x + 3, y + 173, (unsigned char *)"     Flying");
    }
    if (g_save.has_ability[3] != 0) {
        gfx = yamamoto_draw_text(gfx, x + 99, y + 173, (unsigned char *)"    Mermaid");
    }

    gfx = yamamoto_set_font_pal(gfx, 6);
    yamamoto_set_font_size(8, 12, 1, 2);
    mark_x = x + 31;
    mark_y = y + 65;
    gfx = yamamoto_draw_text(gfx, mark_x, mark_y, (unsigned char *)"Magic");
    gfx = yamamoto_draw_text(gfx, mark_x + 96, mark_y, (unsigned char *)"Magic");
    gfx = yamamoto_draw_text(gfx, mark_x, mark_y + 96, (unsigned char *)"Magic");
    gfx = yamamoto_draw_text(gfx, mark_x + 96, mark_y + 96, (unsigned char *)"Magic");
#endif
    gfx = yamamoto_begin_fill(gfx);
    gfx = yamamoto_fill_rect(gfx, 0, 0, 320, 240, 0, 0, 0, L->fade_alpha);
    gfx++;
    L->shade_obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gfx = yamamoto_begin_fill(gfx);
    gfx = yamamoto_fill_rect(gfx, x, y, 280, 192, 0, 0, 0, 160);
    gfx++;

    ANIME_WRITEBACK(L->gfx, gfx);
    PRINTF(("dlp=%d \r", gfx - L->gfx));

    if (L->fade_frames != 0) {
        L->fade_alpha += L->fade_step;
        L->fade_frames--;
    } else if (L->closing == 1) {
        status_delete(status);
        g_sys->pause_close_state = PAUSE_CLOSE_DONE;
    } else if (g_sys->pause_close_state == PAUSE_CLOSE_START) {
        status_close(status);
    }
}

void status_delete(Task *status)
{
    StatusWork *L = STATUS_WORK(status);

    if (status != NULL) {
        g_sys->pause_close_state = PAUSE_CLOSE_DONE;
        status_free_tex();
        yamamoto_free_sp_screen(L->sprite_screen);

        if (L->gfx != NULL) {
            amem_free(g_sys->memory_blocks, L->gfx);
        }

        tsk_kill_with_children(status);
    }
}

int status_close(Task *status)
{
    StatusWork *L = STATUS_WORK(status);

    if (status == NULL) {
        return 0;
    }

    L->fade_frames = 9;
    L->fade_alpha = 0;
    L->fade_step = 28;
    L->closing = 1;

    return 9;
}

Task *status_create(Task *task)
{
    Task *status;
    StatusWork *L;
    int frame;
    ObjSprite *node;

    if (task == NULL) {
        return NULL;
    }

    status = tsk_create_last_from(task, status_main, 0);
    if (status == NULL) {
        return NULL;
    }

    status_load_tex();
    link2D_create_camera(status, 2, 0);

    L = STATUS_WORK(status);
    L->sprite_screen = frame = yamamoto_create_sp_screen(status, 115, 10);
    if (frame == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        status_delete(status);
        return NULL;
    }

    node = (ObjSprite *)status->obj_tail;
    node->x = 22;
    node->y = 24;

    L->text_obj = yamamoto_alloc_solid_front(status, 11);
    if (L->text_obj == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
        status_delete(status);
        return NULL;
    }

    L->shade_obj = yamamoto_alloc_solid_front(status, 9);
    if (L->shade_obj == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
        status_delete(status);
        return NULL;
    }

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->gfx = amem_alloc(g_sys->memory_blocks, 4000);
#else
    L->gfx = amem_alloc(g_sys->memory_blocks, 9600);
#endif
    if (L->gfx == NULL) {
        PRINTF(("Error: not enough memory in status_create\n"));
        status_delete(status);
        return NULL;
    }

    status_put_all(L->sprite_screen);
    L->hata = tsk_create_last_from(status, Yripple_hata, 0);
    L->fade_frames = 9;
    L->fade_alpha = 252;
    L->fade_step = -28;
    g_sys->retraces_per_game_step = 2;

    return status;
}
