/*
 * Author: Masahiro Yamamoto
 */

#include "diary/pak_check.h"
#include "bomber/bomber.h"
#include "sys/joypad.h"
#include "sys/pak.h"
#include "sys/sys.h"
#include "sys/yamamoto.h"

// clang-format off

// <<<<< data >>>>>
#if defined(JAPAN_0) || defined(JAPAN_1)
static unsigned short warning_text[] = { 0x16, 0xF, 0x17, 0x15, 0xD4, 0xD4, 0 };

static unsigned short problem_text[] = { 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x23, 0xF6, 0xF7, 0x40, 0xE, 0x35,
    0x2C, 0x1A, 0x1, 0x14, 0x1E, 0x3B, 0x21, 0x18, 0x19, 0x104, 0x2C, 0x37, 0x20, 0xF, 0x22, 0xF, 0x13, 0x128, 0x2C,
    0x1D, 0x27, 0x1, 0x9D, 0xAF, 0x6D, 0x40, 0x17, 0x39, 0x37, 0x20, 0xF, 0x2C, 0x1A, 0 };

static unsigned short reconnect_text[] = { 0xE8, 0x105, 0x106, 0x19, 0x22, 0x12, 0x1A, 0 };

static unsigned short restore_text[] = { 0xE8, 0x9D, 0xAF, 0x6D, 0x3A, 0x107, 0x108, 0x1A, 0x36, 0 };

static unsigned short restore_note_text[] = { 0x102, 0x9D, 0xAF, 0x6D, 0x3A, 0x107, 0x108, 0x1A, 0x36, 0x109, 0x10A, 0x128, 0x67,
    0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x10B, 0x1, 0x3, 0x26, 0x10D, 0x9D, 0xAF, 0x6D, 0x40, 0x10C, 0x11,
    0x36, 0x109, 0x10A, 0x40, 0xE, 0x35, 0x2C, 0x1A, 0x103, 0 };

static unsigned short failed_text[] = { 0x107, 0x108, 0x4D, 0x14, 0x2C, 0x1B, 0x3B, 0x4D, 0x19, 0x1D, 0 };

static unsigned short power_off_text[] = { 0x10E, 0x10F, 0x3A, 0x14, 0x3C, 0x20, 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C,
    0x65, 0x3A, 0x1, 0x3, 0x3, 0x3, 0x18, 0x19, 0x22, 0x12, 0x19, 0x20, 0x15, 0x4A, 0x18, 0xF, 0 };
#else
static unsigned char *warning_text = (unsigned char *) "WARNING";

static unsigned char *problem_text = (unsigned char *) "There is a problem with the Controller Pak.\001Either the Controller Pak is not connected\001properly or the data has been destroyed.";

static unsigned char *reconnect_text = (unsigned char *) "/Reconnect Controller Pak";

static unsigned char *restore_text = (unsigned char *) "/Restore data";

static unsigned char *restore_note_text = (unsigned char *) "(If restoring data, data inside\001 the Controller Pak may be erased.)";

static unsigned char *failed_text = (unsigned char *) "Restoration was unsuccessful.";

static unsigned char *power_off_text = (unsigned char *) "Please turn the Power Switch off\001and reconnect the Controller Pak.";
#endif
// clang-format on

