#ifndef DOUCHU_CAM_UPDATE_H
#define DOUCHU_CAM_UPDATE_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

#define Opl_dist work[2].fl

void cam_update_main(Task *task, ObjSolid *obj);
int cam_update_place_key(Task *task, AnimeCamera *motion);
void cam_update_ease_look_scale(Task *task, AnimeCamera *motion);
void cam_update_set_pitch(Task *task, AnimeCamera *motion);
#ifndef JAPAN_0
void cam_update_clamp_pitch(unsigned short *angle);
#endif
int cam_update_follow_facing(Task *task);

extern unsigned short g_cam_update_pitch_target;
extern unsigned char g_cam_update_mode_req;

#endif  // DOUCHU_CAM_UPDATE_H
