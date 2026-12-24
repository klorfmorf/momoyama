/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/vram_wall.h"
#include "sys/xvram.h"

ColHit vram_wall_check(float x, float y, float top, float z, float radius)
{
    ColHit ray;
    ColHit best;
    int pad[14];
    float radius_sq;
    float far_push;
    float near_push;
    float max_x;
    float min_x;
    float max_z;
    float min_z;

    far_push = radius * 0.866025403;
    near_push = radius * 0.5;
    radius_sq = radius * radius;
    best.result = 0;
    best.dist_sq = radius_sq + 1.0f;
    max_x = 0.0f;
    min_x = 0.0f;
    max_z = 0.0f;
    min_z = 0.0f;

    ray = xvram_cast_stage(x, y, z, 1.0f, 0.0f, 0.0f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, 0.64f, 0.0f, 0.36f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, far_push);
        WALL_PUSH_DOWN(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, 0.36f, 0.0f, 0.64f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, near_push);
        WALL_PUSH_DOWN(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, 0.0f, 0.0f, 1.0f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_z, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, -0.36f, 0.0f, 0.64f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, near_push);
        WALL_PUSH_DOWN(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, -0.64f, 0.0f, 0.36f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, far_push);
        WALL_PUSH_DOWN(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, -1.0f, 0.0f, 0.0f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, -0.64f, 0.0f, -0.36f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, far_push);
        WALL_PUSH_UP(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, -0.36f, 0.0f, -0.64f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, near_push);
        WALL_PUSH_UP(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, 0.0f, 0.0f, -1.0f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_z, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, 0.36f, 0.0f, -0.64f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, near_push);
        WALL_PUSH_UP(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, y, z, 0.64f, 0.0f, -0.36f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, far_push);
        WALL_PUSH_UP(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, 1.0f, 0.0f, 0.0f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, 0.64f, 0.0f, 0.36f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, far_push);
        WALL_PUSH_DOWN(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, 0.36f, 0.0f, 0.64f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, near_push);
        WALL_PUSH_DOWN(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, 0.0f, 0.0f, 1.0f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_z, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, -0.36f, 0.0f, 0.64f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, near_push);
        WALL_PUSH_DOWN(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, -0.64f, 0.0f, 0.36f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, far_push);
        WALL_PUSH_DOWN(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, -1.0f, 0.0f, 0.0f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, -0.64f, 0.0f, -0.36f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, far_push);
        WALL_PUSH_UP(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, -0.36f, 0.0f, -0.64f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, near_push);
        WALL_PUSH_UP(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, 0.0f, 0.0f, -1.0f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_z, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, 0.36f, 0.0f, -0.64f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, near_push);
        WALL_PUSH_UP(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ray = xvram_cast_stage(x, top, z, 0.64f, 0.0f, -0.36f, radius + 2.0f);
    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, far_push);
        WALL_PUSH_UP(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    if (best.result == COL_HIT) {
        best.ans_y = 0.0f;
        best.hit_x = max_x + min_x;
        best.hit_z = max_z + min_z;
    }

    return best;
}

void vram_wall_add_push(float *max_a, float *min_a, float *max_b, float *min_b, ColHit *ray)
{
    if (ray->hit_x > 0.0f) {
        if (*max_a < ray->hit_x) {
            *max_a = ray->hit_x;
        }
    } else if (ray->hit_x < *min_a) {
        *min_a = ray->hit_x;
    }

    if (ray->hit_z > 0.0f) {
        if (*max_b < ray->hit_z) {
            *max_b = ray->hit_z;
        }
    } else if (ray->hit_z < *min_b) {
        *min_b = ray->hit_z;
    }
}
