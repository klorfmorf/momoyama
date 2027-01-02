/*
 * Author: Masahiro Yamamoto
 */

#include "sys/dracam.h"
#include "douchu/pl_init.h"
#include "sys/amem.h"
#include "sys/math.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/spline.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/yamamoto.h"

void dracam_hide_pl_cam(void)
{
    if (g_cam_task != NULL && g_cam_obj != NULL) {
        g_cam_task->status |= TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
        g_cam_obj->hidden = 1;
        g_cam_obj->header.kind |= OBJ_HIDDEN;
    }
}

void dracam_show_pl_cam(void)
{
    if (g_cam_task != NULL && g_cam_obj != NULL) {
        g_cam_task->status &= ~(TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW);
        g_cam_obj->hidden = 0;
        g_cam_obj->header.kind &= ~OBJ_HIDDEN;
    }
}

void dracam_hide_stage_light(void)
{
    if (g_sys->stage_lighting_task != NULL) {
        g_sys->stage_lighting_task->status |= TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
        g_sys->stage_lighting_task->obj_head->kind |= OBJ_HIDDEN;
    }
}

void dracam_show_stage_light(void)
{
    if (g_sys->stage_lighting_task != NULL) {
        g_sys->stage_lighting_task->status &=
            ~(TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW);
        g_sys->stage_lighting_task->obj_head->kind &= ~OBJ_HIDDEN;
    }
}

void dracam_main(Task *task, Obj *obj)
{
    DracamWork *L = DRACAM_WORK(task);
    Vec3f eye;

    DRACAM_STEP(L->fovy, L->fovy_target, L->fovy_speed);

    if (L->path_frame < L->path_frames) {
        spline_get_pos(&eye, L->path, (float)L->path_frame / L->path_frames);
        dracam_move_pos(task, eye.x, eye.y, eye.z);
        L->path_frame++;
    }

    DRACAM_STEP(L->eye_x, L->eye_x_target, L->eye_x_speed);
    DRACAM_STEP(L->eye_y, L->eye_y_target, L->eye_y_speed);
    DRACAM_STEP(L->eye_z, L->eye_z_target, L->eye_z_speed);
    DRACAM_STEP(L->at_x, L->at_x_target, L->at_x_speed);
    DRACAM_STEP(L->at_y, L->at_y_target, L->at_y_speed);
    DRACAM_STEP(L->at_z, L->at_z_target, L->at_z_speed);

    L->camera->fovy = L->fovy + 0.5;
    L->camera->eye.x = L->eye_x;
    L->camera->eye.y = L->eye_y;
    L->camera->eye.z = L->eye_z;
    L->camera->at.x = L->at_x;
    L->camera->at.y = L->at_y;
    L->camera->at.z = L->at_z;

    if (L->shake_period) {
        if (L->shake_period < L->shake_timer) {
            if (L->shake_timer <= L->shake_period * 2) {
                L->camera->at.x += L->shake_x;
                L->camera->eye.x += L->shake_x;
                L->camera->at.y += L->shake_y;
                L->camera->eye.y += L->shake_y;
                L->camera->at.z += L->shake_z;
                L->camera->eye.z += L->shake_z;
            } else {
                L->shake_timer = 0;
            }
        }

        L->shake_timer++;
    }

    if (ABS_DIFF(L->camera->at.x, L->camera->eye.x) < 1.0f
        && ABS_DIFF(L->camera->at.z, L->camera->eye.z) < 1.0f) {
        L->camera->at.z += 1.0f;
    }
}

Task *dracam_destroy(Task *task)
{
    DracamWork *L = DRACAM_WORK(task);

    PRINTF(("dracam_destroy: in \n"));

    if (L->camera != NULL) {
        amem_free(g_sys->memory_blocks, L->camera);
    }
    if (L->path != NULL) {
        amem_free(g_sys->memory_blocks, L->path);
    }

    tsk_kill_with_children(task);
    PRINTF(("dracam_destroy: out \n"));
    return NULL;
}

// Defined here to match the order of .rodata
const char g_dracam_cam_type_error_text[] = "Error: _type_=%d \n";

