#ifndef SYS_SD_LOCATION_H
#define SYS_SD_LOCATION_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct SdTaskWork {
    /* 0x00 */ unsigned short sd_id;
    /* 0x04 */ AnimeCamera *camera;
    /* 0x08 */ ObjSolid *solid;
    /* 0x0C */ float range;
} SdTaskWork;  // size = 0x10

#define SD_TASK_WORK(task) ((SdTaskWork *)(task)->work.words)

void sd_location_play_solid(unsigned short id, AnimeCamera *camera, ObjSolid *obj);
void sd_location_play_pos(unsigned short id, AnimeCamera *camera, float x, float y, float z);
void sd_location_play_screen_x(unsigned short id, float screen_x);
void sd_location_play_solid_range(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                  float range);
void sd_location_play_solid_yaw_range(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                      float range);
void sd_location_play_solid_on_screen(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                      float range);
void sd_location_play_solid_near_screen(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                        float range);
void sd_location_play_pos_range(unsigned short id, AnimeCamera *camera, float x, float y, float z,
                                float range);
void sd_location_play_pos_yaw_range(unsigned short id, AnimeCamera *camera, float x, float y,
                                    float z, float range);
void sd_location_play_screen_x_range(unsigned short id, float screen_x, float distance);
void sd_location_main(Task *task, Obj *obj);
int sd_location_stop(Task *task);
Task *sd_location_create(Task *parent, unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                         float range);
void sd_location_play_solid_yaw(unsigned short id, AnimeCamera *camera, ObjSolid *obj);
void sd_location_play_pos_yaw(unsigned short id, AnimeCamera *camera, float x, float y, float z);
void sd_location_play_solid_yaw_range_2(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                        float range);
void sd_location_play_pos_yaw_range_2(unsigned short id, AnimeCamera *camera, float x, float y,
                                      float z, float range);

#endif  // SYS_SD_LOCATION_H
