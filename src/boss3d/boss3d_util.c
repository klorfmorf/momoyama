/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/boss3d_util.h"
#include "math_types.h"
#include "boss3d/boss3d.h"
#include "boss3d/impact_atk.h"
#include "sys/anime.h"
#include "sys/main.h"
#include "sys/math.h"
#include "sys/okutani.h"
#include "sys/sd_location.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/logo/logo.h"
#include "gfx/ryo/ryo.h"

// clang-format off

// <<<<< data >>>>>
int g_boss3d_util_seg_anim_slots[4] = { 3, 4, 5, 0 };
// clang-format on

unsigned int boss3d_util_get_busy_flags(void)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    unsigned int mask = 0;

    if (state->busy[IMPACT_BUSY_RIGHT_ARM]) {
        mask = 1;
    }
    if (state->busy[IMPACT_BUSY_LEFT_ARM]) {
        mask |= 2;
    }
    if (state->busy[IMPACT_BUSY_PIPE]) {
        mask |= 4;
    }
    if (state->busy[IMPACT_BUSY_KICK]) {
        mask |= 8;
    }
    if (state->busy[IMPACT_BUSY_GUARD]) {
        mask |= 0x10;
    }
    if (state->busy[IMPACT_BUSY_NGA_HOU]) {
        mask |= 0x20;
    }
    if (state->busy[IMPACT_BUSY_RUSH]) {
        mask |= 0x40;
    }
    if (state->busy[IMPACT_BUSY_MISSILES]) {
        mask |= 0x80;
    }

    return mask;
}

void boss3d_util_clear_busy(void)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    state->busy[IMPACT_BUSY_RIGHT_ARM] = 0;
    state->busy[IMPACT_BUSY_LEFT_ARM] = 0;
    state->busy[IMPACT_BUSY_PIPE] = 0;
    state->busy[IMPACT_BUSY_KICK] = 0;
    state->busy[IMPACT_BUSY_GUARD] = 0;
    state->busy[IMPACT_BUSY_NGA_HOU] = 0;
    state->busy[IMPACT_BUSY_RUSH] = 0;
    state->busy[IMPACT_BUSY_MISSILES] = 0;
}

void boss3d_util_anim_set(ObjSolid *obj, Boss3dModelAnim *anim)
{
    if (obj != NULL) {
        obj->AModel = anim->anim;
        obj->time = 0.0f;
        obj->Oseg_frames = anim->frames;
        obj->SegWave[0].wave_no = anim->wave;
        wave_uty_set_solid_segments(obj);
    }
}

float boss3d_util_anim_play(ObjSolid *obj, float speed)
{
    float count;
    float rate;

    if (obj == NULL) {
        return 0.0f;
    }

    if (speed > 0.0f) {
        count = obj->Oseg_frames;
        obj->time += count / speed;

        if (count - 1.0f <= obj->time) {
            obj->time = count - 1.0f;
            return 0.0f;
        }

        return obj->time;
    } else {
        rate = ABSF(speed);
        obj->time -= obj->Oseg_frames / rate;

        if (obj->time <= 0.0f) {
            obj->time = 0.0f;
            return 0.0f;
        }

        return obj->time;
    }
}

float boss3d_util_anim_loop(ObjSolid *obj, float speed)
{
    float rate;

    if (obj == NULL) {
        return 0.0f;
    }

    if (speed > 0.0f) {
        obj->time += obj->Oseg_frames / speed;

        if (obj->Oseg_frames - 1.0f <= obj->time) {
            obj->time -= obj->Oseg_frames - 1.0f;
            return 0.0f;
        }

        return obj->time;
    } else {
        rate = ABSF(speed);
        obj->time -= obj->Oseg_frames / rate;

        if (obj->time <= 0.0f) {
            obj->time += obj->Oseg_frames - 1.0f;
            return 0.0f;
        }

        return obj->time;
    }
}

void boss3d_util_anim_set_time(ObjSolid *obj, float frame)
{
    if (obj != NULL) {
        obj->time = frame;
    }
}

int boss3d_util_anim_has_passed(ObjSolid *obj, float speed, float frame)
{
    float now = obj->time;

    if (speed > 0.0f) {
        if (obj == NULL) {
            return 0;
        }

        if (frame <= now) {
            now -= obj->Oseg_frames / speed;

            if (now < frame) {
                return 1;
            }
        }
    } else {
        if (obj == NULL) {
            return 0;
        }

        if (now <= frame) {
            now += obj->Oseg_frames / speed;

            if (frame < now) {
                return 1;
            }
        }
    }

    return 0;
}

void boss3d_util_task_anim_set(Task *task, Boss3dModelAnim *anim)
{
    if (task != NULL) {
        boss3d_util_anim_set((ObjSolid *)task->obj_head, anim);
    }
}

float boss3d_util_task_anim_play(Task *task, float speed)
{
    if (task == NULL) {
        return 0.0f;
    }

    return boss3d_util_anim_play((ObjSolid *)task->obj_head, speed);
}

int boss3d_util_task_anim_has_passed(Task *task, float speed, float frame)
{
    if (task == NULL) {
        return 0;
    }

    return boss3d_util_anim_has_passed((ObjSolid *)task->obj_head, speed, frame);
}

float boss3d_util_task_anim_loop(Task *task, float speed)
{
    if (task == NULL) {
        return 0.0f;
    }

    return boss3d_util_anim_loop((ObjSolid *)task->obj_head, speed);
}

void boss3d_util_task_anim_set_time(Task *task, float frame)
{
    if (task != NULL) {
        boss3d_util_anim_set_time((ObjSolid *)task->obj_head, frame);
    }
}

void boss3d_util_seg_anim_reset(ObjSolid *obj, unsigned int *images, unsigned char i)
{
    unsigned char anim = i;

    if (obj != NULL) {
        unsigned int image;

        obj->Oseg_timer[anim] = 0;
        obj->Oseg_index[anim] = 0;
        image = images[0];
        obj->SegWave[g_boss3d_util_seg_anim_slots[anim]].data =
            obj->SegWave[0].data + image - 0x08000000;
    }
}

int boss3d_util_seg_anim_play(ObjSolid *obj, unsigned int *images, unsigned char i,
                              unsigned char delay)
{
    unsigned char frame;
    unsigned int image;

    if (obj == NULL) {
        return 0;
    }

    if (obj->Oseg_timer[i] >= delay) {
        obj->Oseg_timer[i] = 0;
        frame = obj->Oseg_index[i] + 1;
        image = images[frame];
        if (image != 0) {
            obj->Oseg_index[i]++;
            obj->SegWave[g_boss3d_util_seg_anim_slots[i]].data =
                obj->SegWave[0].data + image - 0x08000000;
            return 1;
        }

        return 0;
    } else {
        obj->Oseg_timer[i]++;
        return 1;
    }
}

int boss3d_util_seg_anim_loop(ObjSolid *obj, unsigned int *images, unsigned char i,
                              unsigned char delay)
{
    unsigned char frame;
    unsigned int image;

    if (obj == NULL) {
        return 0;
    }

    if (obj->Oseg_timer[i] >= delay) {
        obj->Oseg_timer[i] = 0;
        frame = obj->Oseg_index[i] + 1;
        image = images[frame];
        if (image != 0) {
            obj->Oseg_index[i]++;
            obj->SegWave[g_boss3d_util_seg_anim_slots[i]].data =
                obj->SegWave[0].data + image - 0x08000000;
            return 1;
        }

        frame = obj->Oseg_index[i] = 0;
        image = images[frame];
        obj->SegWave[g_boss3d_util_seg_anim_slots[i]].data =
            obj->SegWave[0].data + image - 0x08000000;
        return 0;
    } else {
        obj->Oseg_timer[i]++;
        return 1;
    }
}