int dracam_is_moving(Task *task)
{
    DracamWork *L = DRACAM_WORK(task);
    int moving = 0;

    if ((1e-05) < L->fovy_speed) {
        moving = DRACAM_MOVING_VIEW;
    }
    if ((1e-05) < L->eye_x_speed) {
        moving |= DRACAM_MOVING_POS_X;
    }
    if ((1e-05) < L->eye_y_speed) {
        moving |= DRACAM_MOVING_POS_Y;
    }
    if ((1e-05) < L->eye_z_speed) {
        moving |= DRACAM_MOVING_POS_Z;
    }
    if ((1e-05) < L->at_x_speed) {
        moving |= DRACAM_MOVING_IPOS_X;
    }
    if ((1e-05) < L->at_y_speed) {
        moving |= DRACAM_MOVING_IPOS_Y;
    }
    if ((1e-05) < L->at_z_speed) {
        moving |= DRACAM_MOVING_IPOS_Z;
    }

    return moving;
}

void dracam_stop(Task *task)
{
    DracamWork *L = DRACAM_WORK(task);

    L->fovy_speed = 0.0f;
    L->eye_x_speed = 0.0f;
    L->eye_y_speed = 0.0f;
    L->eye_z_speed = 0.0f;
    L->at_x_speed = 0.0f;
    L->at_y_speed = 0.0f;
    L->at_z_speed = 0.0f;
    L->path_frame = L->path_frames = 0;
}

void dracam_set_steps(Task *task, float steps)
{
    DracamWork *L = DRACAM_WORK(task);

    L->steps = steps;
}

void dracam_move_view(Task *task, float target)
{
    DracamWork *L = DRACAM_WORK(task);

    L->fovy_target = target;
    L->fovy_speed = ABS_DIFF(L->fovy_target, L->fovy) / L->steps;
}

void dracam_set_view(Task *task, int value)
{
    DracamWork *L = DRACAM_WORK(task);

    L->fovy_speed = 0.0f;
    L->fovy = value;
}

void dracam_move_pos(Task *task, float x, float y, float z)
{
    DracamWork *L = DRACAM_WORK(task);

    L->eye_x_target = x;
    L->eye_y_target = y;
    L->eye_z_target = z;
    L->eye_x_speed = ABS_DIFF(L->eye_x_target, L->eye_x) / L->steps;
    L->eye_y_speed = ABS_DIFF(L->eye_y_target, L->eye_y) / L->steps;
    L->eye_z_speed = ABS_DIFF(L->eye_z_target, L->eye_z) / L->steps;
}

void dracam_set_shake(Task *task, int period, float x, float y, float z)
{
    DracamWork *L = DRACAM_WORK(task);

    L->shake_period = period;
    L->shake_x = x;
    L->shake_y = y;
    L->shake_z = z;
}

void dracam_move_pos_path(Task *task, int count, Vec3f *points, float tension, short steps)
{
    DracamWork *L = DRACAM_WORK(task);

    L->path->type = SPLINE_CARDINAL;
    L->path->count = count;
    L->path->tension = tension;
    L->path->points = points;
    L->path_frame = 0;
    L->path_frames = steps;
}

void dracam_move_ipos(Task *task, float x, float y, float z)
{
    DracamWork *L = DRACAM_WORK(task);

    L->at_x_target = x;
    L->at_y_target = y;
    L->at_z_target = z;
    L->at_x_speed = ABS_DIFF(L->at_x_target, L->at_x) / L->steps;
    L->at_y_speed = ABS_DIFF(L->at_y_target, L->at_y) / L->steps;
    L->at_z_speed = ABS_DIFF(L->at_z_target, L->at_z) / L->steps;
}

void dracam_move_ipos_xz(Task *task, float x, float z)
{
    DracamWork *L = DRACAM_WORK(task);

    L->at_x_target = x;
    L->at_z_target = z;
    L->at_x_speed = ABS_DIFF(L->at_x_target, L->at_x) / L->steps;
    L->at_z_speed = ABS_DIFF(L->at_z_target, L->at_z) / L->steps;
}

void dracam_move_ipos_y(Task *task, float y)
{
    DracamWork *L = DRACAM_WORK(task);

    L->at_y_target = y;
    L->at_y_speed = ABS_DIFF(L->at_y_target, L->at_y) / L->steps;
}

void dracam_set_pos(Task *task, float x, float y, float z)
{
    DracamWork *L = DRACAM_WORK(task);

    L->eye_z_speed = L->eye_y_speed = L->eye_x_speed = 0.0f;
    L->eye_x = x;
    L->eye_y = y;
    L->eye_z = z;
}

void dracam_set_pos_y(Task *task, float y)
{
    DracamWork *L = DRACAM_WORK(task);

    L->eye_y = y;
    L->eye_y_speed = 0.0f;
}

void dracam_get_pos(Task *task, float *x, float *y, float *z)
{
    DracamWork *L = DRACAM_WORK(task);

    *x = L->eye_x;
    *y = L->eye_y;
    *z = L->eye_z;
}

