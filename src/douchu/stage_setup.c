/*
 * Author: Makoto Yamaguchi
 */

#include "douchu/stage_setup.h"
#include "math_types.h"
#include "douchu/cam_main.h"
#include "douchu/pl_col.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/pl_main.h"
#include "douchu/stage_main.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/solid_atari.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/status_uni_tex/status_uni_tex.h"

// clang-format off

// <<<<< data >>>>>
StageFloor g_stage_setup_siro_floors_0[] = {
    { 0x00, 0, 0 }, { 0x0C, 0, 1 }, { 0x02, 0, 0 }, { 0x03, 0, 0 }, { 0x04, 0, 0 }, { 0x05, 0, 0 }, { 0x06, 0, 0 },
    { 0x07, 0, 0 }, { 0x08, 0, 0 }, { 0x09, 0, 0 }, { 0x0A, 1, 0 }, { 0x0B, 1, 0 }, { 0x0C, 1, 1 }, { 0x0D, 1, 0 },
    { 0x0E, 1, 0 }, { 0x0F, 1, 0 }, { 0x10, 1, 0 }, { 0x11, 1, 0 }, { 0x12, 1, 0 }, { 0x1A, 1, 2 }, { 0x14, 1, 0 },
    { 0x15, 1, 0 }, { 0x16, 2, 0 }, { 0x1A, 2, 2 }, { 0x28, 2, 0 }, { 0xFF, 0, 0 },
};

StageFloor g_stage_setup_siro_floors_1[] = {
    { 0x30, 0, 4 }, { 0x2F, 1, 0 }, { 0x31, 1, 0 }, { 0x32, 1, 0 }, { 0x33, 1, 0 }, { 0x34, 1, 0 }, { 0x35, 1, 0 },
    { 0x36, 1, 0 }, { 0x30, 1, 4 }, { 0x30, 1, 4 }, { 0x39, 1, 0 }, { 0x3A, 1, 0 }, { 0x3B, 1, 0 }, { 0x3C, 1, 3 },
    { 0x3C, 2, 3 }, { 0x3E, 2, 0 }, { 0x3F, 2, 0 }, { 0x40, 2, 0 }, { 0x41, 2, 0 }, { 0x42, 2, 0 }, { 0x43, 2, 0 },
    { 0x44, 2, 0 }, { 0x45, 2, 0 }, { 0x46, 2, 0 }, { 0x49, 2, 5 }, { 0x49, 3, 5 }, { 0xFF, 0, 0 },
};

StageFloor g_stage_setup_siro_floors_2[] = {
    { 0x5A, 0, 0 }, { 0x5B, 0, 0 }, { 0x5C, 0, 0 }, { 0x5D, 0, 0 }, { 0x5E, 0, 0 }, { 0x5F, 0, 0 }, { 0x60, 1, 0 },
    { 0x61, 1, 0 }, { 0x62, 1, 0 }, { 0x63, 1, 0 }, { 0x64, 1, 0 }, { 0x65, 1, 0 }, { 0x66, 1, 0 }, { 0x67, 1, 0 },
    { 0x6E, 1, 0 }, { 0x68, 2, 0 }, { 0x69, 2, 0 }, { 0x6A, 2, 0 }, { 0x6B, 2, 0 }, { 0x6C, 2, 0 }, { 0x6D, 2, 0 },
    { 0x6F, 2, 6 }, { 0x6F, 3, 6 }, { 0x70, 3, 0 }, { 0x71, 3, 0 }, { 0xFF, 0, 0 },
};

StageFloor g_stage_setup_siro_floors_3[] = {
    { 0x91, 0, 7 }, { 0x81, 1, 0 }, { 0x82, 1, 0 }, { 0x83, 1, 0 }, { 0x85, 1, 0 }, { 0x86, 1, 0 }, { 0x87, 1, 0 },
    { 0x89, 1, 0 }, { 0x91, 1, 7 }, { 0x98, 1, 8 }, { 0x8A, 2, 9 }, { 0x8B, 2, 0 }, { 0x8C, 2, 0 }, { 0x8D, 2, 0 },
    { 0x8E, 2, 0 }, { 0x90, 2, 0 }, { 0x91, 2, 7 }, { 0x91, 2, 7 }, { 0x94, 2, 0 }, { 0x95, 2, 0 }, { 0x96, 2, 0 },
    { 0x97, 2, 0 }, { 0x98, 2, 8 }, { 0x99, 2, 0 }, { 0x8A, 3, 9 }, { 0x9D, 3, 0 }, { 0xFF, 0, 0 },
};

