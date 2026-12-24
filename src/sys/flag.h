#ifndef SYS_FLAG_H
#define SYS_FLAG_H

#include "common.h"

void flag_set_temp(int index);
void flag_clear_temp(int index);
unsigned char flag_test_temp(int index);
void flag_clear_all_temp(void);
void flag_set_temp_2(int index);
void flag_clear_temp_2(int index);
unsigned char flag_test_temp_2(int index);
void flag_clear_all_temp_2(void);
void flag_set(int index);
void flag_clear(int index);
unsigned char flag_test(int index);
void flag_clear_all(void);

#endif  // SYS_FLAG_H