void boss3d_util_seg_anim_show(ObjSolid *obj, unsigned int *images, unsigned char i,
                               unsigned char frame)
{
    unsigned int image;

    if (obj != NULL) {
        obj->Oseg_timer[i] = 0;
        obj->Oseg_index[i] = frame;
        image = images[obj->Oseg_index[i]];
        obj->SegWave[g_boss3d_util_seg_anim_slots[i]].data =
            obj->SegWave[0].data + image - 0x08000000;
    }
}

void boss3d_util_task_seg_anim_reset(Task *task, unsigned int *images, unsigned char i)
{
    if (task != NULL) {
        boss3d_util_seg_anim_reset((ObjSolid *)task->obj_head, images, i);
    }
}

int boss3d_util_task_seg_anim_play(Task *task, unsigned int *images, unsigned char i,
                                   unsigned char delay)
{
    if (task == NULL) {
        return 0;
    }

    return boss3d_util_seg_anim_play((ObjSolid *)task->obj_head, images, i, delay);
}

int boss3d_util_task_seg_anim_loop(Task *task, unsigned int *images, unsigned char i,
                                   unsigned char delay)
{
    if (task == NULL) {
        return 0;
    }

    return boss3d_util_seg_anim_loop((ObjSolid *)task->obj_head, images, i, delay);
}

void boss3d_util_task_seg_anim_show(Task *task, unsigned int *images, unsigned char i,
                                    unsigned char frame)
{
    if (task != NULL) {
        boss3d_util_seg_anim_show((ObjSolid *)task->obj_head, images, i, frame);
    }
}

Task *boss3d_util_get_hit(Task *task)
{
    if (task->hit != NULL) {
        return task->hit;
    }

    return NULL;
}

Task *boss3d_util_get_hit_2(Task *task)
{
    if (task->hit != NULL) {
        return task->hit;
    }

    return NULL;
}

int boss3d_util_get_hit_part(Task *task)
{
    if (task->hit != NULL) {
        return ((Task *)task->hit)->BShit_part;
    }

    return 0;
}

int boss3d_util_get_hit_part_2(Task *task)
{
    if (task->hit != NULL) {
        return ((Task *)task->hit)->BShit_part;
    }

    return 0;
}

void boss3d_util_clear_hit(Task *task)
{
    task->hit = NULL;
}

void boss3d_util_clear_hit_2(Task *task)
{
    task->hit = NULL;
}

int boss3d_util_get_boss_dmg(Task *task)
{
    int damage;

    if (task->hit_by != NULL) {
        switch (task->hit_by->hit_kind) {
            case HIT_KIND_IMPACT_KOBAN:
                damage = 5;
                break;
            case HIT_KIND_IMPACT_MISSILE:
                damage = 10;
                break;
            case HIT_KIND_IMPACT_PUNCH:
                damage = 30;
                break;
            case HIT_KIND_IMPACT_HARD_PUNCH:
                damage = 80;
                break;
            case HIT_KIND_IMPACT_PIPE_SWING:
                damage = 70;
                break;
            case HIT_KIND_IMPACT_RUSH:
                damage = 10;
                break;
            case HIT_KIND_IMPACT_KICK:
                damage = 100;
                break;
            case HIT_KIND_IMPACT_NGA_HOU:
                damage = 400;
                break;
            case HIT_KIND_IMPACT_NGA_HOU_BURST:
                damage = 100;
                break;
            case HIT_KIND_IMPACT_PIPE_HEAD:
                damage = 20;
                break;
            case 100:
                damage = 0;
                break;
            default:
                damage = 0;
                PRINTF(("DMG NASI NASI NASI NASI\n"));
                break;
        }

        return damage;
    }

    return 0;
}

int boss3d_util_get_impact_dmg(Task *task)
{
    int damage;

    if (task->hit_by != NULL) {
        switch (task->hit_by->hit_kind) {
            case HIT_KIND_IMPACT_KOBAN:
                damage = 20;
                break;
            case HIT_KIND_IMPACT_MISSILE:
                damage = 30;
                break;
            case HIT_KIND_BOSS_BOMB:
                damage = 40;
                break;
            case HIT_KIND_IMPACT_PUNCH:
                damage = 40;
                break;
            case HIT_KIND_IMPACT_HARD_PUNCH:
                damage = 50;
                break;
            case HIT_KIND_IMPACT_RUSH:
                damage = 60;
                break;
            case HIT_KIND_IMPACT_KICK:
                damage = 40;
                break;
            case 71:
                damage = 50;
                break;
            case 72:
                damage = 60;
                break;
            case HIT_KIND_IMPACT_PIPE_SWING:
                damage = 60;
                break;
            case HIT_KIND_IMPACT_PIPE_HEAD:
                damage = 70;
                break;
            case HIT_KIND_BOSS_TAIL:
                damage = 80;
                break;
            case 83:
                damage = 60;
                break;
            case HIT_KIND_BOSS_HEADBUTT:
                damage = 80;
                break;
            case 85:
                damage = 50;
                break;
            case 86:
                damage = 80;
                break;
            case HIT_KIND_IMPACT_NGA_HOU:
                damage = 50;
                break;
            case HIT_KIND_IMPACT_NGA_HOU_BURST:
                damage = 60;
                break;
            case 92:
                damage = 70;
                break;
            default:
                damage = 0;
                break;
        }

        return damage;
    }

    return 0;
}

unsigned char boss3d_util_get_hit_kind(Task *task)
{
    if (task->hit_by != NULL) {
        return task->hit_by->hit_kind;
    }

    return 0;
}

unsigned char boss3d_util_get_hit_kind_2(Task *task)
{
    if (task->hit_by != NULL) {
        return task->hit_by->hit_kind;
    }

    return 0;
}

void boss3d_util_clear_hit_by(Task *task)
{
    task->hit_by = NULL;
}

void boss3d_util_clear_hit_by_2(Task *task)
{
    task->hit_by = NULL;
}

int boss3d_util_sub_oil(int amount)
{
    Boss3d *work = boss3D_all_work;

    work->status.oil -= amount;

    if (work->status.oil >= 999) {
        work->status.oil = 999;
    }
    if (work->status.oil <= 0) {
        work->status.oil = 0;
    }

    return work->status.oil;
}

int boss3d_util_add_oil(int amount)
{
    Boss3d *work = boss3D_all_work;

    work->status.oil += amount;

    if (work->status.oil >= 999) {
        work->status.oil = 999;
    }
    if (work->status.oil <= 0) {
        work->status.oil = 0;
    }

    return work->status.oil;
}

int boss3d_util_get_oil(void)
{
    Boss3d *work = boss3D_all_work;

    if (work->status.oil >= 999) {
        work->status.oil = 999;
    }
    if (work->status.oil <= 0) {
        work->status.oil = 0;
    }

    return work->status.oil;
}

int boss3d_util_sub_boss_hp(int amount)
{
    Boss3d *work = boss3D_all_work;
    int left = work->status.boss_hp - amount;

    work->status.boss_hp = left;

    if (left <= 0) {
        work->status.boss_hp = 0;
        left = 0;
    }

    return left;
}

int boss3d_util_get_boss_hp(void)
{
    Boss3d *work = boss3D_all_work;
    int left = work->status.boss_hp;

    if (left <= 0) {
        work->status.boss_hp = 0;
        left = 0;
    }

    return left;
}