StageFloor g_stage_setup_siro_floors_4[] = {
    { 0xB3, 0, 0 }, { 0xB4, 0, 0 }, { 0xBF, 0, 0 }, { 0xC0, 0, 0 }, { 0xC1, 0, 0 }, { 0xA8, 1, 0 }, { 0xA9, 1, 0 },
    { 0xAA, 1, 0 }, { 0xAB, 1, 0 }, { 0xAC, 1, 0 }, { 0xAD, 1, 0 }, { 0xAE, 1, 0 }, { 0xAF, 1, 0 }, { 0xB0, 1, 0 },
    { 0xB1, 1, 0 }, { 0xB2, 1, 0 }, { 0xB5, 1, 0 }, { 0xB6, 1, 0 }, { 0xB7, 1, 0 }, { 0xB8, 1, 0 }, { 0xB9, 1, 0 },
    { 0xBA, 1, 0 }, { 0xBB, 1, 0 }, { 0xBC, 1, 0 }, { 0xBD, 1, 0 }, { 0xBE, 1, 0 }, { 0xFF, 0, 0 },
};

StageFloor *g_stage_setup_siro_floors[5] = {
    g_stage_setup_siro_floors_0,
    g_stage_setup_siro_floors_1,
    g_stage_setup_siro_floors_2,
    g_stage_setup_siro_floors_3,
    g_stage_setup_siro_floors_4,
};

ObjSpritePart g_stage_setup_minimap_frames[] = {
    { 0xC001, 64, 32, 0, 0, 0x0, 0x0 },
    { 0xC002, 64, 64, 0, 0, 0x0, 0x0 },
    { 0xC003, 8, 8, 0, 0, 0x300, 0x300 },
    { 0xC004, 16, 32, 0, 0, 0x600, 0x0 },
};

ObjSpritePart g_stage_setup_minimap_arrows[] = {
    { 0xC005, 8, 8, 0, 0, 0x0, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x100, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x200, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x300, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x400, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x500, 0x300 },
    { 0xC003, 8, 8, 0, 0, 0x300, 0x300 },
    { 0xC003, 8, 8, 0, 0, 0x400, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x600, 0x0 },
    { 0xC005, 8, 8, 0, 0, 0x600, 0x100 },
    { 0xC005, 8, 8, 0, 0, 0x600, 0x200 },
    { 0xC005, 8, 8, 0, 0, 0x600, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x700, 0x0 },
    { 0xC005, 8, 8, 0, 0, 0x700, 0x100 },
    { 0xC005, 8, 8, 0, 0, 0x700, 0x200 },
    { 0xC005, 8, 8, 0, 0, 0x700, 0x300 },
};

ObjSpriteTex g_stage_setup_minimap_textures[] = {
    { 64, 32, 0x10, 0, 0, NULL, 0x0, 0 },
    { 64, 32, 0x10, 0, 0, (void *) WAVE_SEGMENT_ADDR, 0x0, 0 },
    { 64, 64, 0x1, 0, 0, (void *) WAVE_SEGMENT_ADDR, 0x0, 0 },
    { 64, 32, 0x10, 0, 0, g_status_tex_kiseru_silver, WAVE_STATUS_UNI_TEX, 0 },
    { 64, 32, 0x10, 0, 0, g_status_tex_onigiri, WAVE_STATUS_UNI_TEX, 0 },
    { 64, 32, 0x10, 0, 0, g_status_tex_camera, WAVE_STATUS_UNI_TEX, 0 },
};

unsigned short g_stage_setup_area_starts_douchu[6] = { 0, 6, 13, 20, 30, 0xFFFF };

