#ifndef DIARY_PAK_CHECK_H
#define DIARY_PAK_CHECK_H

#include "common.h"
#include "task.h"
#include "sys/yamamoto.h"

#define PAK_CHECK_START         0
#define PAK_CHECK_NO_CONTROLLER 1
#if defined(JAPAN_0) || defined(JAPAN_1)
#define PAK_CHECK_MENU      1
#define PAK_CHECK_POWER_OFF 2
#define PAK_CHECK_FAILED    3
#else
#define PAK_CHECK_MENU      2
#define PAK_CHECK_POWER_OFF 3
#define PAK_CHECK_FAILED    4
#endif

int pak_is_alive(void);

#endif  // DIARY_PAK_CHECK_H
