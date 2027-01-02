/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_rock.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/rock/rock.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_rock_put_steps[] = {
    bomber_rock_put,
    bomber_rock_put,
};

TaskFunc g_bomber_rock_move_steps[] = {
    bomber_rock_move,
    bomber_rock_move,
};

TaskFunc g_bomber_rock_draw_steps[] = {
    bomber_rock_draw,
    bomber_rock_draw,
};
// clang-format on

void bomber_rock_init(Task *effect, ObjSolid *obj)
{
    BOMBER_ROCK_WORK(effect)->unk_34 = 0;
    tsk_chg_run(bomber_rock_main);
}

void bomber_rock_main(Task *effect, ObjSolid *obj)
{
    g_bomber_rock_move_steps[BOMBER_ROCK_WORK(effect)->move](effect, obj);
    g_bomber_rock_draw_steps[BOMBER_ROCK_WORK(effect)->mode](effect, (ObjSolid *)effect->obj_head);

    if (effect->obj_head == NULL) {
        tsk_kill_self_and_children();
    }
}

void bomber_rock_move(Task *effect, ObjSolid *obj)
{
    float ground;
    float vel_y;
    float y;
    float z;
    float prev_y;

    while (obj != NULL) {
        obj->tx += BOMBER_ROCK_SOLID_WORK(obj)->vel_x;
        vel_y = BOMBER_ROCK_SOLID_WORK(obj)->vel_y;
        y = obj->ty;
        z = obj->tz;
        prev_y = y;
        y += vel_y;
        vel_y += -0.4;
        z += BOMBER_ROCK_SOLID_WORK(obj)->vel_z;
        obj->tz = z;

        BOMBER_WORK(effect)->x = obj->tx * 10.0;
        BOMBER_WORK(effect)->y = y * 10.0;
        BOMBER_WORK(effect)->z = z * 10.0;

        if (bomber_util_is_out(effect)) {
            bomber_util_free_dl(effect, obj);
            obj = (ObjSolid *)obj_alloc_free_from(effect, &obj->header, 1);
        } else {
            ground = bomber_util_get_ground_y_scaled(z, 0.0f);
            if (ground >= 0.0f && ground >= y && prev_y >= 0.0f) {
                y = ground;
                vel_y = -(vel_y / 2);

                if (BOMBER_ROCK_SOLID_WORK(obj)->timer != 0
                    && BOMBER_ROCK_WORK(effect)->mode == 0) {
                    BOMBER_ROCK_SOLID_WORK(obj)->timer--;
                }
            }

            obj->ty = y;
            BOMBER_ROCK_SOLID_WORK(obj)->vel_y = vel_y;
            obj->rx = (BOMBER_ROCK_SOLID_WORK(obj)->spin[0] + obj->rx) & 0x3FF;
            obj->ry = (BOMBER_ROCK_SOLID_WORK(obj)->spin[1] + obj->ry) & 0x3FF;
            obj = (ObjSolid *)obj->header.next;
        }
    }
}

void bomber_rock_put(Task *effect, ObjSolid *obj)
{
    int spin;

    obj->tx = BOMBER_ROCK_WORK(effect)->x * 0.1;
    obj->ty = BOMBER_ROCK_WORK(effect)->y * 0.1;
    obj->tz = BOMBER_ROCK_WORK(effect)->z * 0.1;
    spin = okutani_rand(8);
    spin -= 4;

    if (spin >= 0) {
        spin++;
    }

    BOMBER_ROCK_SOLID_WORK(obj)->spin[0] = spin * 32;
    spin = okutani_rand(8);
    spin -= 4;

    if (spin >= 0) {
        spin++;
    }

    BOMBER_ROCK_SOLID_WORK(obj)->spin[1] = spin * 32;
}