unsigned short g_stage_setup_area_starts_siro[6] = { 0, 47, 90, 128, 168, 0xFFFF };

unsigned short g_stage_setup_area_starts_machi[6] = { 0, 9, 9, 23, 27, 0xFFFF };

StageIdleType g_stage_setup_idle_types[] = {
    { 0x12E, PL_IDLE_HOT }, { 0x12F, PL_IDLE_HOT }, { 0x14A, PL_IDLE_HOT },
    { 0x85, PL_IDLE_HOT }, { 0x8B, PL_IDLE_HOT }, { 0x95, PL_IDLE_HOT },
    { 0x97, PL_IDLE_HOT }, { 0xBB, PL_IDLE_HOT }, { 0x14B, PL_IDLE_COLD },
    { 0x14C, PL_IDLE_COLD }, { 0x14D, PL_IDLE_COLD }, { 0xFFFF, 0 },
};
// clang-format on

void stage_setup_light_init(Task *task, Obj *obj)
{
    stage_setup_light_color(0xFF, 0xFF, 0xFF);
    obj->pri = 0;
    obj->s_pri = 1;
    tsk_chg(stage_setup_light_follow);
}

void stage_setup_light_follow(Task *task, Obj *obj)
{
    float x;
    float y;
    float z;
    Task *player;
    Task *camera;
    ObjSolid *cam_obj;
    AnimeCamera *key;
    float dist;

    if (g_sys->pl_exists == 1 && (player = g_pl_1) != NULL) {
        camera = cam_main_get_cam(player);
        cam_obj = (ObjSolid *)camera->obj_head;
        key = (AnimeCamera *)(cam_obj->AModel & ANIME_REF_MASK);

        if (0) {
        }

        x = key->eye.x - key->at.x;
        y = key->eye.y - key->at.y;
        z = key->eye.z - key->at.z;
        solid_atari_rotate(0, 0x100, 0, &x, &y, &z);
        dist = _nsqrtf(x * x + y * y + z * z);
        x = x / dist * 50.0f;
        z = z / dist * 50.0f;
        x = key->eye.x + x - key->at.x;
        y = key->eye.y + 30.0f - key->at.y;
        z = key->eye.z + z - key->at.z;
        dist = _nsqrtf(x * x + y * y + z * z);
        x = x / dist * 10.0f;
        y = y / dist * 10.0f;
        z = z / dist * 10.0f;

        g_stage_main_light.dir[0] = x;
        g_stage_main_light.dir[1] = y;
        g_stage_main_light.dir[2] = z;
    }
}

void stage_setup_set_next_pos(unsigned short stage, unsigned short cam_yaw_step, short x, short y,
                              short z, unsigned short angle)
{
    g_sys->next_stage_no = stage;
    g_sys->next_pos.cam_yaw_step = cam_yaw_step;
    g_sys->next_pos.x = x;
    g_sys->next_pos.y = y;
    g_sys->next_pos.z = z;
    g_sys->next_pos.direction = angle;
}

void stage_setup_light_color(unsigned short r, unsigned short g, unsigned short b)
{
    g_stage_main_light.col[0] = r;
    g_stage_main_light.col[1] = g;
    g_stage_main_light.col[2] = b;
}

void stage_setup_set_pos_cam(unsigned short stage, short x, short y, short z, unsigned short angle,
                             int cam_dist, unsigned short cam_yaw)
{
    stage_setup_set_start_pos(stage, x, y, z, angle, 0);
    g_sys_real.stage_change_cam_dist = cam_dist;
    g_sys_real.stage_change_cam_yaw_step = cam_yaw;
    g_sys_real.stage_change_flags |= STAGE_CHANGE_SET_CAM;
}

void stage_setup_set_pos(unsigned short stage, short x, short y, short z, unsigned short angle)
{
    stage_setup_set_start_pos(stage, x, y, z, angle, 0);
}

