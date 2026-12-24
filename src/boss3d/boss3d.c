/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/boss3d.h"
#include "boss3d/boss3d_battle.h"
#include "sys/amem.h"
#include "sys/demo.h"
#include "sys/game_step.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"

void boss3d_main(void)
{
    void (*steps[3])(void) = { boss3d_init, boss3d_run, boss3d_end };

    steps[g_sys->mode]();
}

void boss3d_init(void)
{
    string_clear_all();
    g_sys->mode_frame_count = 0;
    obj_init_all();

    if (g_sys->demo_mode != DEMO_MODE_STAFF_ROLL) {
        tsk_init(boss3d_battle_init);
    } else {
        tsk_init(boss3d_battle_staff_roll_init);
    }

    obj_alloc_init();
    game_step_next_mode();
}

void boss3d_run(void)
{
    dispatcher();

    if (g_sys->controller[0].btn_pressed & START_BUTTON) {
        game_step_next_mode();
    }

    g_sys->mode_frame_count++;
}

void boss3d_end(void)
{
    string_clear_all();
    amem_free(g_sys->memory_blocks, boss3D_all_work);
    g_sys->mode_end = 1;
}
