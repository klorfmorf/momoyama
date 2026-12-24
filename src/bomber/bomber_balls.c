/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_balls.h"
#include "bomber/bomber.h"
#include "sys/tsk.h"

void bomber_balls_init(Task *task, ObjSolid *obj)
{
    tsk_chg(bomber_balls_idle);
}

void bomber_balls_idle(Task *task, ObjSolid *obj) {}

void bomber_balls_remove(Task *task)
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

unsigned char bomber_balls_is_full(BomberGame *game)
{
    return game->ball_count >= 10;
}

void bomber_balls_add(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    unsigned char count = game->ball_count;

    game->ball_list[count] = task;
    game->ball_count = count + 1;
}