int boss3d_util_is_oil_empty(void)
{
    Boss3d *work = boss3D_all_work;

    if (work->status.oil >= 999) {
        work->status.oil = 999;
    }

    if (work->status.oil <= 0) {
        work->status.oil = 0;
        return 1;
    }

    return 0;
}

int boss3d_util_get_oil_2(void)
{
    Boss3d *work = boss3D_all_work;

    if (work->status.oil >= 999) {
        work->status.oil = 999;
    }
    if (work->status.oil <= 0) {
        work->status.oil = 0;
    }

    return work->status.oil;
}

int boss3d_util_is_boss_hp_empty(void)
{
    Boss3d *work = boss3D_all_work;

    if (work->status.boss_hp <= 0) {
        work->status.boss_hp = 0;
        return 1;
    }

    return 0;
}

int boss3d_util_get_boss_hp_2(void)
{
    Boss3d *work = boss3D_all_work;
    int left = work->status.boss_hp;

    if (left <= 0) {
        work->status.boss_hp = 0;
        left = 0;
    }

    return left;
}

int boss3d_util_add_money(int amount)
{
    Boss3d *work = boss3D_all_work;

    work->status.money += amount;

    if (work->status.money <= 0) {
        work->status.money = 0;
    }
    if (work->status.money >= 999) {
        work->status.money = 999;
    }

    return work->status.money;
}

void boss3d_util_add_bonus(void)
{
    PRINTF(("cpw->meta_teki_suu = %d\n", g_save.inpact_oil));
    g_save.inpact_oil += 100;
    g_save.inpact_money += 100;

    if (g_save.inpact_oil >= 999) {
        g_save.inpact_oil = 999;
    }
    if (g_save.inpact_money >= 999) {
        g_save.inpact_money = 999;
    }
}

void boss3d_util_save_oil_money(void)
{
    g_save.inpact_oil = boss3D_all_work->status.oil;
    g_save.inpact_money = boss3D_all_work->status.money;
    PRINTF(("inpact_oil = %d, inpact_money = %d\n", g_save.inpact_oil, g_save.inpact_money));
}

int boss3d_util_turn_to_center(Task *task, float height, unsigned short speed)
{
    ObjSolid *model;
    unsigned short yaw;
    unsigned short pitch;
    short dyaw;
    short dpitch;
    unsigned char done = 0;

    speed = ABS(speed);
    model = (ObjSolid *)task->obj_head;
    yaw = okutani_solid_yaw_to(0.0f, 0.0f, model);
    pitch = okutani_pitch_to(0.0f, 0.0f, model->ty + height, model->tz);
    dyaw = yaw - model->ry;
    dpitch = pitch - model->rx;

    if (dyaw < 0) {
        dyaw += 0x400;
    }
    if (dpitch < 0) {
        dpitch += 0x400;
    }
    if (dyaw >= 0x400) {
        dyaw -= 0x400;
    }
    if (dpitch >= 0x400) {
        dpitch -= 0x400;
    }

    if (ABS(dyaw) < speed) {
        model->ry = yaw;
        done = 1;
    } else if (dyaw < 0x200) {
        model->ry = (model->ry + speed) & 0x3FF;
    } else {
        model->ry = (model->ry - speed) & 0x3FF;
    }

    if (ABS(dpitch) < speed) {
        model->rx = pitch;
        done++;
    } else if (dpitch < 0x200) {
        model->rx = (model->rx + speed) & 0x3FF;
    } else {
        model->rx = (model->rx - speed) & 0x3FF;
    }

    if (done == 2) {
        return 1;
    }

    return 0;
}

int boss3d_util_turn_to(float x, float y, float z, Task *task, unsigned short speed)
{
    ObjSolid *model;
    unsigned short yaw;
    unsigned short pitch;
    short d_yaw;
    short d_pitch;
    unsigned char done = 0;

    speed = ABS(speed);
    model = (ObjSolid *)task->obj_head;
    pitch = okutani_solid_pitch_to(y, z, model);
    yaw = okutani_solid_yaw_to(x, z, model);
    d_yaw = yaw - model->ry;
    d_pitch = pitch - model->rx;

    if (d_yaw < 0) {
        d_yaw += 0x400;
    }
    if (d_pitch < 0) {
        d_pitch += 0x400;
    }
    if (d_yaw >= 0x400) {
        d_yaw -= 0x400;
    }
    if (d_pitch >= 0x400) {
        d_pitch -= 0x400;
    }

    if (ABS(d_yaw) < speed) {
        model->ry = yaw;
        done = 1;
    } else if (d_yaw < 0x200) {
        model->ry = (model->ry + speed) & 0x3FF;
    } else {
        model->ry = (model->ry - speed) & 0x3FF;
    }

    if (ABS(d_pitch) < speed) {
        model->rx = pitch;
        done++;
    } else if (d_pitch < 0x200) {
        model->rx = (model->rx + speed) & 0x3FF;
    } else {
        model->rx = (model->rx - speed) & 0x3FF;
    }

    if (done == 2) {
        return 1;
    }

    return 0;
}

int boss3d_util_turn_rx(Task *task, unsigned short target, unsigned short speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    return boss3d_util_turn_angle(model, &model->rx, target, speed);
}

int boss3d_util_turn_ry(Task *task, unsigned short target, unsigned short speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    return boss3d_util_turn_angle(model, &model->ry, target, speed);
}

int boss3d_util_turn_rz(Task *task, unsigned short target, unsigned short speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    return boss3d_util_turn_angle(model, &model->rz, target, speed);
}

int boss3d_util_turn_angle(ObjSolid *obj, unsigned short *angle, unsigned short target,
                           unsigned short speed)
{
    int arrived = 0;
    int to = target & 0x3FF;
    int now = *angle & 0x3FF;
    int step = speed;
    int diff = to - now;

    if (diff < 0) {
        diff += 0x400;
    }
    if (diff >= 0x200) {
        step = -speed;
    }

    now += step;

    if (step >= 0) {
        if (now >= to && now - to <= 0x200) {
            now = to;
            arrived = 1;
        }
    } else {
        if (now <= to) {
            now = to;
            arrived = 1;
        }
    }

    *angle = now;
    return arrived;
}

int boss3d_util_check_ground(Task *ground, Task *task, float height)
{
    ObjSolid *model;
    ColHit ray;

    if (g_vram_planes == NULL) {
        return 0;
    }
    if (g_vram_nodes == NULL) {
        return 0;
    }
    if (task == NULL) {
        return 0;
    }
    if (ground == NULL) {
        return 0;
    }

    model = (ObjSolid *)task->obj_head;
    ray.x = model->tx;
    ray.y = model->ty + height;
    ray.z = model->tz;
    ray.move_x = 0.0f;
    ray.move_y = -1.0f;
    ray.move_z = 0.0f;
    vram_cast_boss_stage(&ray, ground);

    if (ray.result == 0x7FFF) {
        return 1;
    }

    return 0;
}

int boss3d_util_put_on_ground(Task *ground, Task *task, float height)
{
    ObjSolid *model;
    ColHit ray;

    if (g_vram_planes == NULL) {
        return 0;
    }
    if (g_vram_nodes == NULL) {
        return 0;
    }
    if (task == NULL) {
        return 0;
    }
    if (ground == NULL) {
        return 0;
    }

    model = (ObjSolid *)task->obj_head;
    ray.x = model->tx;
    ray.y = model->ty + height;
    ray.z = model->tz;
    ray.move_x = 0.0f;
    ray.move_y = -1.0f;
    ray.move_z = 0.0f;

    vram_cast_boss_stage(&ray, ground);
    PRINTF(("PETAPETA    VATD.ans_y = %f\n", ray.ans_y));

    if (ray.result == 0x7FFF) {
        model->ty += ray.ans_y;
        return 1;
    }

    return 0;
}

