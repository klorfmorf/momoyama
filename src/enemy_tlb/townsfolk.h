#ifndef ENEMY_TLB_TOWNSFOLK_H
#define ENEMY_TLB_TOWNSFOLK_H

#include "common.h"
#include "task.h"

#define Earg_point_x       work.E.buf[2].h0
#define Earg_point_z       work.E.buf[2].h1

#define Erunner_timer      work.E.buf[3].hu0
#define Erunner_path       work.E.buf[4].p
#define Erunner_path_index work.E.buf[5].hu0
#define Erunner_path_step  work.E.buf[5].hu1
#define Erunner_hit        work.E.buf[6].hu0
#define Erunner_caught_ryo work.E.buf[6].hu1

void townsfolk_talker_common_init(Task *task);
void townsfolk_brown_man_2_init(Task *task, ObjSolid *obj);
void townsfolk_brown_man_2_main(Task *task, ObjSolid *obj);
void townsfolk_dog_init(Task *task, ObjSolid *obj);
void townsfolk_dog_talk(Task *task, ObjSolid *obj);
void townsfolk_old_man_init(Task *task, ObjSolid *obj);
void townsfolk_old_man_talk(Task *task, ObjSolid *obj);
void townsfolk_boy_init(Task *task, ObjSolid *obj);
void townsfolk_boy_talk(Task *task, ObjSolid *obj);
void townsfolk_purple_woman_init(Task *task, ObjSolid *obj);
void townsfolk_purple_woman_talk(Task *task, ObjSolid *obj);
void townsfolk_girl_init(Task *task, ObjSolid *obj);
void townsfolk_girl_talk(Task *task, ObjSolid *obj);
void townsfolk_folkypoke_girl_init(Task *task, ObjSolid *obj);
void townsfolk_folkypoke_boy_init(Task *task, ObjSolid *obj);
void townsfolk_brown_man_init(Task *task, ObjSolid *obj);
void townsfolk_brown_man_talk(Task *task, ObjSolid *obj);
void townsfolk_suri_tousou(Task *task);
int townsfolk_suri_check_hit(Task *task);
void townsfolk_suri_init(Task *task, ObjSolid *obj);
void townsfolk_suri_wait(Task *task, ObjSolid *obj);
void townsfolk_suri_chase(Task *task, ObjSolid *obj);
void townsfolk_suri_turn_home(Task *task, ObjSolid *obj);
void townsfolk_suri_walk_home(Task *task, ObjSolid *obj);
void townsfolk_suri_hit_pause(Task *task, ObjSolid *obj);
void townsfolk_suri_flee(Task *task, ObjSolid *obj);
void townsfolk_suri_mark_init(Task *task, ObjSolid *obj);
void townsfolk_suri_mark_rise(Task *task, ObjSolid *obj);
void townsfolk_hiker_init(Task *task, ObjSolid *obj);
void townsfolk_hiker_talk(Task *task, ObjSolid *obj);
void townsfolk_hiker_or_boy_init(Task *task, ObjSolid *obj);
void townsfolk_middle_aged_man_init(Task *task, ObjSolid *obj);
void townsfolk_middle_aged_man_talk(Task *task, ObjSolid *obj);
void townsfolk_blue_man_init(Task *task, ObjSolid *obj);
void townsfolk_blue_man_talk(Task *task, ObjSolid *obj);
void townsfolk_farmer_init(Task *task, ObjSolid *obj);
void townsfolk_farmer_talk(Task *task, ObjSolid *obj);
void townsfolk_running_man_init(Task *task, ObjSolid *obj);
void townsfolk_running_man_talk(Task *task, ObjSolid *obj);
void townsfolk_red_woman_init(Task *task, ObjSolid *obj);
void townsfolk_red_woman_talk(Task *task, ObjSolid *obj);
void townsfolk_ronin_init(Task *task, ObjSolid *obj);
void townsfolk_ronin_talk(Task *task, ObjSolid *obj);
void townsfolk_guard_init(Task *task, ObjSolid *obj);
void townsfolk_guard_talk(Task *task, ObjSolid *obj);
void townsfolk_lantern_guard_init(Task *task, ObjSolid *obj);
void townsfolk_lantern_guard_talk(Task *task, ObjSolid *obj);
void townsfolk_young_woman_init(Task *task, ObjSolid *obj);
void townsfolk_young_woman_talk(Task *task, ObjSolid *obj);
void townsfolk_idle(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_TOWNSFOLK_H
