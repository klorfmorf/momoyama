/*
 * Author: Masahiro Yamamoto
 */

#include "pause/atlas_place.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "sys/sys.h"
#include "sys/yamamoto.h"

// clang-format off

// <<<<< data >>>>>
Vec3f g_atlas_place_points[49] = {
    { 4.3f, 0.3f, 2.0f }, { 2.1f, 0.3f, 4.4f }, { 1.8f, 0.3f, 2.1f }, { -0.5f, 1.15f, 4.4f }, { 6.8f, 0.3f, 3.8f },
    { 4.7f, 0.3f, 3.6f }, { 0.9f, 0.3f, 4.8f }, { -1.3f, 0.3f, 5.4f }, { -3.6f, 0.3f, 5.7f }, { -7.3f, 0.3f, 7.5f },
    { -9.7f, 0.3f, 7.5f }, { -12.5f, 0.3f, 8.2f }, { -14.5f, 0.3f, 10.9f }, { -17.2f, 0.3f, 12.9f },
    { -19.6f, 0.05f, 11.2f }, { -10.7f, 0.1f, 11.5f }, { -26.1f, 0.3f, 15.3f }, { -25.0f, 0.5f, 13.7f },
    { -28.4f, 0.3f, 14.3f }, { -18.4f, 0.3f, 8.4f }, { -23.9f, 0.3f, 8.6f }, { -28.7f, 0.3f, 9.0f },
    { -32.4f, 0.3f, 9.6f }, { -32.8f, 0.3f, 8.0f }, { -26.9f, 0.9f, 7.8f }, { -23.3f, 0.3f, 4.6f },
    { 13.6f, 0.9f, -22.5f }, { 10.7f, 0.3f, -16.4f }, { 8.6f, 0.3f, -22.7f }, { 5.5f, 0.3f, -24.5f },
    { 9.0f, 0.3f, -0.6f }, { 10.9f, 0.3f, -3.4f }, { 11.8f, 0.3f, -6.3f }, { 12.3f, 0.3f, -9.3f },
    { 13.7f, 0.3f, -12.4f }, { 11.9f, 0.3f, -13.9f }, { 9.8f, 0.3f, -10.9f }, { 8.2f, 0.3f, -6.6f },
    { -36.4f, 0.3f, 8.9f }, { 6.9f, 0.3f, -3.7f }, { -30.2f, 0.9f, 15.6f }, { -19.7f, 0.3f, 6.6f },
    { 6.0f, 0.3f, 2.0f }, { -23.2f, 0.3f, 15.8f }, { -15.0f, 0.3f, 8.6f }, { 6.8f, 0.3f, 3.8f },
    { 14.3f, 0.3f, -15.2f }, { 15.2f, 0.3f, -24.5f }, { -21.0f, 1.0f, 12.0f },
};

#if defined(JAPAN_0) || defined(JAPAN_1)
AtlasPlace g_atlas_place_list[16] = {
    { 8, 40, { 0x3, 0x3, 0x12, 0x30, 0x1E, 0x3D, 0x113, 0 } },  // おもちゃ城
    { 7, 18, { 0x3, 0x3, 0x5F, 0x83, 0x26, 0x140, 0x141, 0 } },  // イヨの茶店
    { 9, 24, { 0x3, 0x2, 0x5F, 0x97, 0x80, 0x26, 0x140, 0x141, 0 } },  // イズモの茶店
    { 6, 17, { 0x3, 0x67, 0x8B, 0xA5, 0x84, 0x26, 0x140, 0x141, 0 } },  // コンピラの茶店
    { 5, 43, { 0x3, 0x11, 0x34, 0x31, 0x3C, 0x1E, 0x3D, 0x115, 0 } },  // えらやっちゃ村
    { 14, 43, { 0x3, 0x11, 0x34, 0x31, 0x3C, 0x1E, 0x3D, 0x115, 0 } },  // えらやっちゃ村
    { 10, 41, { 0x3, 0x3, 0x20, 0x3B, 0x56, 0x36, 0x113, 0 } },  // てんぷる城
    { 15, 14, { 0x3, 0x3, 0x20, 0x3B, 0x56, 0x36, 0x113, 0 } },  // てんぷる城
    { 4, 13, { 0x3, 0x3, 0x64, 0x5F, 0x26, 0x140, 0x141, 0 } },  // キイの茶店
    { 3, 44, { 0x3, 0x3, 0x2, 0x45, 0x48, 0x3B, 0x114, 0 } },  // ざぜん町
    { 1, 1, { 0x3, 0x3, 0x63, 0x5F, 0x26, 0x140, 0x141, 0 } },  // カイの茶店
    { 13, 29, { 0x3, 0x2, 0x68, 0xA1, 0x2C, 0x35, 0x3B, 0x113, 0 } },  // サブまりん城
    { 2, 42, { 0x3, 0x3, 0x2, 0x123, 0x111, 0x112, 0x113, 0 } },  // 大江戸城
    { 0, 45, { 0x3, 0x3, 0x2, 0x27, 0x42, 0x37, 0x114, 0 } },  // はぐれ町
    { 11, 46, { 0x3, 0x3, 0x12, 0x2C, 0x1F, 0x35, 0x115, 0 } },  // おまつり村
    { 12, 47, { 0x12, 0x1C, 0x37, 0x116, 0x5F, 0x6D, 0x67, 0x26, 0x157, 0 } },  // おそれ山イタコの家
};
#else
AtlasPlace g_atlas_place_list[16] = {
    { 8, 40, "     Ghost Toys Castle" },
    { 7, 18, "     Iyo's Coffee Shop" },
    { 9, 24, "    Izumo's Coffee Shop" },
    { 6, 17, "  Kompira's Coffee Shop" },
    { 5, 43, "     Folkypoke Village" },
    { 14, 43, "     Folkypoke Village" },
    { 10, 41, "  Festival Temple Castle" },
    { 15, 14, "        Awaji Island" },
    { 4, 13, "     Kii's Coffee Shop" },
    { 3, 44, "        Zazen Town" },
    { 1, 1, "     Kai's Coffee Shop" },
    { 13, 29, "Gourmet Submarine Castle" },
    { 2, 42, "Transformed Oedo Castle" },
    { 0, 45, "         Oedo Town" },
    { 11, 46, "      Festival Village" },
    { 12, 47, "   Mt. Fear:Witch's home" },
};
#endif
// clang-format on