int boss3d_util_put_on_ground_ray(ColHit *ray, Task *ground, Task *task, float height)
{
    ObjSolid *model;

    if (g_vram_planes == NULL) {
        return 0;
    }
    if (g_vram_nodes == NULL) {
        return 0;
    }
    if (task == NULL) {
        return 0;
    }
    if (ground == NULL) {
        return 0;
    }
    if (ray == NULL) {
        return 0;
    }

    model = (ObjSolid *)task->obj_head;
    ray->x = model->tx;
    ray->y = model->ty + height;
    ray->z = model->tz;
    ray->move_x = 0.0f;
    ray->move_y = -1.0f;
    ray->move_z = 0.0f;

    vram_cast_boss_stage(ray, ground);
    PRINTF(("PETAPETA2    VATD->ans_y = %f\n", ray->ans_y));

    if (ray->result == 0x7FFF) {
        model->ty += ray->ans_y;
        return 1;
    }

    return 0;
}

int boss3d_util_check_ground_at(Task *ground, Task *task, float x, float y, float z)
{
    int result;
    ColHit ray;

    if (g_vram_planes == NULL) {
        return 0;
    }
    if (g_vram_nodes == NULL) {
        return 0;
    }
    if (task == NULL) {
        return 0;
    }
    if (ground == NULL) {
        return 0;
    }

    ray.x = x;
    ray.y = y;
    ray.z = z;
    ray.move_x = 0.0f;
    ray.move_y = -1.0f;
    ray.move_z = 0.0f;
    vram_cast_boss_stage(&ray, ground);

    result = ray.result;
    if (result == 0x7FFF) {
        return 1;
    }

    return 0;
}

int boss3d_util_check_floors(Task *task, float height)
{
    ColHit ray;
    Boss3dStage *state;
    unsigned char hit;

    if (g_vram_planes == NULL) {
        return 0;
    }
    if (g_vram_nodes == NULL) {
        return 0;
    }
    if (task == NULL) {
        return 0;
    }

    state = &boss3D_all_work->stage;
    hit = boss3d_util_check_ground(state->floors[0], task, height);
    hit |= boss3d_util_check_ground(state->floors[1], task, height);
    hit |= boss3d_util_check_ground(state->floors[2], task, height);

    if (hit) {
        return 1;
    }

    return 0;
}

int boss3d_util_put_on_floors(Task *task, float height)
{
    ColHit ray;
    Boss3dStage *state;
    unsigned char hit;

    if (g_vram_planes == NULL) {
        return 0;
    }
    if (g_vram_nodes == NULL) {
        return 0;
    }
    if (task == NULL) {
        return 0;
    }

    state = &boss3D_all_work->stage;
    hit = boss3d_util_put_on_ground(state->floors[0], task, height);
    hit |= boss3d_util_put_on_ground(state->floors[1], task, height);
    hit |= boss3d_util_put_on_ground(state->floors[2], task, height);

    if (hit) {
        return 1;
    }

    return 0;
}

int boss3d_util_put_on_floors_ray(ColHit *ray, Task *task, float height)
{
    Boss3dStage *state;

    if (g_vram_planes == NULL) {
        return 0;
    }
    if (g_vram_nodes == NULL) {
        return 0;
    }
    if (task == NULL) {
        return 0;
    }

    state = &boss3D_all_work->stage;
    ray->result = 0;

    if (!boss3d_util_put_on_ground_ray(ray, state->floors[0], task, height)
        && !boss3d_util_put_on_ground_ray(ray, state->floors[1], task, height)) {
        boss3d_util_put_on_ground_ray(ray, state->floors[2], task, height);
    }

    if (ray->result == 0x7FFF) {
        return 1;
    }

    return 0;
}

int boss3d_util_check_floors_at(Task *task, float x, float y, float z)
{
    ColHit ray;
    Boss3dStage *state;
    unsigned char hit;

    if (g_vram_planes == NULL) {
        return 0;
    }
    if (g_vram_nodes == NULL) {
        return 0;
    }
    if (task == NULL) {
        return 0;
    }

    state = &boss3D_all_work->stage;
    hit = boss3d_util_check_ground_at(state->floors[0], task, x, y, z);
    hit |= boss3d_util_check_ground_at(state->floors[1], task, x, y, z);
    hit |= boss3d_util_check_ground_at(state->floors[2], task, x, y, z);

    if (hit) {
        return 1;
    }

    return 0;
}

int boss3d_util_steer_to(float x, float y, float z, Task *task, unsigned short turn)
{
    ObjSolid *obj;
    float speed;
    float unused[3];
    unsigned short yaw;
    unsigned short pitch;
    unsigned short target_yaw;
    unsigned short target_pitch;
    short pitch_diff;
    short yaw_diff;
    unsigned short new_yaw;
    unsigned short new_pitch;
    unsigned char done = 0;
    unsigned char pitch_reverse = 0;
    unsigned char yaw_reverse = 0;

    speed = sqrtf(task->BSvz * task->BSvz + (task->BSvx * task->BSvx + task->BSvy * task->BSvy));
    obj = (ObjSolid *)task->obj_head;
    turn = ABS(turn);

    okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &pitch, &yaw);
    okutani_pitch_yaw_to(x, y, z, obj->tx, obj->ty, obj->tz, &target_pitch, &target_yaw);
    pitch_diff = target_pitch - pitch;
    yaw_diff = target_yaw - yaw;

    if (pitch_diff < 0) {
        pitch_diff += ANGLE_FULL;
    }

    if (yaw_diff < 0) {
        yaw_diff += ANGLE_FULL;
    }

    if (pitch_diff >= ANGLE_FULL) {
        pitch_diff -= ANGLE_FULL;
    }

    if (yaw_diff >= ANGLE_FULL) {
        yaw_diff -= ANGLE_FULL;
    }

    if (pitch_diff >= ANGLE_HALF) {
        pitch_diff = ANGLE_FULL - pitch_diff;
        pitch_reverse = 1;
    }

    if (yaw_diff >= ANGLE_HALF) {
        yaw_diff = ANGLE_FULL - yaw_diff;
        yaw_reverse = 1;
    }

    if (pitch_diff < turn) {
        new_pitch = target_pitch;
        done++;
    } else if (!pitch_reverse) {
        new_pitch = (pitch + turn) & ANGLE_MASK;
    } else {
        new_pitch = (pitch - turn) & ANGLE_MASK;
    }

    if (yaw_diff < turn) {
        new_yaw = target_yaw;
        done++;
    } else if (!yaw_reverse) {
        new_yaw = (yaw + turn) & ANGLE_MASK;
    } else {
        new_yaw = (yaw - turn) & ANGLE_MASK;
    }

    task->BSvx = 0.0f;
    task->BSvy = 0.0f;
    task->BSvz = speed;
    okutani_rotate_xyz(new_pitch, new_yaw, 0, &task->BSvx, &task->BSvy, &task->BSvz);

    if (done == 2) {
        return 1;
    }

    return 0;
}