void dracam_set_ipos(Task *task, float x, float y, float z)
{
    DracamWork *L = DRACAM_WORK(task);

    L->at_z_speed = L->at_y_speed = L->at_x_speed = 0.0f;
    L->at_x = x;
    L->at_y = y;
    L->at_z = z;
}

void dracam_set_ipos_y(Task *task, float y)
{
    DracamWork *L = DRACAM_WORK(task);

    L->at_y = y;
    L->at_y_speed = 0.0f;
}

void dracam_get_ipos(Task *task, float *x, float *y, float *z)
{
    DracamWork *L = DRACAM_WORK(task);

    *x = L->at_x;
    *y = L->at_y;
    *z = L->at_z;
}

void dracam_set_cam(Task *task, AnimeCamera *key)
{
    DracamWork *L = DRACAM_WORK(task);

    *L->camera = *key;
    dracam_set_pos(task, key->eye.x, key->eye.y, key->eye.z);
    dracam_set_ipos(task, key->at.x, key->at.y, key->at.z);
    dracam_set_view(task, key->fovy);
}

void dracam_copy_cam(Task *task, AnimeCamera *out)
{
    DracamWork *L = DRACAM_WORK(task);

    *out = *L->camera;
}

AnimeCamera *dracam_get_cam(Task *task)
{
    DracamWork *L = DRACAM_WORK(task);

    return L->camera;
}

Task *dracam_create(Task *task, int priority)
{
    Task *camera = tsk_create_last_from(task, dracam_main, 0);
    DracamWork *L;
    ObjSolid *node;

    PRINTF(("dracam_create\n"));

    if (camera == NULL) {
        return NULL;
    }

    L = DRACAM_WORK(camera);
    L->camera = amem_alloc(g_sys->memory_blocks, sizeof(AnimeCamera));
    if (L->camera == NULL) {
        PRINTF(("Error: out of memory in dracam_create\n"));
        dracam_destroy(camera);
        return NULL;
    }

    *L->camera = g_yamamoto_link2D_cam;
    L->path = amem_alloc(g_sys->memory_blocks, sizeof(SplinePath));
    if (L->path == NULL) {
        PRINTF(("Error: out of memory in dracam_create\n"));
        dracam_destroy(camera);
        return NULL;
    }

    node = obj_alloc_back(camera, OBJ_KIND_SOLID, 1);
    if (node == NULL) {
        PRINTF(("Error: in dracam_create\n"));
        return NULL;
    }

    node->header.kind = OBJ_KIND_SOLID;
    node->AModel = (unsigned int)L->camera + ANIME_KIND_CAMERA;
    node->sx = node->sy = node->sz = 1.0f;
    node->header.pri = priority;

    L->eye_z = L->eye_y = 100.0f;
    L->eye_x = 0.0f;
    L->at_z = L->at_y = L->at_x = 0.0f;
    L->fovy = 2560.0f;
    L->steps = 20.0f;

    PRINTF(("dracam_create end\n"));
    return camera;
}

void dralig_main(Task *task, Obj *obj)
{
    DemoLightWork *L = DEMO_LIGHT_WORK(task);
    Vec3f dir;

    DRACAM_STEP(L->dir_x, L->dir_x_target, L->dir_x_speed);
    DRACAM_STEP(L->dir_y, L->dir_y_target, L->dir_y_speed);
    DRACAM_STEP(L->dir_z, L->dir_z_target, L->dir_z_speed);
    DRACAM_STEP(L->r, L->r_target, L->r_speed);
    DRACAM_STEP(L->g, L->g_target, L->g_speed);
    DRACAM_STEP(L->b, L->b_target, L->b_speed);
    DRACAM_STEP(L->ambient_r, L->ambient_r_target, L->ambient_r_speed);
    DRACAM_STEP(L->ambient_g, L->ambient_g_target, L->ambient_g_speed);
    DRACAM_STEP(L->ambient_b, L->ambient_b_target, L->ambient_b_speed);

    dir.x = L->dir_x;
    dir.y = L->dir_y;

    dir.z = L->dir_z;
    if (ABSF(dir.x) < 0.01 && ABSF(dir.y) < 0.01 && ABSF(dir.z) < 0.01) {
        dir.z = 1.0f;
    }

    math_normalize(&dir);
    L->light.dir[0] = dir.x * 125.0f;
    L->light.dir[1] = dir.y * 125.0f;
    L->light.dir[2] = dir.z * 125.0f;
    L->light.col[0] = L->r;
    L->light.col[1] = L->g;
    L->light.col[2] = L->b;
    L->ambient.col[0] = L->ambient_r;
    L->ambient.col[1] = L->ambient_g;
    L->ambient.col[2] = L->ambient_b;
}

