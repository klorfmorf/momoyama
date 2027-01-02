/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber.h"
#include "bomber/bomber_demo_keys.h"
#include "bomber/bomber_pl.h"
#include "bomber/bomber_util.h"
#include "sys/amem.h"
#include "sys/fade.h"
#include "sys/game_step.h"
#include "sys/joypad.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"

// clang-format off

// <<<<< data >>>>>
void (*g_bomber_steps[])(void) = {
    bomber_init,
    bomber_run,
    bomber_end,
};
// clang-format on

void bomber_main(void)
{
    g_bomber_steps[g_sys->mode]();
}

void bomber_init(void)
{
    game_step_next_mode();
    string_clear_all();
    g_sys->mode_frame_count = 0;
    obj_init_all();
    obj_alloc_init();
    tsk_init(Bomber_game);
}

void bomber_run(void)
{
    g_sys->mode_frame_count++;

    if (g_sys->controller[0].btn_pressed & START_BUTTON) {
        game_step_next_mode();
    } else {
        dispatcher();
    }
}

void bomber_end(void)
{
    g_sys->mode_end = 1;
    string_clear_all();
}

void Bomber_game(Task *task, ObjSolid *obj)
{
    int pad;
    unsigned char room = g_sys->stage_nai_no;
    BomberGame *game;
    Task *player;

    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    wave_uty_init();
    wave_uty_load_list(g_bomber_util_waves[room]);

    if (room == BOMBER_ROOM_DEMO) {
        g_sys->disable_graphics_tasks = 0;
        connect_magicfix();
    }

    game = amem_alloc(g_sys->memory_blocks, sizeof(BomberGame));
    if (game == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    g_sys->culling_disabled = 0;
    g_sys->layers[9].sort_flags |= LAYER_SORT_REVERSE;
    g_sys->layers[10].sort_flags |= LAYER_SORT_REVERSE;

    if (g_sys->stage_nai_no == BOMBER_ROOM_WATER) {
        g_sys->layers[8].sort_flags |= LAYER_SORT_REVERSE;
    }

    if (g_sys->stage_nai_no == BOMBER_ROOM_DEMO) {
        game->ryo = 9999;
        g_okutani_rand_state[0] = 0;
        joypad_clear_demo_keys();
        joypad_set_demo_keys(0, g_bomber_demo_keys);
    }

    BOMBER_WORK(task)->game = game;
    game->flags = 0;
    PRINTF_DEAD(("Bomber_game start\n"));
    game->flags = BOMBER_GAME_COURSE_MOVES | BOMBER_GAME_FIXED_SPEED | BOMBER_GAME_BEFORE_GOAL;
    game->frame = 0;
    game->se_flags = 0;
    game->last_burst_se = 0;
    game->last_big_burst_se = 0;
    game->next_hit_id = 0;
    game->ene_count = 0;
    game->prop_count = 0;
    game->big_count = 0;
    game->shot_count = 0;
    game->ball_count = 0;
    game->shake_count = 0;
    game->shake_length = 0;
    game->shake_timer = 0;
    game->dl_used[0] = 0;
    game->dl_used[1] = 0;
    game->dl_used[2] = 0;
    game->dl_used[3] = 0;
    game->flags |= BOMBER_GAME_READY;
    game->shake_size = 0.0f;

    player = tsk_create(bomber_pl_init, 0);
    BOMBER_WORK(player)->game = game;
    game->pl = player;
    game->controller = 0;

    if (room == BOMBER_ROOM_DEMO) {
        game->distance = 26600000;
        game->scroll_z = 2660.0f;
    } else {
        game->distance = 0;
        game->scroll_z = 0.0f;
    }

    bomber_util_create_course(game);
    bomber_util_create_cam(game);
    bomber_util_create_backdrop(game);
    bomber_util_create_lights(game);
    bomber_util_create_shots(game);
    bomber_util_create_bigs(game);
    bomber_util_create_props(game);
    bomber_util_create_enemies(game);
    bomber_util_create_balls(game);
    bomber_util_create_effects(game);
    bomber_util_create_hit(game);

    if (room != BOMBER_ROOM_DEMO) {
        bomber_util_create_gauge(game);
    }

    tsk_chg(bomber_wait_start);
    PRINTF(("Bomber_game exit\n"));
    PRINTF((""));
    PRINTF((""));
}

void bomber_wait_start(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;

    game->frame++;

    if (!(game->flags & BOMBER_GAME_BEFORE_GOAL)) {
        tsk_chg(bomber_wait_goal);
    }

    game->se_flags = 0;
}

void bomber_wait_goal(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *player = game->pl;

    game->frame++;

    if (game->goal_z <= BOMBER_WORK(player)->z) {
        tsk_chg(bomber_wait_finish);
        game->flags |= BOMBER_GAME_GOAL_REACHED;
    }

    game->se_flags = 0;
}

void bomber_wait_finish(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;

    game->frame++;

    if (game->flags & BOMBER_GAME_GOAL_DONE) {
        tsk_chg(bomber_save_results);
        fade_create_clear(task);
    }

    game->se_flags = 0;
}

void bomber_save_results(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    unsigned short result;

    game->frame++;

    if (fade_out_by(task, 16) == 0) {
        tsk_chg(bomber_end_wait);
        game->end_timer = 5;
        tsk_kill_children(task);

        result = game->oil + 15;
        result = result >> 4;
        if (result > 700) {
            result = 700;
        }

        g_save.inpact_oil = result;
        g_save.inpact_money = game->ryo;
    }

    game->se_flags = 0;
}

void bomber_end_wait(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    short timer = game->end_timer;

    if (timer != 0) {
        timer--;
        game->end_timer = timer;

        if (timer != 0) {
            warp_after_boss();
        }
    }
}