void bomber_rock_draw(Task *effect, ObjSolid *obj)
{
    unsigned char alpha;
    Gfx *dl;
    unsigned char depth;

    if (g_sys->stage_nai_no == BOMBER_ROOM_WATER) {
        depth = 8;
    } else {
        depth = 9;
    }

    while (obj != NULL) {
        alpha = BOMBER_ROCK_SOLID_WORK(obj)->alpha;
        if (!alpha) {
            if (BOMBER_ROCK_SOLID_WORK(obj)->timer != 0) {
                obj->header.pri = bomber_util_get_depth_pri(obj->tz * 10.0, effect);
                obj = (ObjSolid *)obj->header.next;
                continue;
            }

            BOMBER_ROCK_SOLID_WORK(obj)->fade_step = (256 - alpha) / 8;
            obj->header.pri = depth;
        }

        if (BOMBER_ROCK_SOLID_WORK(obj)->fade_step >= 256 - alpha) {
            bomber_util_free_dl(effect, obj);
            obj = (ObjSolid *)obj_alloc_free_from(effect, &obj->header, 1);
        } else {
            alpha += BOMBER_ROCK_SOLID_WORK(obj)->fade_step;
            BOMBER_ROCK_SOLID_WORK(obj)->alpha = alpha;
            dl = (Gfx *)((unsigned int)obj->init_glist & ANIME_ADDR_MASK);
            gSPDisplayList(dl++, g_bomber_dl_rock_2);
            gDPSetEnvColor(dl++, 0, 0, 0, alpha);
            gDPSetColor(dl++, G_SETPRIMCOLOR, BOMBER_EFFECT_COLOR(effect));
            gSPEndDisplayList(dl++);
            obj = (ObjSolid *)obj->header.next;
        }
    }
}

Task *bomber_rock_create(Task *task, unsigned char mode, float size, unsigned char alpha,
                         short timer, unsigned char r, unsigned char g, unsigned char b,
                         unsigned char a, unsigned short yaw, unsigned short pitch, float speed,
                         float x, float y, float z, float offset_x, float offset_y, float offset_z)
{
    BomberGame *game;
    Task *parent;
    Task *burst;
    ObjSolid *particle;
    Gfx *list;
    Gfx *dl;
    float scale;
    float vel_z;
    float vel_y;
    float vel_x;
    unsigned short rot[3];

    game = BOMBER_WORK(task)->game;
    parent = game->effects;
    rot[0] = okutani_rand(128);
    rot[0] *= 8;
    rot[1] = okutani_rand(128);
    rot[1] *= 8;
    rot[2] = okutani_rand(128);
    rot[2] *= 8;

    scale = size / 15.0;
    burst = tsk_create_model_last_from(parent, bomber_rock_init, ANIME_MODEL(g_rock_dl_100), NULL,
                                       0.0f, 0.0f, 0.0f, rot[0], rot[1], rot[2], scale * 0.1,
                                       scale * 0.1, scale * 0.1, WAVE_ROCK, 0);
    if (burst != NULL) {
        BOMBER_WORK(burst)->game = game;
        list = bomber_util_alloc_dl(burst);
        if (list == NULL) {
            tsk_kill_with_children(burst);
            return NULL;
        }

        BOMBER_ROCK_WORK(burst)->owner = task;
        particle = (ObjSolid *)burst->obj_head;
        BOMBER_ROCK_WORK(burst)->move = 0;
        BOMBER_ROCK_WORK(burst)->mode = mode;
        BOMBER_ROCK_WORK(burst)->r = r;
        BOMBER_ROCK_WORK(burst)->g = g;
        BOMBER_ROCK_WORK(burst)->b = b;
        BOMBER_ROCK_WORK(burst)->a = a;
        BOMBER_ROCK_WORK(burst)->x = x;
        BOMBER_ROCK_WORK(burst)->y = y;
        BOMBER_ROCK_WORK(burst)->z = z;
        BOMBER_ROCK_WORK(burst)->offset_x = offset_x;
        BOMBER_ROCK_WORK(burst)->offset_y = offset_y;
        BOMBER_ROCK_WORK(burst)->offset_z = offset_z;

        particle->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        dl = list;

        if (alpha) {
            gSPDisplayList(dl++, g_bomber_dl_rock_2);
            gDPSetEnvColor(dl++, 0, 0, 0, alpha);
        } else {
            gSPDisplayList(dl++, g_bomber_dl_rock);
        }

        gDPSetColor(dl++, G_SETPRIMCOLOR, BOMBER_EFFECT_COLOR(burst));
        gSPEndDisplayList(dl);
        BOMBER_ROCK_SOLID_WORK(particle)->alpha = alpha;
        BOMBER_ROCK_SOLID_WORK(particle)->timer = timer;
        vel_x = 0.0f;
        vel_y = 0.0f;
        vel_z = speed * 0.1;
        solid_atari_rotate(pitch, yaw, 0, &vel_x, &vel_y, &vel_z);

        BOMBER_ROCK_SOLID_WORK(particle)->vel_x = vel_x;
        BOMBER_ROCK_SOLID_WORK(particle)->vel_y = vel_y;
        BOMBER_ROCK_SOLID_WORK(particle)->vel_z = vel_z;
        BOMBER_ROCK_SOLID_WORK(particle)->size = size;
        g_bomber_rock_put_steps[0](burst, particle);
    }

    return burst;
}

