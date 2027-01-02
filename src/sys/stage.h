#ifndef SYS_STAGE_H
#define SYS_STAGE_H

#include "common.h"

typedef enum StageGroup {
    STAGE_GROUP_SIRO = 0,
    STAGE_GROUP_DOUCHU = 1,
    STAGE_GROUP_MACHI = 2,
    STAGE_GROUP_SHOP = 3,
    STAGE_GROUP_BOMBER = 4,
    STAGE_GROUP_BOSS3D = 5,
    STAGE_GROUP_WORLD_MAP = 6,
    STAGE_GROUP_OP = 7,
    STAGE_GROUP_GAME_OP = 8,
    STAGE_GROUP_BOSS3D_OP = 9,
    STAGE_GROUP_DIARY = 10,
    STAGE_GROUP_GOE_TEAM_LOGO = 11,
    STAGE_GROUP_GAMEOVER = 12
} StageGroup;

typedef enum StageFirst {
    STAGE_FIRST_SIRO = 0,
    STAGE_FIRST_DOUCHU = 300,
    STAGE_FIRST_MACHI = 350,
    STAGE_FIRST_SHOP = 400,
    STAGE_FIRST_BOMBER = 540,
    STAGE_FIRST_BOSS3D = 544,
    STAGE_FIRST_WORLD_MAP = 549,
    STAGE_FIRST_OP = 561,
    STAGE_FIRST_GAME_OP = 588,
    STAGE_FIRST_BOSS3D_OP = 607,
    STAGE_FIRST_DIARY = 613,
    STAGE_FIRST_GOE_TEAM_LOGO = 618,
    STAGE_FIRST_GAMEOVER = 619,
    STAGE_COUNT = 620
} StageFirst;

typedef enum StageTable { STAGE_TABLE_CASTLE_2 = 4, STAGE_TABLE_CASTLE_3_4 = 5 } StageTable;

void stage_init_from_save(void);
void stage_init_next(void);
void stage_set_group(void);
void stage_unlock_input(void);
int stage_pl_died(void);
int stage_lose_health(void);
int stage_lose_life(void);
void stage_refill_health(void);

#endif  // SYS_STAGE_H