void stage_setup_set_start_pos(unsigned short stage, short x, short y, short z,
                               unsigned short angle, unsigned char hide_cam)
{
    g_sys->next_stage_no = stage;
    g_sys->next_pos.x = x;
    g_sys->next_pos.y = y;
    g_sys->next_pos.z = z;
    g_sys->next_pos.direction = angle;
    PRINTF(("SET START POSI %d,%d,%d,%d \n", x, y, z, angle));

    if (hide_cam) {
        g_sys->stage_change_flags = STAGE_CHANGE_HIDE_CAM;
    } else {
        g_sys->stage_change_flags = STAGE_CHANGE_START;
    }
}

void stage_setup_visit(unsigned short scene)
{
    stage_setup_visit_mode(scene, 0);
}

void stage_setup_visit_mode(unsigned short scene, unsigned char hide_cam)
{
    g_sys->cont_pos.x = g_pl_1_sld->tx;
    g_sys->cont_pos.y = g_pl_1_sld->ty;
    g_sys->cont_pos.z = g_pl_1_sld->tz;
    g_sys->cont_pos.direction = g_pl_1->Pangle;
    g_sys->next_stage_no = scene;

    if (hide_cam) {
        g_sys->stage_change_flags = STAGE_CHANGE_SUSPEND_PL | STAGE_CHANGE_HIDE_CAM;
    } else {
        g_sys->stage_change_flags = STAGE_CHANGE_SUSPEND_PL;
    }
}

void stage_setup_go_back(void)
{
    stage_setup_go_back_mode(0);
}

void stage_setup_go_back_mode(unsigned char hide_cam)
{
    g_sys->next_stage_no = g_sys->prev_stage_no;
    g_sys->next_pos.x = g_sys->prev_pos.x;
    g_sys->next_pos.y = g_sys->prev_pos.y;
    g_sys->next_pos.z = g_sys->prev_pos.z;
    g_sys->next_pos.direction = g_sys->prev_pos.direction;
    PRINTF(("NEXT POSI %d,%d,%d,%d \n", g_sys->next_pos.x, g_sys->next_pos.y, g_sys->next_pos.z,
            g_sys->next_pos.direction));

    if (hide_cam) {
        g_sys->stage_change_flags = STAGE_CHANGE_HIDE_CAM;
    } else {
        g_sys->stage_change_flags = STAGE_CHANGE_START;
    }
}

void stage_setup_set_area(void)
{
    unsigned short i = 0;
    unsigned short place;
    StageFloor *stages;

    stage_setup_set_idle_type();

    if (g_sys->stage_group == STAGE_GROUP_DOUCHU || g_sys->stage_group == STAGE_GROUP_SIRO
        || g_sys->stage_group == STAGE_GROUP_MACHI) {
        if (g_sys->stage_group == STAGE_GROUP_DOUCHU) {
            while (g_stage_setup_area_starts_douchu[i] <= g_sys->stage_nai_no) {
                i++;
            }

            g_sys->area = i - 1;
            g_sys->SIRO_NO = g_sys->area;
        }

        if (g_sys->stage_group == STAGE_GROUP_SIRO) {
            while (g_stage_setup_area_starts_siro[i] <= g_sys->stage_nai_no) {
                i++;
            }

            g_sys->area = i - 1;
            g_sys->SIRO_NO = g_sys->area;
            PRINTF(("SIRO_NO PRINT %d \n", g_sys->SIRO_NO));
            i = 0;
            place = 0;

            stages = g_stage_setup_siro_floors[g_sys->SIRO_NO];
            while (stages[i].stage_no != g_sys->stage_no && stages[i].stage_no != 0xFF) {
                i++;
                place++;

                if (stages[i - 1].floor != stages[i].floor) {
                    place = 0;
                }
            }

            PRINTF(("SIRO_NO COUNT %d\n", i));

            if (stages[i].stage_no != 0xFF) {
                g_sys_real.floor_split = stages[i].split;
                if (g_sys_real.floor_split == 0) {
                    g_sys->floor = g_stage_setup_siro_floors[g_sys->SIRO_NO][i].floor;
                    g_sys->room = place;
                    PRINTF(("FLOOR_ROOM_NO %d\n", place));
                    g_save.area_map_flags[g_sys->SIRO_NO][g_sys->floor * 8 + g_sys->room / 8] |=
                        1 << (g_sys->room % 8);
                    PRINTF(
                        ("SIRO FLAG ON 1 %d,%d,%08x,%08x \n", g_sys->floor, g_sys->room,
                         g_save.area_map_flags[g_sys->SIRO_NO][g_sys->floor * 8 + g_sys->room / 8],
                         g_save.area_map_flags));
                }
            }
        }

        if (g_sys->stage_group == STAGE_GROUP_MACHI) {
            while (g_stage_setup_area_starts_machi[i] <= g_sys->stage_nai_no) {
                i++;
            }

            g_sys->area = i - 1;
            g_sys->SIRO_NO = g_sys->area;
        }
    }
}