Task *bomber_rock_attach(Task *task, Task *burst, unsigned char mode, unsigned char r,
                         unsigned char g, unsigned char b, unsigned char a, float x, float y,
                         float z, float offset_x, float offset_y, float offset_z)
{
    BomberGame *game;

    if (burst == NULL) {
        game = BOMBER_WORK(task)->game;
        burst = tsk_create_last_from(game->effects, bomber_rock_init, 0);
        if (burst != NULL) {
            BOMBER_ROCK_WORK(burst)->owner = task;
            BOMBER_WORK(burst)->game = game;
        }
    }

    if (burst != NULL) {
        BOMBER_ROCK_WORK(burst)->move = 0;
        BOMBER_ROCK_WORK(burst)->mode = mode;
        BOMBER_ROCK_WORK(burst)->r = r;
        BOMBER_ROCK_WORK(burst)->g = g;
        BOMBER_ROCK_WORK(burst)->b = b;
        BOMBER_ROCK_WORK(burst)->a = a;
        BOMBER_ROCK_WORK(burst)->x = x;
        BOMBER_ROCK_WORK(burst)->y = y;
        BOMBER_ROCK_WORK(burst)->z = z;
        BOMBER_ROCK_WORK(burst)->offset_x = offset_x;
        BOMBER_ROCK_WORK(burst)->offset_y = offset_y;
        BOMBER_ROCK_WORK(burst)->offset_z = offset_z;
    }

    return burst;
}

ObjSolid *bomber_rock_add(Task *burst, float size, unsigned char alpha, short timer,
                          unsigned short yaw, unsigned short pitch, float speed)
{
    ObjSolid *particle;
    Gfx *dl;
    unsigned char type;
    float z;
    float y;
    float x;

    if (burst == NULL) {
        return NULL;
    }

    particle = (ObjSolid *)obj_alloc_back(burst, 2, 1);
    if (particle != NULL) {
        dl = bomber_util_alloc_dl(burst);
        if (dl == NULL) {
            obj_alloc_free_from(burst, &particle->header, 1);
            return NULL;
        }

        particle->AModel = ANIME_MODEL(g_rock_dl_100);
        particle->init_glist = (Gfx *)((unsigned int)dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

        if (alpha) {
            gSPDisplayList(dl++, g_bomber_dl_rock_2);
            gDPSetEnvColor(dl++, 0, 0, 0, alpha);
        } else {
            gSPDisplayList(dl++, g_bomber_dl_rock);
        }

        gDPSetColor(dl++, G_SETPRIMCOLOR, BOMBER_EFFECT_COLOR(burst));
        gSPEndDisplayList(dl++);
        BOMBER_ROCK_SOLID_WORK(particle)->size = size;
        size /= 15.0;
        particle->sz = particle->sy = particle->sx = size * 0.1;

        particle->rx = (okutani_rand(128) * 8) & 0xFFFF;
        particle->ry = (okutani_rand(128) * 8) & 0xFFFF;
        particle->rz = (okutani_rand(128) * 8) & 0xFFFF;
        particle->SegWave[0].wave_no = WAVE_ROCK;

        wave_uty_set_solid_segments(particle);
        BOMBER_ROCK_SOLID_WORK(particle)->alpha = alpha;
        BOMBER_ROCK_SOLID_WORK(particle)->timer = timer;
        x = 0.0f;
        y = 0.0f;
        z = speed * 0.1;
        solid_atari_rotate(pitch, yaw, 0, &x, &y, &z);

        BOMBER_ROCK_SOLID_WORK(particle)->vel_x = x;
        BOMBER_ROCK_SOLID_WORK(particle)->vel_y = y;
        BOMBER_ROCK_SOLID_WORK(particle)->vel_z = z;

        type = BOMBER_ROCK_WORK(burst)->move;
        g_bomber_rock_put_steps[type](burst, particle);
    }

    return particle;
}
