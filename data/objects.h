#ifndef DATA_OBJECTS_H
#define DATA_OBJECTS_H

#include "common.h"
#include "task.h"
#include "enemy/ene_main.h"
#include "enemy/ene_spawn.h"

// clang-format off
#define OBJECTS(name, id)                 \
    extern EneSpawn  g_##name##_spawns[]; \
    extern EneGrid   g_##name##_grid;     \
    extern EneSpawn *g_##name##_cells[];
#include "waves.h"
// clang-format on

#endif  // DATA_OBJECTS_H