FontChar *atlas_place_get_name(int place)
{
    if (place >= 15) {
        return NULL;
    }

    return g_atlas_place_list[place].name;
}

unsigned char atlas_place_get_entry_point(int place)
{
    if (place >= 15) {
        return 0;
    }

    return g_atlas_place_list[place].entry_point;
}

int atlas_place_get_pos(int place, int unused, float *x, float *y, float *z)
{
    AtlasPlace *entry = &g_atlas_place_list[place];
    int point = entry->point;

    if ((unsigned char)place >= 15) {
        return 0;
    }
    if (g_save.map_point_reached[entry->entry_point] == 0) {
        return 0;
    }

    *x = g_atlas_place_points[point].x;
    *y = g_atlas_place_points[point].y;
    *z = g_atlas_place_points[point].z;
    return 1;
}

int atlas_place_get_pos_any(int place, int unused, float *x, float *y, float *z)
{
    int point = g_atlas_place_list[place].point;

    if ((unsigned char)place >= 15) {
        return 0;
    }

    *x = g_atlas_place_points[point].x;
    *y = g_atlas_place_points[point].y;
    *z = g_atlas_place_points[point].z;
    return 1;
}

void atlas_place_get_stage_pos(int stage, float stage_x, float stage_y, float *x, float *y,
                               float *z)
{
    int point;

    switch (stage) {
        default:
        case 342:
        case 343:
        case 344:
        case 345:
        case 346:
        case 347:
        case 348:
        case 349:
            point = 0;
            break;

        case 300:
            if (stage_x > -225.0f) {
                point = 1;
            } else if (stage_y > 0.0f) {
                point = 2;
            } else {
                point = 0;
            }
            break;

        case 301:
        case 302:
        case 303:
            point = 3;
            break;

        case 304:
            point = 4;
            break;

        case 305:
            if (stage_x < -120.0f) {
                point = 5;
            } else if (stage_y < 200.0f) {
                point = 6;
            } else {
                point = 7;
            }
            break;

        case 306:
            if (stage_x < -1400.0f) {
                point = 8;
            } else if (stage_x < 50.0f) {
                point = 9;
            } else if (stage_x < 1700.0f) {
                point = 10;
            } else {
                point = 11;
            }
            break;

        case 307:
        case 308:
        case 309:
        case 310:
        case 311:
            point = 12;
            break;

        case 312:
            if (stage_x < -100.0f && stage_y < -260.0f) {
                point = 14;
            } else {
                point = 13;
            }
            break;

        case 313:
            point = 15;
            break;

        case 314:
        case 315:
            point = 16;
            break;

        case 316:
        case 317:
        case 318:
        case 319:
        case 320:
            point = 17;
            break;

        case 321:
            point = 18;
            break;

        case 322:
            point = 40;
            break;

        case 323:
            point = 20;
            break;

        case 324:
            point = 21;
            break;

        case 325:
            point = 22;
            break;

        case 326:
        case 327:
            point = 23;
            break;

        case 328:
        case 329:
            point = 24;
            break;

        case 330:
            point = 25;
            break;

        case 331:
            if (stage_x > 180.0f && stage_y < -550.0f) {
                point = 47;
            } else {
                point = 26;
            }
            break;

        case 332:
            point = 27;
            break;

        case 333:
            point = 28;
            break;

        case 334:
            point = 29;
            break;

        case 335:
            if (stage_x < -65.0f) {
                point = 30;
            } else if (stage_x < 180.0f) {
                point = 31;
            } else {
                point = 32;
            }
            break;

        case 336:
            if (stage_x < 0.0f) {
                point = 33;
            } else {
                point = 34;
            }
            break;

        case 337:
            point = 35;
            break;

        case 338:
            if (stage_x < 0.0f) {
                point = 36;
            } else {
                point = 37;
            }
            break;

        case 339:
            point = 38;
            break;

        case 340:
            point = 39;
            break;

        case 341:
            point = 48;
            break;

        case 350:
        case 351:
        case 352:
        case 353:
        case 354:
        case 355:
        case 356:
        case 357:
        case 358:
            point = 45;
            break;

        case 359:
        case 360:
        case 361:
        case 362:
        case 363:
        case 364:
        case 365:
        case 366:
        case 367:
        case 368:
        case 369:
        case 370:
        case 371:
        case 372:
            point = 44;
            break;

        case 373:
        case 374:
        case 375:
        case 376:
            point = 43;
            break;

        case 377:
        case 378:
        case 379:
        case 380:
        case 381:
            point = 46;
            break;
    }

    *x = g_atlas_place_points[point].x;
    *y = g_atlas_place_points[point].y;
    *z = g_atlas_place_points[point].z;
}
