#ifndef ENEMY_ENE_ROUND_TRIP_H
#define ENEMY_ENE_ROUND_TRIP_H

#include "common.h"
#include "task.h"

#define Eou_tm work.E.buf[0].hu0
#define Eou_x  work.E.buf[2].h0
#define Eou_y  work.E.buf[2].h1
#define Eou_z  work.E.buf[3].h0

void ene_round_trip_init(Task *task, unsigned short angle_x, unsigned short angle_y, short dist,
                         unsigned char period);
void ene_round_trip_move(Task *task);

#endif  // ENEMY_ENE_ROUND_TRIP_H