void stage_setup_load_stage_pl(Task *parent, unsigned short stage_no)
{
    unsigned short saved_no;
    unsigned short saved_nai_no;
    unsigned short saved_group;

    g_sys->next_stage_no = g_sys->next_pos.x = g_sys->next_pos.y = g_sys->next_pos.z = 0;
    g_sys->next_pos.direction = 0;
    saved_no = g_sys->stage_no;
    saved_group = g_sys->stage_group;
    saved_nai_no = g_sys->stage_nai_no;
    g_sys->stage_no = stage_no;

    PRINTF(("DEBUG 1\n"));
    stage_main_set_stage();
    PRINTF(("DEBUG 2\n"));
    stage_main_find_wave_base();
    PRINTF(("DEBUG 3\n"));
    stage_main_load_waves(0);

    PRINTF(("DEBUG 4\n"));
    g_sys->skybox_mgr_task = NULL;

    if (((unsigned int *)
             g_stage_main_backdrops[g_sys->table_stage_group])[g_sys->table_stage_nai_no]
        != 0) {
        g_sys->skybox_mgr_task = tsk_create_last_from(parent, stage_main_backdrop_init, 0);
    }

    PRINTF(("DEBUG 5\n"));
    stage_main_set_vram();
    PRINTF(("DEBUG 6\n"));
    g_sys->stage_solid = (ObjSolid *)obj_alloc_back(parent, 2, 1);
    stage_main_set_model(parent, g_sys->stage_solid);
    PRINTF(("DEBUG 7\n"));
    stage_setup_start_pl(parent);

    g_sys->stage_no = saved_no;
    g_sys->stage_group = saved_group;
    g_sys->stage_nai_no = saved_nai_no;
}

void stage_setup_start_pl_no_stage(Task *task)
{
    g_vram_planes = NULL;
    g_vram_nodes = NULL;
    stage_setup_start_pl(task);
}

void stage_setup_start_pl(Task *task)
{
    g_ene_mgr.main_task = NULL;
    g_ene_mgr.col_root = NULL;
    g_ene_mgr.water_root = NULL;
    g_ene_mgr.target_root = NULL;
    g_ene_mgr.touch_root = NULL;
    g_ene_mgr.enemy_root = NULL;
    g_ene_mgr.ride_root = NULL;
    g_ene_mgr.attack_root = NULL;

    pl_init_load_wave_list();
    g_sys->pl_event_mode = 1;
    g_sys->pl_exists = 0;
    g_stats.pl_count = 1;
    pl_init_clear_globals();
    g_pl_tasks[0] = tsk_create_last_from(task, pl_main_starter_init, 0);
}

void stage_setup_place_pl(void)
{
    pl_init_reset_to_entry();
    g_sys->pl_input_locked = 1;
}

void stage_setup_add_stage(Task *task, unsigned short stage_no)
{
    unsigned short saved_no = g_sys->stage_no;
    unsigned short saved_nai_no = g_sys->stage_nai_no;
    unsigned short saved_group = g_sys->stage_group;

    g_sys->pl_exists = 0;
    g_sys->stage_no = stage_no;
    stage_main_set_stage();
    stage_main_find_wave_base();
    stage_main_load_waves(0);

    g_sys->stage_add_solid = (ObjSolid *)obj_alloc_back(task, 2, 1);
    stage_main_set_model(task, g_sys->stage_add_solid);
    g_sys->stage_no = saved_no;
    g_sys->stage_nai_no = saved_nai_no;
    g_sys->stage_group = saved_group;
}