int boss3d_util_steer_xz_to(float x, float z, Task *task, unsigned short turn)
{
    ObjSolid *obj;
    float speed;
    float unused[3];
    unsigned short yaw;
    unsigned short target_yaw;
    short diff;
    unsigned short new_yaw;
    unsigned char done = 0;
    unsigned char reverse;
    float vy;

    speed = sqrtf(task->BSvz * task->BSvz + task->BSvx * task->BSvx);
    obj = (ObjSolid *)task->obj_head;
    reverse = 0;
    turn = ABS(turn);

    yaw = okutani_yaw_to(task->BSvx, task->BSvz, 0.0f, 0.0f);
    target_yaw = okutani_yaw_to(x, z, obj->tx, obj->tz);
    diff = target_yaw - yaw;

    if (diff < 0) {
        diff += ANGLE_FULL;
    }

    if (diff >= ANGLE_FULL) {
        diff -= ANGLE_FULL;
    }

    if (diff >= ANGLE_HALF) {
        diff = ANGLE_FULL - diff;
        reverse = 1;
    }

    if (diff < turn) {
        new_yaw = target_yaw;
        done = 1;
    } else if (!reverse) {
        new_yaw = (yaw + turn) & ANGLE_MASK;
    } else {
        new_yaw = (yaw - turn) & ANGLE_MASK;
    }

    vy = 0.0f;
    task->BSvx = 0.0f;
    task->BSvz = speed;
    okutani_rotate_xyz(0, new_yaw, 0, &task->BSvx, &vy, &task->BSvz);

    if (done == 1) {
        return 1;
    }

    return 0;
}

int boss3d_util_is_off_screen(ObjSolid *obj, float *screen_x, float *screen_y)
{
    float depth;
    unsigned char outside = 0;

    depth = math_project_to_screen(&boss3D_all_work->view, obj->tx, obj->ty, obj->tz, screen_x,
                                   screen_y);
    if (depth >= 0.0f) {
        if (*screen_x < 0.0f) {
            outside = 1;
        }
        if (*screen_x > 320.0f) {
            outside++;
        }
        if (*screen_y < 0.0f) {
            outside++;
        }
        if (*screen_y > 240.0f) {
            outside++;
        }
        if (outside) {
            return 1;
        }

        return 0;
    }

    return 1;
}

int boss3d_util_shake_value(float *value, float amount)
{
    if (g_main_retraces_since_frame == 1) {
        if (g_sys->cur_graphics_pool != 0) {
            *value += amount;
        } else {
            *value -= amount;
        }

        return 0;
    }

    return 1;
}

void boss3d_util_shake_model(ObjSolid *obj, float side, float up, float forward)
{
    float dx;
    float dy;
    float dz;

    dx = trig_cos(obj->ry) * side;
    dz = trig_sin(obj->ry) * side;
    dx += forward * trig_sin(obj->ry);
    dz += forward * trig_cos(obj->ry);
    boss3d_util_shake_value(&obj->tx, dx);
    dy = up;
    boss3d_util_shake_value(&obj->ty, dy);
    boss3d_util_shake_value(&obj->tz, dz);
}

int boss3d_util_cam_eye_to(float speed, float x, float y, float z)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (camera->eye.x < x) {
        camera->eye.x += speed;

        if (camera->eye.x >= x) {
            camera->eye.x = x;
        }
    }

    if (camera->eye.x > x) {
        camera->eye.x -= speed;

        if (camera->eye.x <= x) {
            camera->eye.x = x;
        }
    }

    if (camera->eye.y < y) {
        camera->eye.y += speed;

        if (camera->eye.y >= y) {
            camera->eye.y = y;
        }
    }

    if (camera->eye.y > y) {
        camera->eye.y -= speed;

        if (camera->eye.y <= y) {
            camera->eye.y = y;
        }
    }

    if (camera->eye.z < z) {
        camera->eye.z += speed;

        if (camera->eye.z >= z) {
            camera->eye.z = z;
        }
    }

    if (camera->eye.z > z) {
        camera->eye.z -= speed;

        if (camera->eye.z <= z) {
            camera->eye.z = z;
        }
    }

    if (x == camera->eye.x && y == camera->eye.y && z == camera->eye.z) {
        return 1;
    }

    return 0;
}

int boss3d_util_cam_at_to(float speed, float x, float y, float z)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (camera->at.x < x) {
        camera->at.x += speed;

        if (camera->at.x >= x) {
            camera->at.x = x;
        }
    }

    if (camera->at.x > x) {
        camera->at.x -= speed;

        if (camera->at.x <= x) {
            camera->at.x = x;
        }
    }

    if (camera->at.y < y) {
        camera->at.y += speed;

        if (camera->at.y >= y) {
            camera->at.y = y;
        }
    }

    if (camera->at.y > y) {
        camera->at.y -= speed;

        if (camera->at.y <= y) {
            camera->at.y = y;
        }
    }

    if (camera->at.z < z) {
        camera->at.z += speed;

        if (camera->at.z >= z) {
            camera->at.z = z;
        }
    }

    if (camera->at.z > z) {
        camera->at.z -= speed;

        if (camera->at.z <= z) {
            camera->at.z = z;
        }
    }

    if (x == camera->at.x && y == camera->at.y && z == camera->at.z) {
        return 1;
    }

    return 0;
}

int boss3d_util_letterbox_to(float speed, unsigned int top, unsigned int bottom)
{
    Boss3d *work = boss3D_all_work;

    if (top < 14) {
        top = 14;
    }
    if (top > 224) {
        top = 224;
    }
    if (bottom < 16) {
        bottom = 16;
    }
    if (bottom > 224) {
        bottom = 224;
    }

    if (work->letterbox_y0 < top) {
        work->letterbox_y0 += speed;

        if (work->letterbox_y0 >= top) {
            work->letterbox_y0 = top;
        }
    }

    if (work->letterbox_y0 > top) {
        work->letterbox_y0 -= speed;

        if (work->letterbox_y0 <= top) {
            work->letterbox_y0 = top;
        }
    }

    if (work->letterbox_y1 < bottom) {
        work->letterbox_y1 += speed;

        if (work->letterbox_y1 >= bottom) {
            work->letterbox_y1 = bottom;
        }
    }

    if (work->letterbox_y1 > bottom) {
        work->letterbox_y1 -= speed;

        if (work->letterbox_y1 <= bottom) {
            work->letterbox_y1 = bottom;
        }
    }

    if (top == work->letterbox_y0 && bottom == work->letterbox_y1) {
        return 1;
    }

    return 0;
}

void boss3d_util_cam_follow(ObjSolid *obj, float distance, float height, unsigned short turn)
{
    float x;
    float z;
    unsigned short angle;
    AnimeCamera *camera;

    if (obj != NULL && boss3D_all_work->demo_lock != 0) {
        camera = &boss3D_all_work->view;
        camera->at.x = obj->tx;
        camera->at.y = obj->ty;
        camera->at.z = obj->tz;

        angle = okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f) + turn;
        if (angle >= 0x400) {
            angle -= 0x400;
        }

        okutani_polar_to_xy(distance, angle, &x, &z);
        camera->eye.x = obj->tx + x;
        camera->eye.y = obj->ty + height;
        camera->eye.z = obj->tz + z;
    }
}

