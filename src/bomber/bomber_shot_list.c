/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_shot_list.h"
#include "bomber/bomber.h"
#include "sys/tsk.h"

void bomber_shot_list_init(Task *task, ObjSolid *obj)
{
    tsk_chg(bomber_shot_list_idle);
}

void bomber_shot_list_idle(Task *task, ObjSolid *obj) {}

void bomber_shot_list_remove(Task *task)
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

unsigned char bomber_shot_list_is_full(BomberGame *game)
{
    return game->shot_count >= 6;
}

void bomber_shot_list_add(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    unsigned char count = game->shot_count;

    game->shot_list[count] = task;
    game->shot_count = count + 1;
}