void stage_setup_load_stage(Task *task, unsigned short stage_no)
{
    unsigned short saved_no = g_sys->stage_no;
    unsigned short saved_nai_no = g_sys->stage_nai_no;
    unsigned short saved_group = g_sys->stage_group;

    g_sys->stage_no = stage_no;
    g_sys->pl_exists = 0;
    PRINTF(("DEBUGS 1\n"));
    stage_main_set_stage();
    PRINTF(("DEBUGS 2\n"));
    stage_main_find_wave_base();
    PRINTF(("DEBUGS 3\n"));
    stage_main_load_waves(0);
    g_sys->skybox_mgr_task = NULL;

    if (((unsigned int *)
             g_stage_main_backdrops[g_sys->table_stage_group])[g_sys->table_stage_nai_no]
        != 0) {
        g_sys->skybox_mgr_task = tsk_create_last_from(task, stage_main_backdrop_init, 0);
    }

    PRINTF(("DEBUG 5\n"));
    stage_main_set_vram();
    PRINTF(("DEBUG 6\n"));
    stage_main_set_model(task, (ObjSolid *)obj_alloc_back(task, 2, 1));

    PRINTF(("DEBUG 7\n"));
    g_sys->stage_no = saved_no;
    g_sys->stage_nai_no = saved_nai_no;
    g_sys->stage_group = saved_group;
}

void stage_setup_get_backdrop_pos(float *out, Vec3f *dir, float width, float height)
{
    unsigned short pitch;
    unsigned short yaw;

    if (dir->x == 0.0f && dir->z == 0.0f) {
        yaw = 0;
    } else {
        yaw = trig_atan2(dir->x, dir->z) & ANGLE_MASK;
    }

    pitch = trig_atan2(dir->y, _nsqrtf(dir->z * dir->z + dir->x * dir->x)) & ANGLE_MASK;
    out[0] = width - width / 1024 * yaw;

    // clang-format off
    if (pitch <= 0x100) { out[1] = height / 2 - (height / 4 - height / 4 / 256 * pitch);
    } else {
        out[1] = height / 2 - (height / 4 + height / 4 / 256 * (0x400 - pitch));
    }
    // clang-format on
}

void OBJ_KIRIKAE_HIT(unsigned short state, Task *wall_task)
{
    if (g_sys->stage_change_flags == 0 && g_sys->trigger_id == 0) {
        PRINTF(("OBJ_KIRIKAE_HIT \n"));

        if (state == WALL_EXIT_DOOR && wall_task != NULL) {
            wall_task->Estage_change_hit = 1;
        } else if (state == WALL_EXIT) {
            PRINTF(("VRAM HIT %d \n", state));
            g_sys->trigger_id = state;
        }
    }
}

void stage_setup_hurt_pl(void)
{
    g_sys_real.pl_dead = PL_DEAD_HEALTH;
}

void stage_setup_stop_pl(void)
{
    g_pl_tasks[0]->status |= TASK_STATUS_SUSPEND_UPDATE;
    stage_setup_lock_input();
}

void stage_setup_lock_input(void)
{
    g_sys->pl_input_locked = 1;
    stage_setup_clear_pad();
}

void stage_setup_clear_pad(void)
{
    g_sys_real.pl_controller[0].btn_held_down = 0;
    g_sys_real.pl_controller[0].btn_pressed = 0;
    g_sys_real.pl_controller[0].stick_raw_x = 0;
    g_sys_real.pl_controller[0].stick_raw_y = 0;
    g_sys_real.pl_controller[0].stick_magnitude = 0.0f;
    g_sys_real.pl_controller[0].stick_x = 0.0f;
    g_sys_real.pl_controller[0].stick_y = 0.0f;
}