void boss3d_util_debug_cam(void)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (g_sys->controller[0].btn_held_down & U_JPAD) {
        camera->eye.y += 1.0f;
    }
    if (g_sys->controller[0].btn_held_down & D_JPAD) {
        camera->eye.y -= 1.0f;
    }
    if (g_sys->controller[0].btn_held_down & R_JPAD) {
        camera->eye.x += 1.0f;
    }
    if (g_sys->controller[0].btn_held_down & L_JPAD) {
        camera->eye.x -= 1.0f;
    }
    if (g_sys->controller[0].btn_held_down & R_TRIG) {
        camera->eye.z -= 1.0f;
    }
    if (g_sys->controller[0].btn_held_down & L_TRIG) {
        camera->eye.z += 1.0f;
    }
    if (g_sys->controller[3].btn_held_down & U_JPAD) {
        camera->at.y += 1.0f;
    }
    if (g_sys->controller[3].btn_held_down & D_JPAD) {
        camera->at.y -= 1.0f;
    }
    if (g_sys->controller[3].btn_held_down & R_JPAD) {
        camera->at.x += 1.0f;
    }
    if (g_sys->controller[3].btn_held_down & L_JPAD) {
        camera->at.x -= 1.0f;
    }
    if (g_sys->controller[3].btn_held_down & R_TRIG) {
        camera->at.z -= 1.0f;
    }
    if (g_sys->controller[3].btn_held_down & L_TRIG) {
        camera->at.z += 1.0f;
    }

    PRINTF(("posx = %f, posy = %f, posz = %f,,,,,, intx = %f, inty = %f, intz = %f\n",
            camera->eye.x, camera->eye.y, camera->eye.z, camera->at.x, camera->at.y, camera->at.z));
}

void boss3d_util_debug_model(ObjSolid *obj, unsigned char controller)
{
    if (g_sys->controller[controller].btn_held_down & U_JPAD) {
        obj->tz -= 1.0f;
    }
    if (g_sys->controller[controller].btn_held_down & D_JPAD) {
        obj->tz += 1.0f;
    }
    if (g_sys->controller[controller].btn_held_down & R_JPAD) {
        obj->tx += 1.0f;
    }
    if (g_sys->controller[controller].btn_held_down & L_JPAD) {
        obj->tx -= 1.0f;
    }
    if (g_sys->controller[controller].btn_held_down & U_CBUTTONS) {
        obj->ty += 1.0f;
    }
    if (g_sys->controller[controller].btn_held_down & D_CBUTTONS) {
        obj->ty -= 1.0f;
    }
    if (g_sys->controller[controller].btn_held_down & R_CBUTTONS) {
        obj->tx += 1.0f;
    }
    if (g_sys->controller[controller].btn_held_down & L_CBUTTONS) {
        obj->tx -= 1.0f;
    }
    if (g_sys->controller[controller].btn_held_down & R_TRIG) {
        obj->ry += 8;
    }
    if (g_sys->controller[controller].btn_held_down & L_TRIG) {
        obj->ry -= 8;
    }

    PRINTF(("sldp->tx = %f, sldp->ty = %f, sldp->tz = %f, sldp->ry = %08x\n", obj->tx, obj->ty,
            obj->tz, obj->ry));
}

Task *boss3d_util_knock_back(Task *task)
{
    Task *hitter;
    ObjSolid *model;
    ObjSolid *hitter_model;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    hitter = (Task *)task->hit_by;
    model = (ObjSolid *)task->obj_head;

    hitter_model = (ObjSolid *)hitter->obj_head;
    if (hitter_model != NULL) {
        if (hitter->BSvz + (hitter->BSvx + hitter->BSvy) != 0.0f) {
            task->BSvx = hitter->BSvx;
            task->BSvy = hitter->BSvy;
            task->BSvz = hitter->BSvz;
            task->BStimer = 2;

            PRINTF(("DMG SPEED\n"));
            model->ry = okutani_yaw_to(0.0f, 0.0f, hitter->BSvx, hitter->BSvz);
            model->rx = 0;
            model->rz = 0;

            if (okutani_dist(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f) > 6.0) {
                okutani_calc_vel_to(6.0f, task->BSvx, task->BSvy, task->BSvz, &x, &y, &z);
                task->BSvx = x;
                task->BSvy = y;
                task->BSvz = z;
                PRINTF(("BSvx = %f, BSvy = %f, BSvz = %f\n", x, y, z));
            }
        } else if (hitter_model->ry != ANGLE_BILLBOARD) {
            PRINTF(("DMG CAM_ROT\n"));
            task->BSvx = 0.0f;
            task->BSvy = 0.0f;
            task->BStimer = 4;
            task->BSvz = 4.0f;
            okutani_rotate_xyz(hitter_model->rx, hitter_model->ry, hitter_model->rz, &task->BSvx,
                               &task->BSvy, &task->BSvz);

            model->ry = hitter_model->ry;
            model->rx = 0;
            model->rz = 0;
            okutani_reverse_pitch_yaw(&model->rx, &model->ry);
        } else {
            PRINTF(("DMG NO CAM_ROT\n"));
            task->BSvx = 0.0f;
            task->BSvy = 0.0f;
            task->BSvz = 0.0f;
            task->BStimer = 4;

            okutani_calc_vel_to(4.0f, hitter_model->tx, 0.0f, hitter_model->tz, &task->BSvx,
                                &task->BSvy, &task->BSvz);
            model->ry = okutani_yaw_to(0.0f, 0.0f, hitter_model->tx, hitter_model->tz);
            model->rx = 0;
            model->rz = 0;
            PRINTF(("dmgsld->tx = %f, dmgsld->tz = %f\n", hitter_model->tx, hitter_model->tz));
        }
    }

    return hitter;
}

int boss3d_util_knock_back_main(Task *task)
{
    if (task->BStimer != 0) {
        task->BStimer--;
        boss3d_util_move(task);
        return 0;
    }

    return 1;
}

void boss3d_util_tilt_yaw(Task *task, unsigned short yaw, unsigned short angle, unsigned short aim)
{
    float x;
    float z;
    float aim_x;
    float aim_y;
    float aim_z;

    okutani_polar_to_xy(10.0f, yaw, &x, &z);
    okutani_polar_to_xy(10.0f, aim, &aim_x, &aim_z);
    aim_y = 0.0f;
    boss3d_util_tilt(task, x, z, angle, aim_x, aim_y, aim_z);
}

unsigned short boss3d_util_tilt_xz(Task *task, float x, float z, unsigned short angle,
                                   unsigned short aim)
{
    float aim_x;
    float aim_y;
    float aim_z;

    okutani_polar_to_xy(10.0f, aim, &aim_x, &aim_z);
    aim_y = 0.0f;
    boss3d_util_tilt(task, x, z, angle, aim_x, aim_y, aim_z);
    return okutani_angle_to(x, z, 0.0f, 0.0f);
}

void boss3d_util_tilt(Task *task, float x, float z, unsigned short angle, float aim_x, float aim_y,
                      float aim_z)
{
    ObjSolid *model;
    float length;
    Vec3f dir;
    float tangent;

    model = (ObjSolid *)task->obj_head;
    length = sqrtf(x * x + z * z);

    tangent = trig_tan(angle & 0x3FF);
    if (tangent == 0.0f) {
        dir.x = 0.0f;
        dir.y = 1.0f;
        dir.z = 0.0f;
    } else {
        dir.x = x;
        dir.y = length / tangent;
        dir.z = z;
    }

    math_normalize(&dir);
    math_tilt_rotation(&model->rx, &dir, 0, math_angle_to_point(model, &dir, aim_x, aim_y, aim_z),
                       0);
}

unsigned short boss3d_util_get_lean_angle(Task *task, unsigned short angle, float vel_x,
                                          float vel_z)
{
    float full_speed = sqrtf(vel_x * vel_x + vel_z * vel_z);
    float speed = sqrtf(task->BSvz * task->BSvz + task->BSvx * task->BSvx);

    return angle / full_speed * speed;
}

