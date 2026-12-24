/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/boss3d_images.h"
#include "data/gfx/boss3d_uni/boss3d_uni.h"
#include "data/gfx/bspark/bspark.h"
#include "data/gfx/kashiwagi/kashiwagi.h"
#include "data/gfx/ksmoke/ksmoke.h"

// clang-format off

// <<<<< data >>>>>
#ifdef JAPAN_0
unsigned int g_boss3d_images_fill[] = {
    0x0801CC90, 0x0800C3B0, 0,
};
#else
unsigned int g_boss3d_images_fill[] = { (unsigned int)g_boss3d_uni_tex_22, (unsigned int)g_boss3d_uni_tex_1, 0 };
#endif

#ifdef JAPAN_0
unsigned int g_boss3d_images_digit[] = {
    0x08021490, 0x08022490, 0x08023490, 0x08024490, 0x08025490, 0x08026490, 0x08027490, 0x08028490, 0x08029490,
    0x0802A490, 0,
};
#else
unsigned int g_boss3d_images_digit[] = {
    (unsigned int)g_boss3d_uni_tex_27, (unsigned int)g_boss3d_uni_tex_28,
    (unsigned int)g_boss3d_uni_tex_29, (unsigned int)g_boss3d_uni_tex_30,
    (unsigned int)g_boss3d_uni_tex_31, (unsigned int)g_boss3d_uni_tex_32,
    (unsigned int)g_boss3d_uni_tex_33, (unsigned int)g_boss3d_uni_tex_34,
    (unsigned int)g_boss3d_uni_tex_35,
    (unsigned int)g_boss3d_uni_tex_36, 0,
};
#endif

#ifdef JAPAN_0
unsigned int g_boss3d_images_flash[] = {
    0x0802B490, 0x0800D3B0, 0x0800DBD0, 0x0800E3F0, 0x0800EC10, 0x0800F430, 0x0800FC50, 0x08010470, 0,
};
#else
unsigned int g_boss3d_images_flash[] = {
    (unsigned int)g_boss3d_uni_tex_37, (unsigned int)g_boss3d_uni_tex_2,
    (unsigned int)g_boss3d_uni_tex_3, (unsigned int)g_boss3d_uni_tex_4,
    (unsigned int)g_boss3d_uni_tex_5, (unsigned int)g_boss3d_uni_tex_6,
    (unsigned int)g_boss3d_uni_tex_7, (unsigned int)g_boss3d_uni_tex_8, 0,
};
#endif

unsigned int g_boss3d_images_explosion[] = {
    (unsigned int)g_bspark_tex_16, (unsigned int)g_bspark_tex_1, (unsigned int)g_bspark_tex_2,
    (unsigned int)g_bspark_tex_3, (unsigned int)g_bspark_tex_4, (unsigned int)g_bspark_tex_5,
    (unsigned int)g_bspark_tex_6, (unsigned int)g_bspark_tex_7, (unsigned int)g_bspark_tex_8,
    (unsigned int)g_bspark_tex_9, (unsigned int)g_bspark_tex_10, (unsigned int)g_bspark_tex_11,
    (unsigned int)g_bspark_tex_12, (unsigned int)g_bspark_tex_13, (unsigned int)g_bspark_tex_14,
    (unsigned int)g_bspark_tex_15, 0,
};

unsigned int g_boss3d_images_smoke[] = {
    (unsigned int)g_ksmoke_tex_16, (unsigned int)g_ksmoke_tex_1, (unsigned int)g_ksmoke_tex_2,
    (unsigned int)g_ksmoke_tex_3, (unsigned int)g_ksmoke_tex_4, (unsigned int)g_ksmoke_tex_5,
    (unsigned int)g_ksmoke_tex_6, (unsigned int)g_ksmoke_tex_7, (unsigned int)g_ksmoke_tex_8,
    (unsigned int)g_ksmoke_tex_9, (unsigned int)g_ksmoke_tex_10, (unsigned int)g_ksmoke_tex_11,
    (unsigned int)g_ksmoke_tex_12, (unsigned int)g_ksmoke_tex_13, (unsigned int)g_ksmoke_tex_14,
    (unsigned int)g_ksmoke_tex_15, 0,
};

unsigned int g_boss3d_images_face[] = { (unsigned int)g_kashiwagi_tex_7, (unsigned int)g_kashiwagi_tex_1, 0 };
// clang-format on
