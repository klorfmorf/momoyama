#ifndef SYS_SD_MAIN_H
#define SYS_SD_MAIN_H

#include "common.h"
#include "sd_work.h"
#include "files/sound.h"

#define SD_ALL_OFF         1
#define SD_BGM_OFF         2
#define SD_VOLUME_DOWN     3
#define SD_VOLUME_UP       4
#define SD_STEREO          5
#define SD_MONO            6
#define SD_FADE_OUT_FAST   7
#define SD_FADE_OUT        8
#define SD_FADE_OUT_SLOW   9
#define SD_FADE_OUT_SLOW_2 10
#define SD_TEMPO_UP        11
#define SD_TEMPO_NORMAL    12
#define SD_BGM_VOLUME_DOWN 13
#define SD_BGM_VOLUME_UP   14
#define SD_ECHO_ON         0xF0
#define SD_ECHO_OFF        0xF1

#define SD_SE_FADE_OUT     0x8000

void SdSysInit(void);
void SdWorkInit(ALPlayer *player);
ALMicroTime sd_main_handler(void *node);
void sd_main_init_voices(void);
void SdSet(unsigned short id);
void SdSet2(unsigned short id);
void SdSetPos(unsigned short id, unsigned char pan);
void SdSetPosVol(unsigned short id, unsigned char pan, unsigned char vol);
void sd_main_enable_echo(void);
void sd_main_disable_echo(void);
void sd_main_set_echo(void);
void SdParamChange(unsigned short id, unsigned short vol, unsigned char pan);
void SdParamChangeSet(void);
void SoundSet(void);
void SeSet(void);
void sd_main_nop(void);
unsigned char SsChFind(unsigned char kind);
void sd_main_start_bgm(void);
void sd_main_load_bgm(void);
void sd_main_play_bgm(unsigned short id, unsigned char delay);
void sd_main_load_bgm_group(void);
void sd_main_play_group_bgm(unsigned char force, unsigned short id, unsigned char delay);
void ss_work_init(void);
void SsAllOff(void);
void SsBgmOff(void);
void SsChOff(int voice_id);
void sd_main_volume_down(void);
void sd_main_volume_up(void);
void SsStereo(void);
void SsMono(void);
void SsFadeOut(void);
void SsTempoUpSet(void);
void SsTempoUpClr(void);
void SsVolDownSet(void);
void SsVolDownClr(void);
void SsFadeOutX(void);
void FoxClear(unsigned short index);

extern s32 g_sd_main_fx_params[10];
extern unsigned char g_sd_main_group_bgm_id;
extern unsigned char g_sd_main_group_bgm_restart;
extern unsigned char g_sd_main_echo_on[2];
extern ALBankFile *g_sd_main_banks[SD_BANK_COUNT];
extern unsigned short g_sd_main_tick_count;
extern unsigned char g_sd_main_voice_id;
extern unsigned char g_sd_main_bgm_paused;
extern signed char g_sd_main_volume_step;
extern unsigned char g_sd_main_volume;
extern unsigned char g_sd_main_mono;
extern unsigned char g_sd_main_bgm_fade_speed;
extern unsigned char g_sd_main_bgm_fade_timer;
extern unsigned char g_sd_main_bgm_fade_volume;
extern unsigned char g_sd_main_fade_speed;
extern unsigned char g_sd_main_fade_timer;
extern unsigned char g_sd_main_fade_volume;
extern unsigned short g_sd_main_tempo_add;
extern unsigned char g_sd_main_tempo_up_timer;
extern signed char g_sd_main_bgm_volume_step;
extern unsigned char g_sd_main_bgm_volume;
extern unsigned char g_sd_main_se_fade_volumes[4];
extern unsigned short g_sd_main_se_fade_codes[4];
extern ALVoice g_sd_main_voices[16];
extern SdWork g_sd_main_works[16];
extern SdWork *g_sd_main;
extern unsigned char *g_sd_main_cmd;
extern void *g_sd_main_fx_ref;

#endif  // SYS_SD_MAIN_H
