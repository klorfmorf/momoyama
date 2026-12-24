#ifndef DOUCHU_PL_SE_H
#define DOUCHU_PL_SE_H

#include "common.h"
#include "task.h"

void pl_se_play_voice(Task *task, unsigned short index);
void pl_se_play_anim_sounds(Task *task, unsigned char index);
void pl_se_play_rand_sd(Task *task, int index);

#endif  // DOUCHU_PL_SE_H