void boss3d_util_attach(Task *task, Task *base, float x, float y, float z)
{
    ObjSolid *origin;
    ObjSolid *model;

    if (task != NULL && base != NULL && (origin = (ObjSolid *)base->obj_head) != NULL
        && (model = (ObjSolid *)task->obj_head) != NULL) {
        boss3d_util_attach_offset(task, base, x, y, z);
        model->rx = origin->rx;
        model->ry = origin->ry;
        model->rz = origin->rz;
        model->sx = origin->sx;
        model->sy = origin->sy;
        model->sz = origin->sz;
    }
}

void boss3d_util_attach_offset(Task *task, Task *base, float x, float y, float z)
{
    ObjSolid *origin;
    ObjSolid *model;

    if (task != NULL && base != NULL && (origin = (ObjSolid *)base->obj_head) != NULL
        && (model = (ObjSolid *)task->obj_head) != NULL) {
        x *= origin->sx;
        y *= origin->sy;
        z *= origin->sz;
        okutani_rotate_xyz(origin->rx, origin->ry, origin->rz, &x, &y, &z);
        model->tx = origin->tx + x;
        model->ty = origin->ty + y;
        model->tz = origin->tz + z;
    }
}

void boss3d_util_move_x(Task *task)
{
    ObjSolid *model;

    for (model = (ObjSolid *)task->obj_head; model != NULL;
         model = (ObjSolid *)model->header.next) {
        model->tx += task->BSvx;
    }
}

void boss3d_util_move_y(Task *task)
{
    ObjSolid *model;

    for (model = (ObjSolid *)task->obj_head; model != NULL;
         model = (ObjSolid *)model->header.next) {
        model->ty += task->BSvy;
    }
}

void boss3d_util_move_z(Task *task)
{
    ObjSolid *model;

    for (model = (ObjSolid *)task->obj_head; model != NULL;
         model = (ObjSolid *)model->header.next) {
        model->tz += task->BSvz;
    }
}

void boss3d_util_move_head_x(Task *task)
{
    ((ObjSolid *)task->obj_head)->tx += task->BSvx;
}

void boss3d_util_move_head_y(Task *task)
{
    ((ObjSolid *)task->obj_head)->ty += task->BSvy;
}

void boss3d_util_move_head_z(Task *task)
{
    ((ObjSolid *)task->obj_head)->tz += task->BSvz;
}

void boss3d_util_move_xz(Task *task)
{
    ObjSolid *model;

    for (model = (ObjSolid *)task->obj_head; model != NULL;
         model = (ObjSolid *)model->header.next) {
        model->tx += task->BSvx;
        model->tz += task->BSvz;
    }
}

void boss3d_util_move_head_xz(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx += task->BSvx;
    model->tz += task->BSvz;
}

void boss3d_util_move(Task *task)
{
    ObjSolid *model;

    for (model = (ObjSolid *)task->obj_head; model != NULL;
         model = (ObjSolid *)model->header.next) {
        model->tx += task->BSvx;
        model->ty += task->BSvy;
        model->tz += task->BSvz;
    }
}

void boss3d_util_move_head(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx += task->BSvx;
    model->ty += task->BSvy;
    model->tz += task->BSvz;
}

void boss3d_util_model_move_y(ObjSolid *obj, float dy)
{
    obj->ty += dy;
}

void boss3d_util_model_move_xz(ObjSolid *obj, float dx, float dz)
{
    obj->tx += dx;
    obj->tz += dz;
}

void boss3d_util_model_move(ObjSolid *obj, float dx, float dy, float dz)
{
    obj->tx += dx;
    obj->ty += dy;
    obj->tz += dz;
}

int boss3d_util_move_x_to(Task *task, float target)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float distance = target - model->tx;

    if (ABS(distance) > ABS(task->BSvx)) {
        if (distance > 0) {
            task->BSvx = ABS(task->BSvx);
        } else {
            task->BSvx = -ABS(task->BSvx);
        }

        boss3d_util_move_x(task);
        return 0;
    }

    model->tx = target;
    return 1;
}

int boss3d_util_move_y_to(Task *task, float target)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float distance = target - model->ty;

    if (ABS(distance) > ABS(task->BSvy)) {
        if (distance > 0) {
            task->BSvy = ABS(task->BSvy);
        } else {
            task->BSvy = -ABS(task->BSvy);
        }

        boss3d_util_move_y(task);
        return 0;
    }

    model->ty = target;
    return 1;
}

int boss3d_util_move_z_to(Task *task, float target)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float distance = target - model->tz;

    if (ABS(distance) > ABS(task->BSvz)) {
        if (distance > 0) {
            task->BSvz = ABS(task->BSvz);
        } else {
            task->BSvz = -ABS(task->BSvz);
        }

        boss3d_util_move_z(task);
        return 0;
    }

    model->tz = target;
    return 1;
}

void boss3d_util_fall(Task *task, float dy)
{
    task->BSvy += dy;
    boss3d_util_move_y(task);
}

void boss3d_util_fall_2(Task *task, float dy)
{
    boss3d_util_fall(task, dy);
}

unsigned char boss3d_util_wander_x(Task *task, float low, float high, float step, float max)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned char outside;

    if (head->tx < low) {
        task->BSvx += step;
        outside = 1;
    } else if (high < head->tx) {
        task->BSvx -= step;
        outside = 1;
    } else {
        if (task->BSvx > 0.0f) {
            task->BSvx += step;
        } else if (task->BSvx < 0.0f) {
            task->BSvx -= step;
        } else {
            task->BSvx = (okutani_rand(100) - 50.0) / 100.0;
        }

        outside = 0;
    }

    boss3d_util_clamp_abs(&task->BSvx, ABSF(max));
    boss3d_util_move_head_x(task);
    return outside;
}

unsigned char boss3d_util_wander_y(Task *task, float low, float high, float step, float max)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned char outside;

    if (head->ty < low) {
        task->BSvy += step;
        outside = 1;
    } else if (high < head->ty) {
        task->BSvy -= step;
        outside = 1;
    } else {
        if (task->BSvy > 0.0f) {
            task->BSvy += step;
        } else if (task->BSvy < 0.0f) {
            task->BSvy -= step;
        } else {
            task->BSvy = (okutani_rand(100) - 50.0) / 100.0;
        }

        outside = 0;
    }

    boss3d_util_clamp_abs(&task->BSvy, ABSF(max));
    boss3d_util_move_head_y(task);
    return outside;
}

unsigned char boss3d_util_wander_z(Task *task, float low, float high, float step, float max)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned char outside;

    if (head->tz < low) {
        task->BSvz += step;
        outside = 1;
    } else if (high < head->tz) {
        task->BSvz -= step;
        outside = 1;
    } else {
        if (task->BSvz > 0.0f) {
            task->BSvz += step;
        } else if (task->BSvz < 0.0f) {
            task->BSvz -= step;
        } else {
            task->BSvz = (okutani_rand(100) - 50.0) / 100.0;
        }

        outside = 0;
    }

    boss3d_util_clamp_abs(&task->BSvz, ABSF(max));
    boss3d_util_move_head_z(task);
    return outside;
}

unsigned char boss3d_util_swing_x(Task *task, float target, float step, float max)
{
    unsigned char result;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (model == NULL) {
        return 0;
    }

    if (target < model->tx) {
        task->BSvx -= step;
        result = 1;
    } else if (model->tx < target) {
        task->BSvx += step;
        result = 0;
    } else if (task->BSvx < step) {
        if (okutani_rand_bool) {
            task->BSvx = max;
        } else {
            task->BSvx = -max;
        }

        result = 1;
    }

    boss3d_util_clamp_abs(&task->BSvx, max);
    boss3d_util_move_head_x(task);
    return result;
}

