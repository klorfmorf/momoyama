#ifndef SYS_SD_SUB1_H
#define SYS_SD_SUB1_H

#include "common.h"

void SdSeqInt(void);
void sound_sub(void);
void data_read(void);
void keych(void);
void sd_sub1_update_fade(void);
void note_cntl(void);
void freq_set(void);
void volxset(void);
void sd_sub1_env_atk(void);
void sd_sub1_env_decay(void);
void sd_sub1_env_sustain(void);
void keyoff(void);
void key_cut_off(void);
void sd_sub1_update_env(void);

#endif  // SYS_SD_SUB1_H
