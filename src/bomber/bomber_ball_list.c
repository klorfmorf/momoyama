/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_ball_list.h"
#include "bomber/bomber.h"
#include "sys/tsk.h"

void bomber_ball_list_init(Task *task, ObjSolid *obj)
{
    tsk_chg(bomber_ball_list_idle);
}

void bomber_ball_list_idle(Task *task, ObjSolid *obj) {}

void bomber_ball_list_remove(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task **list;
    unsigned char count;
    unsigned char i;

    BOMBER_WORK(task)->hit.id = 0xFFFF;
    list = game->ball_list;
    count = game->ball_count;
    for (i = 0; list[i] != task; i++) {
    }
    count--;
    game->ball_count = count;

    while (i < count) {
        list[i] = list[i + 1];
        i++;
    }

    tsk_kill_with_children(task);
}

unsigned char bomber_ball_list_is_full(BomberGame *game)
{
    return game->ball_count >= 10;
}

void bomber_ball_list_add(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    unsigned char count = game->ball_count;

    game->ball_list[count] = task;
    game->ball_count = count + 1;
}
