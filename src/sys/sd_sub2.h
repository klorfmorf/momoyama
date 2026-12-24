#ifndef SYS_SD_SUB2_H
#define SYS_SD_SUB2_H

#include "common.h"

typedef struct InstParam {
    /* 0x00 */ signed char transpose;
    /* 0x01 */ signed char detune;
    /* 0x02 */ unsigned char attack;
    /* 0x03 */ unsigned char decay;
    /* 0x04 */ unsigned char sustain;
    /* 0x05 */ unsigned char release;
    /* 0x06 */ unsigned char pan;
} InstParam;  // size = 0x7

typedef struct DrumInstParam {
    /* 0x00 */ unsigned char id;
    /* 0x01 */ InstParam param;
} DrumInstParam;  // size = 0x8

void tps_set(void);
void tpm_set(void);
void tempo_ch(void);
void sno_set(void);
void tone_set(signed char *params);
void drum_set(void);
void svl_set(void);
void svp_set(void);
void vol_set(void);
void vom_set(void);
void vol_compute(void);
void ads_set(void);
void srs_set(void);
void rrs_set(void);
void echo_param_set(void);
void pan_set(void);
void pan_set2(void);
void pam_set(void);
void pan_generate(void);
void trn_set(void);
void dts_set(void);
void vib_set(void);
void sd_sub2_start_vibrato(void);
void sd_sub2_update_vibrato(void);
void vib_compute(void);
void vch_set(void);
void rdm_set(void);
void random(void);
void swp_set(void);
void swpadset(void);
void bendch(void);
void sd_sub2_update_sweep(void);
void sd_sub2_update_sweep_between_ticks(void);
void sws_set(void);
void note_compute(void);
void por_set(void);
void por_compute(void);
void l1s_set(void);
void l1e_set(void);
void l2s_set(void);
void l2e_set(void);
void l3s_set(void);
void l3e_set(void);
void kks_set(void);
void kke_set(void);
void eto_set(void);
void bank_set(void);
void use_set(void);
void kyu_set(void);
void tie_set(void);
void end_set(void);

#endif  // SYS_SD_SUB2_H
