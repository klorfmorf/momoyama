/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_tree.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_props.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/tsk.h"
#include "data/gfx/bomber_prop/bomber_prop.h"

void bomber_tree_init(Task *task, ObjSolid *obj)
{
    obj->AModel = ANIME_MODEL(g_bomber_prop_tree_dl);
    obj->init_glist = g_bomber_dl_model;
    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 30.0f, 55.0f, 0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_tree_main);
}

void bomber_tree_main(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    Vec3f up;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_tree_defeat);
        return;
    }

    if (bomber_util_is_out(task)) {
        bomber_props_remove(task);
        return;
    }

    bomber_util_place_models(task);
    game = BOMBER_WORK(task)->game;
    up.x = 0.0f;
    up.z = 0.0f;
    up.y = 1.0f;

    math_normalize(&up);
    math_tilt_rotation(
        &obj->rx, &up, 0,
        math_angle_to_point(obj, &up, game->camera.eye.x, game->camera.eye.y, game->camera.eye.z),
        0);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_tree_defeat(Task *task, ObjSolid *obj)
{
    Vec3f pos;
    Vec3f *p = &pos;
    unsigned short rot_x;
    unsigned short rot_y;
    unsigned short rot_z;

    p->x = obj->sx * 10.0 * 0;
    p->y = obj->sy * 10.0 * 27.0;
    p->z = obj->sz * 10.0 * 0;

    rot_x = obj->rx;
    rot_y = obj->ry;
    rot_z = obj->rz;
    solid_atari_rotate(rot_x, rot_y, rot_z, &p->x, &p->y, &p->z);
    bomber_util_create_burst(task, NULL, 25.0f, 4, 0, 0x57, 0x2B, 0x80, p->x + BOMBER_WORK(task)->x,
                             p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 32.0f, 0, 0,
                             0xC0, 0x300);
    bomber_spark_create(task, 0, 82.5f, 1, 0xC0, p->x + BOMBER_WORK(task)->x,
                        p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_oil(task, 1);
    bomber_props_remove(task);
}