void stage_setup_update_floor(void)
{
    int set = 1;

    if (g_sys_real.stage_group != STAGE_GROUP_SIRO) {
        return;
    }

    switch (g_sys_real.floor_split) {
        case 0:
            set = 0;
            break;

        case 1:
#ifdef JAPAN_0
            if (-80.0f < g_pl_1_sld->ty) {
#else
            if (-150.0f < g_pl_1_sld->ty) {
#endif

                g_sys->floor = 1;
                g_sys->room = 2;
            } else {
                g_sys->floor = 0;
                g_sys->room = 1;
            }
            break;

        case 2:
            if (-80.0f < g_pl_1_sld->ty) {
                g_sys->floor = 2;
                g_sys->room = 1;
            } else {
                g_sys->floor = 1;
                g_sys->room = 9;
            }
            break;

        case 3:
            if (130.0f < g_pl_1_sld->ty) {
                g_sys->floor = 2;
                g_sys->room = 0;
            } else {
                g_sys->floor = 1;
                g_sys->room = 12;
            }
            break;

        case 4:
            if (120.0f < g_pl_1_sld->ty) {
                if (-100.0f < g_pl_1_sld->tz) {
                    g_sys->floor = 1;
                    g_sys->room = 8;
                } else {
                    g_sys->floor = 1;
                    g_sys->room = 7;
                }
            } else {
                g_sys->floor = 0;
                g_sys->room = 0;
            }
            break;

        case 5:
            if (305.0f < g_pl_1_sld->ty) {
                g_sys->floor = 3;
                g_sys->room = 0;
            } else {
                g_sys->floor = 2;
                g_sys->room = 10;
            }
            break;

        case 6:
            if (392.0f < g_pl_1_sld->ty) {
                g_sys->floor = 3;
                g_sys->room = 0;
            } else {
                g_sys->floor = 2;
                g_sys->room = 6;
            }
            break;

        case 7:
            if (-115.0f < g_pl_1_sld->ty) {
                if (283.0f < g_pl_1_sld->tx) {
                    g_sys->floor = 2;
                    g_sys->room = 7;
                } else {
                    g_sys->floor = 2;
                    g_sys->room = 6;
                }
            } else if (-372.0f < g_pl_1_sld->ty) {
                g_sys->floor = 1;
                g_sys->room = 7;
            } else {
                g_sys->floor = 0;
                g_sys->room = 0;
            }
            break;

        case 8:
            if (-120.0f < g_pl_1_sld->ty) {
                g_sys->floor = 2;
                g_sys->room = 12;
            } else {
                g_sys->floor = 1;
                g_sys->room = 8;
            }
            break;

        case 9:
            if (100.0f < g_pl_1_sld->ty) {
                g_sys->floor = 3;
                g_sys->room = 0;
            } else {
                g_sys->floor = 2;
                g_sys->room = 0;
            }
            break;
    }

    if (set) {
        g_save.area_map_flags[g_sys->SIRO_NO][g_sys->floor * 8 + g_sys->room / 8] |=
            1 << (g_sys->room % 8);
    }
}

void stage_setup_set_idle_type(void)
{
    unsigned char i;

    g_sys_real.stage_pl_idle_type = PL_IDLE_NORMAL;
    i = 0;
    while (g_stage_setup_idle_types[i].stage_no != 0xFFFF) {
        if (g_sys_real.stage_no == g_stage_setup_idle_types[i].stage_no) {
            g_sys_real.stage_pl_idle_type = g_stage_setup_idle_types[i].type;
            return;
        }

        i++;
    }
}

double stage_setup_atan(double x)
{
    double r;
    int sign;
    int i;

    r = 0.0;

    if (x > 1.0) {
        sign = 1;
        x = 1.0 / x;
    } else if (x < -1.0) {
        sign = -1;
        x = 1.0 / x;
    } else {
        sign = 0;
    }

    for (i = 24; i > 0; i--) {
        r = (i * i * x * x) / ((2 * i + 1) + r);
    }

    if (sign > 0) {
        return 1.57079632 - x / (1.0 + r);
    }
    if (sign < 0) {
        return -1.57079632 - x / (1.0 + r);
    }

    return x / (1.0 + r);
}