void dralig_set_steps(Task *task, float steps)
{
    DemoLightWork *L = DEMO_LIGHT_WORK(task);

    L->steps = steps;
}

void dralig_set_dir(Task *task, float x, float y, float z)
{
    DemoLightWork *L = DEMO_LIGHT_WORK(task);

    L->dir_x = x;
    L->dir_y = y;
    L->dir_z = z;
}

void dralig_set_color(Task *task, unsigned char r, unsigned char g, unsigned char b)
{
    DemoLightWork *L = DEMO_LIGHT_WORK(task);

    L->r = r;
    L->g = g;
    L->b = b;
}

void dralig_set_ambient(Task *task, unsigned char r, unsigned char g, unsigned char b)
{
    DemoLightWork *L = DEMO_LIGHT_WORK(task);

    L->ambient_r = r;
    L->ambient_g = g;
    L->ambient_b = b;
}

void dralig_hide(Task *task)
{
    task->obj_tail->kind |= OBJ_HIDDEN;
}

void dralig_move_dir(Task *task, float x, float y, float z)
{
    DemoLightWork *L = DEMO_LIGHT_WORK(task);

    L->dir_x_target = x;
    L->dir_y_target = y;
    L->dir_z_target = z;
    L->dir_x_speed = ABS_DIFF(L->dir_x_target, L->dir_x) / L->steps;
    L->dir_y_speed = ABS_DIFF(L->dir_y_target, L->dir_y) / L->steps;
    L->dir_z_speed = ABS_DIFF(L->dir_z_target, L->dir_z) / L->steps;
}

void dralig_move_color(Task *task, unsigned char r, unsigned char g, unsigned char b)
{
    DemoLightWork *L = DEMO_LIGHT_WORK(task);

    L->r_target = r;
    L->g_target = g;
    L->b_target = b;
    L->r_speed = ABS_DIFF(L->r_target, L->r) / L->steps;
    L->g_speed = ABS_DIFF(L->g_target, L->g) / L->steps;
    L->b_speed = ABS_DIFF(L->b_target, L->b) / L->steps;
}

void dralig_move_ambient(Task *task, unsigned char r, unsigned char g, unsigned char b)
{
    DemoLightWork *L = DEMO_LIGHT_WORK(task);

    L->ambient_r_target = r;
    L->ambient_g_target = g;
    L->ambient_b_target = b;
    L->ambient_r_speed = ABS_DIFF(L->ambient_r_target, L->ambient_r) / L->steps;
    L->ambient_g_speed = ABS_DIFF(L->ambient_g_target, L->ambient_g) / L->steps;
    L->ambient_b_speed = ABS_DIFF(L->ambient_b_target, L->ambient_b) / L->steps;
}

// Defined here to match the order of .rodata
const char g_dracam_light_type_error_text[] = "Error: _type_=%d \n";

Task *dralig_create(Task *task, int priority)
{
    Task *light = tsk_create_last_from(task, dralig_main, 0);
    DemoLightWork *L;
    ObjSolid *node;

    if (light == NULL) {
        return NULL;
    }

    L = DEMO_LIGHT_WORK(light);
    L->dir_x = 100.0f;
    L->dir_y = 100.0f;
    L->dir_z = 100.0f;
    L->r = 255.0f;
    L->g = 255.0f;
    L->b = 255.0f;
    L->ambient_r = 96.0f;
    L->ambient_g = 96.0f;
    L->ambient_b = 96.0f;
    L->steps = 20.0f;

    node = obj_alloc_back(light, OBJ_KIND_SOLID, 1);
    if (node == NULL) {
        PRINTF(("Error: in atlas_create\n"));
        return NULL;
    }

    node->header.kind = OBJ_KIND_SOLID;
    node->AModel = (unsigned int)&L->light + ANIME_KIND_LIGHT;
    node->header.pri = priority;

    node = obj_alloc_back(light, OBJ_KIND_SOLID, 1);
    if (node == NULL) {
        PRINTF(("Error: in atlas_create\n"));
        return NULL;
    }

    node->header.kind = OBJ_KIND_SOLID;
    node->AModel = (unsigned int)&L->ambient + ANIME_KIND_AMBIENT;
    node->header.pri = priority;
    PRINTF(("dralig_create end\n"));

    return light;
}