unsigned char boss3d_util_swing_y(Task *task, float target, float step, float max)
{
    unsigned char result;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (model == NULL) {
        return 0;
    }

    if (target < model->ty) {
        task->BSvy -= step;
        result = 1;
    } else if (model->ty < target) {
        task->BSvy += step;
        result = 0;
    } else if (task->BSvy < step) {
        if (okutani_rand_bool) {
            task->BSvy = max;
        } else {
            task->BSvy = -max;
        }

        result = 1;
    }

    boss3d_util_clamp_abs(&task->BSvy, max);
    boss3d_util_move_head_y(task);
    return result;
}

unsigned char boss3d_util_stop_x(Task *task, float step)
{
    unsigned char stopped = boss3d_util_slow_down(&task->BSvx, step);

    boss3d_util_move_x(task);
    return stopped;
}

unsigned char boss3d_util_stop_y(Task *task, float step)
{
    unsigned char stopped = boss3d_util_slow_down(&task->BSvy, step);

    boss3d_util_move_y(task);
    return stopped;
}

unsigned char boss3d_util_stop_z(Task *task, float step)
{
    unsigned char stopped = boss3d_util_slow_down(&task->BSvz, step);

    boss3d_util_move_z(task);
    return stopped;
}

unsigned char boss3d_util_stop(Task *task, float step)
{
    unsigned char stopped;

    stopped = boss3d_util_slow_down(&task->BSvx, step);
    stopped += boss3d_util_slow_down(&task->BSvy, step);
    stopped += boss3d_util_slow_down(&task->BSvz, step);
    boss3d_util_move(task);

    if (stopped == 3) {
        return 1;
    }

    return 0;
}

unsigned char boss3d_util_stop_xz(Task *task, float step)
{
    unsigned char stopped;

    stopped = boss3d_util_slow_down(&task->BSvx, step);
    stopped += boss3d_util_slow_down(&task->BSvz, step);
    boss3d_util_move_xz(task);

    if (stopped == 2) {
        return 1;
    }

    return 0;
}

unsigned char boss3d_util_slow_down(float *value, float step)
{
    if (*value == 0.0f) {
        return 1;
    }

    if (*value > 0.0f) {
        *value -= step;

        if (*value <= 0.0f) {
            *value = 0.0f;
            return 1;
        }
    } else {
        *value += step;

        if (*value >= 0.0f) {
            *value = 0.0f;
            return 1;
        }
    }

    return 0;
}

int boss3d_util_light_color_to(unsigned char index, unsigned char step)
{
    int done = 0;
    AnimeLight *light = boss3D_all_work->lights;
    AnimeLight *goal = boss3D_all_work->light_goals;

    BOSS3D_STEP_TOWARD(light[index].col[0], goal[index].col[0], step, done);
    BOSS3D_STEP_TOWARD(light[index].col[1], goal[index].col[1], step, done);
    BOSS3D_STEP_TOWARD(light[index].col[2], goal[index].col[2], step, done);

    if (done == 3) {
        return 1;
    }

    return 0;
}

int boss3d_util_light_dir_to(unsigned char index, signed char step)
{
    int done = 0;
    AnimeLight *light = boss3D_all_work->lights;
    AnimeLight *goal = boss3D_all_work->light_goals;

    BOSS3D_STEP_TOWARD(light[index].dir[0], goal[index].dir[0], step, done);
    BOSS3D_STEP_TOWARD(light[index].dir[1], goal[index].dir[1], step, done);
    BOSS3D_STEP_TOWARD(light[index].dir[2], goal[index].dir[2], step, done);

    if (done == 3) {
        return 1;
    }

    return 0;
}

int boss3d_util_ambient_color_to(unsigned char index, unsigned char step)
{
    int done = 0;
    AnimeAmbient *ambient = boss3D_all_work->ambients;
    AnimeAmbient *goal = boss3D_all_work->ambient_goals;

    BOSS3D_STEP_TOWARD(ambient[index].col[0], goal[index].col[0], step, done);
    BOSS3D_STEP_TOWARD(ambient[index].col[1], goal[index].col[1], step, done);
    BOSS3D_STEP_TOWARD(ambient[index].col[2], goal[index].col[2], step, done);

    if (done == 3) {
        return 1;
    }

    return 0;
}

void boss3d_util_clamp(float *value, float min, float max)
{
    if (*value < min) {
        *value = min;
    }
    if (*value > max) {
        *value = max;
    }
}

void boss3d_util_clamp_abs(float *value, float limit)
{
    float bound = ABSF(limit);

    if (*value < -bound) {
        *value = -bound;
    }
    if (*value > bound) {
        *value = bound;
    }
}

int boss3d_util_logo_create(Task *task, float scale, unsigned char pri, float x, float y, float z,
                            float floor, float speed)
{
    Task *piece = (Task *)tsk_create_model_last(boss3d_util_logo_main, ANIME_MODEL(g_logo_dl),
                                                g_impact_atk_koban_dl, x, y, z, 0x8000, 0x8000,
                                                0x8000, scale, scale, scale, WAVE_LOGO, 0);

    if (piece != NULL) {
        Obj *head;

        piece->BSlogo_max_vy = speed;
        piece->BSvy = speed;
        piece->BSvx = 0.0f;
        piece->BSvz = 0.0f;
        head = piece->obj_head;
        piece->BSlogo_floor = floor;
        head->pri = pri;
    }
}

void boss3d_util_logo_main(Task *task, ObjSolid *obj)
{
    boss3d_util_fall(task, -0.05f);
    boss3d_util_clamp_abs(&task->BSvy, task->BSlogo_max_vy);

    if (obj->ty <= task->BSlogo_floor) {
        obj->ty = task->BSlogo_floor;
        task->BSvy = task->BSvy * -1.0f / 2;
        if (task->BSvy < 0.01) {
            tsk_chg(boss3d_util_logo_idle);
        }
    }
}

void boss3d_util_logo_idle(Task *task, ObjSolid *obj) {}

void boss3d_util_ryo_create(unsigned char kind, float x, float y, float z)
{
    Task *task;
    ObjSolid *model;
    ObjSolid *head;
    unsigned int id;
    Gfx *list;
    float burst_x = 0.0f;
    float burst_y = 0.0f;
    float burst_z = 0.0f;

    if (kind == 5) {
        id = ANIME_MODEL(g_ryo_dl_40);
    } else {
        id = ANIME_MODEL(g_ryo_dl_120);
    }

    list = g_impact_atk_koban_dl;
    okutani_calc_vel_to(300.0f, x, y, z, &burst_x, &burst_y, &burst_z);

    task = tsk_create_model_last_from(boss3D_all_work->impact_task, boss3d_util_ryo_main, id, list,
                                      burst_x, burst_y, burst_z, 0x8000, 0x8000, 0x8000, 0.4f, 0.4f,
                                      0.4f, WAVE_RYO, 0);
    if (task != NULL) {
        if (kind == 20) {
            model = okutani_add_solid(task, id, list, burst_x, burst_y + 30.0f, burst_z, 0x8000,
                                      0x8000, 0x8000, 0.4f, 0.4f, 0.4f, WAVE_RYO, 0);
            if (model != NULL) {
                model->header.pri = 8;
            }
        }

        head = (ObjSolid *)task->obj_head;
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        task->BStimer = 30;
        task->BSvy = 1.0f;
        head->header.pri = 8;
        sd_location_play_solid(0x26B, &boss3D_all_work->view, head);
    }
}

void boss3d_util_ryo_main(Task *task, ObjSolid *obj)
{
    boss3d_util_move_y(task);

    if (--task->BStimer == 0) {
        tsk_kill_self_and_children();
    }
}
