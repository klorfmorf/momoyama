#ifndef SYS_WARP_H
#define SYS_WARP_H

#include "common.h"

void warp_to_next_boss3d_op(void);
void warp_options_to_erase(void);
void warp_erase_to_options(void);
void warp_options_to_title(void);
void warp_to_options(void);
void warp_to_first_boss3d_op(void);
void warp_to_goe_training(void);
void warp_to_sas_training(void);
int warp_try_to_world_map(void);
void warp_to_world_map(void);
void warp_to_entry_point(unsigned char index);
void warp_to_ending(void);
void warp_to_boss3d_1(void);
void warp_to_konami_logo(void);
void warp_to_geton(unsigned char index);
void warp_to_bomber(unsigned char index);
void warp_retry_or_game_over(void);
void warp_after_boss(void);
int warp_is_same_stage(void);

#endif  // SYS_WARP_H
