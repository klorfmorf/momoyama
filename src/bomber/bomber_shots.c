/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_shots.h"
#include "bomber/bomber.h"
#include "sys/tsk.h"

void bomber_shots_init(Task *task, ObjSolid *obj)
{
    tsk_chg(bomber_shots_idle);
}

void bomber_shots_idle(Task *task, ObjSolid *obj) {}

void bomber_shots_remove(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task **list;
    unsigned char count;
    unsigned char i;

    BOMBER_WORK(task)->hit.id = 0xFFFF;
    list = game->shot_list;
    count = game->shot_count;
    for (i = 0; list[i] != task; i++) {
    }
    count--;
    game->shot_count = count;

    while (i < count) {
        list[i] = list[i + 1];
        i++;
    }

    tsk_kill_with_children(task);
}

unsigned char bomber_shots_is_full(BomberGame *game)
{
    return game->shot_count >= 6;
}

void bomber_shots_add(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    unsigned char count = game->shot_count;

    game->shot_list[count] = task;
    game->shot_count = count + 1;
}
