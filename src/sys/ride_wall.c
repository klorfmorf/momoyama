/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/ride_wall.h"
#include "sys/ride.h"
#include "sys/vram_wall.h"

ColHit ride_wall_check(float x, float y, float top, float z, float radius)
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

    ride_wall_cast(&ray, x, y, z, 1.0f, 0.0f, 0.0f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, 0.64f, 0.0f, 0.36f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, far_push);
        WALL_PUSH_DOWN(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, 0.36f, 0.0f, 0.64f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, near_push);
        WALL_PUSH_DOWN(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, 0.0f, 0.0f, 1.0f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_z, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, -0.36f, 0.0f, 0.64f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, near_push);
        WALL_PUSH_DOWN(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, -0.64f, 0.0f, 0.36f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, far_push);
        WALL_PUSH_DOWN(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, -1.0f, 0.0f, 0.0f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, -0.64f, 0.0f, -0.36f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, far_push);
        WALL_PUSH_UP(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, -0.36f, 0.0f, -0.64f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, near_push);
        WALL_PUSH_UP(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, 0.0f, 0.0f, -1.0f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_z, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, 0.36f, 0.0f, -0.64f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, near_push);
        WALL_PUSH_UP(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, y, z, 0.64f, 0.0f, -0.36f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, far_push);
        WALL_PUSH_UP(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, 1.0f, 0.0f, 0.0f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, 0.64f, 0.0f, 0.36f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, far_push);
        WALL_PUSH_DOWN(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, 0.36f, 0.0f, 0.64f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, near_push);
        WALL_PUSH_DOWN(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, 0.0f, 0.0f, 1.0f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_z, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, -0.36f, 0.0f, 0.64f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, near_push);
        WALL_PUSH_DOWN(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, -0.64f, 0.0f, 0.36f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, far_push);
        WALL_PUSH_DOWN(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, -1.0f, 0.0f, 0.0f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, -0.64f, 0.0f, -0.36f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, far_push);
        WALL_PUSH_UP(ray.hit_z, near_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, -0.36f, 0.0f, -0.64f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_x, near_push);
        WALL_PUSH_UP(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, 0.0f, 0.0f, -1.0f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_UP(ray.hit_z, radius);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, 0.36f, 0.0f, -0.64f, radius + 2.0f);

    if (ray.result == COL_HIT && ray.dist_sq <= radius_sq && ray.normal.y < 0.5) {
        if (ray.dist_sq < best.dist_sq) {
            best = ray;
        }

        WALL_PUSH_DOWN(ray.hit_x, near_push);
        WALL_PUSH_UP(ray.hit_z, far_push);
        vram_wall_add_push(&max_x, &min_x, &max_z, &min_z, &ray);
    }

    ride_wall_cast(&ray, x, top, z, 0.64f, 0.0f, -0.36f, radius + 2.0f);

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

void ride_wall_cast(ColHit *ray, float x, float y, float z, float dir_x, float dir_y, float dir_z,
                    float length)
{
    ray->x = x;
    ray->y = y;
    ray->z = z;
    ray->move_x = dir_x;
    ray->move_y = dir_y;
    ray->move_z = dir_z;
    ride_cast(ray, 1, length + 2.0f);
}