int pak_is_alive(void)
{
    static unsigned char state;
    static unsigned char choice;
    static short timer;
    int status;

    switch (state) {
        case PAK_CHECK_START:
            status = pak_start();
#if defined(JAPAN_0) || defined(JAPAN_1)
            if (status != 0 && status != 1 && status != PAK_ERR_VIB_PAK) {
                state = PAK_CHECK_MENU;
                break;
            }
            PRINTF(("pak_is_alive: "));
            PRINTF(("パックに異常なし \n"));
            return 1;
#else
            PRINTF(("pak_is_alive:(%d) ", status));
            if (g_joypad_status[0].errno & CONT_NO_RESPONSE_ERROR) {
                state = PAK_CHECK_NO_CONTROLLER;
                break;
            }
            switch (status) {
                default:
                    state = PAK_CHECK_MENU;
                    break;
                case 0:
                case 1:
                case PAK_ERR_VIB_PAK:
                    PRINTF(("パックに異常なし \n"));
                    return 1;
                case PAK_ERR_NO_CONTROLLER:
                    state = PAK_CHECK_NO_CONTROLLER;
                    break;
            }
            break;

        case PAK_CHECK_NO_CONTROLLER:
            g_glistp = yamamoto_begin_text(g_glistp);
            yamamoto_set_font_size(8, 12, 2, 2);
            g_glistp = yamamoto_set_font_pal(g_glistp, 6);
            g_glistp = yamamoto_draw_text(g_glistp, 110, 90, (unsigned char *)"No controller.");
            yamamoto_set_font_size(8, 12, 1, 2);
            g_glistp = yamamoto_set_font_pal(g_glistp, 0);
            g_glistp = yamamoto_draw_text(
                g_glistp, 40, 110,
                (unsigned char *)"Please connect controller to socket 1\001and press RESET.");
            break;
#endif
        case PAK_CHECK_MENU:
            g_glistp = yamamoto_begin_fill(g_glistp);
#if defined(JAPAN_0) || defined(JAPAN_1)
            g_glistp =
                yamamoto_fill_rect(g_glistp, 119, choice * 16 + 135, 110, 12, 0, 0, 255, 255);
            g_glistp = yamamoto_set_font_pal(g_glistp, 0);
            g_glistp = yamamoto_begin_text(g_glistp);
            yamamoto_set_font_size(14, 14, 2, 2);
            g_glistp = yamamoto_draw_text(g_glistp, 118, 40, warning_text);
            yamamoto_set_font_size(10, 12, 2, 4);
            g_glistp = yamamoto_draw_text(g_glistp, 56, 64, problem_text);
            yamamoto_set_font_size(10, 10, 2, 4);
            g_glistp = yamamoto_draw_text(g_glistp, 120, 136, reconnect_text);
            g_glistp = yamamoto_draw_text(g_glistp, 120, 152, restore_text);
            yamamoto_set_font_size(8, 10, 1, 2);
            g_glistp = yamamoto_draw_text(g_glistp, 56, 180, restore_note_text);
#else
            g_glistp = yamamoto_fill_rect(g_glistp, 79, choice * 16 + 135, 172, 12, 0, 0, 255, 255);
            g_glistp = yamamoto_set_font_pal(g_glistp, 0);
            g_glistp = yamamoto_begin_text(g_glistp);
            yamamoto_set_font_size(8, 12, 2, 2);
            g_glistp = yamamoto_draw_text(g_glistp, 126, 40, warning_text);
            yamamoto_set_font_size(8, 12, 1, 4);
            g_glistp = yamamoto_draw_text(g_glistp, 22, 64, problem_text);
            yamamoto_set_font_size(8, 12, 1, 4);
            g_glistp = yamamoto_draw_text(g_glistp, 80, 136, reconnect_text);
            g_glistp = yamamoto_draw_text(g_glistp, 80, 152, restore_text);
            yamamoto_set_font_size(8, 12, 1, 2);
            g_glistp = yamamoto_draw_text(g_glistp, 46, 180, restore_note_text);
#endif

            if (g_sys->controller[0].btn_pressed & A_BUTTON) {
                switch (choice) {
                    case 0:
                        state = PAK_CHECK_POWER_OFF;
                        break;

                    case 1:
                        if (pak_repair_id() == 0) {
                            state = PAK_CHECK_START;
                        } else {
                            state = PAK_CHECK_FAILED;
                            timer = 0;
                        }
                        break;
                }
            }

            if (g_sys->controller[0].stick_raw_y > 40) {
                choice = 0;
            } else if (g_sys->controller[0].stick_raw_y < -40) {
                choice = 1;
            }

            if (g_sys->controller[0].btn_pressed & U_JPAD) {
                choice = 0;
            } else if (g_sys->controller[0].btn_pressed & D_JPAD) {
                choice = 1;
            }
            break;

        case PAK_CHECK_POWER_OFF:
            g_glistp = yamamoto_begin_text(g_glistp);
#if defined(JAPAN_0) || defined(JAPAN_1)
            yamamoto_set_font_size(10, 12, 2, 4);
            g_glistp = yamamoto_draw_text(g_glistp, 64, 106, power_off_text);
#else
            yamamoto_set_font_size(8, 12, 1, 4);
            g_glistp = yamamoto_draw_text(g_glistp, 50, 106, power_off_text);
#endif
            break;

        case PAK_CHECK_FAILED:
            g_glistp = yamamoto_begin_text(g_glistp);
#if defined(JAPAN_0) || defined(JAPAN_1)
            yamamoto_set_font_size(10, 12, 2, 4);
            g_glistp = yamamoto_draw_text(g_glistp, 100, 114, failed_text);
#else
            yamamoto_set_font_size(8, 12, 1, 4);
            g_glistp = yamamoto_draw_text(g_glistp, 60, 114, failed_text);
#endif

            if (timer > 90) {
                state = PAK_CHECK_START;
            }

            timer++;
            break;
    }

    return 0;
}
