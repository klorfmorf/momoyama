#ifndef SD_WORK_H
#define SD_WORK_H

#include "common.h"

#define SD_VOLUME_CHANGED 0x1
#define SD_PITCH_CHANGED  0x2
#define SD_DRUM           0x4

#define SD_ENV_ATTACK     0
#define SD_ENV_DECAY      1
#define SD_ENV_SUSTAIN    2
#define SD_ENV_RELEASE    3

typedef struct SdStartSet {
    /* 0x00 */ unsigned char tracks;
    /* 0x01 */ unsigned char voice;
    /* 0x02 */ unsigned char priority;
    /* 0x03 */ unsigned char bank;
    /* 0x04 */ unsigned char delay;
    /* 0x05 */ unsigned char pad_05[3];
    /* 0x08 */ unsigned char **addr;
} SdStartSet;  // size = 0xC

typedef struct SdEntry {
    /* 0x00 */ unsigned char tracks;
    /* 0x01 */ unsigned char bank;
    /* 0x02 */ unsigned char group;
    /* 0x03 */ unsigned char slot;
} SdEntry;  // size = 0x4

typedef struct SdScripts {
    /* 0x00 */ unsigned char tracks;
    /* 0x01 */ unsigned char bank;
    /* 0x02 */ unsigned char pad_02[2];
    /* 0x04 */ unsigned char **addr;
} SdScripts;  // size = 0x8

typedef struct SdData {
    /* 0x00 */ unsigned char priority;
    /* 0x01 */ unsigned char voice_bank;
    /* 0x02 */ unsigned char pad_02[2];
    /* 0x04 */ unsigned char *addr;
} SdData;  // size = 0x8

typedef struct SdWork {
    /* 0x00 */ unsigned int code;

    /* 0x04 */ unsigned char priority;
    /* 0x05 */ unsigned char delay;
    /* 0x06 */ unsigned char flags;
    /* 0x07 */ unsigned char pad_07;
    /* 0x08 */ unsigned char *mpointer;
    /* 0x0C */ unsigned char bank;
    /* 0x0D */ unsigned char snos;
    /* 0x0E */ unsigned char voice_on;
    /* 0x0F */ unsigned char stop_count;
    /* 0x10 */ unsigned char fx_mix;
    /* 0x11 */ unsigned char pad_11[3];
    /* 0x14 */ ALWaveTable *wavetable;

    /* 0x18 */ unsigned short tmp;
    /* 0x1A */ unsigned short tmpd;
    /* 0x1C */ unsigned char tmpm;
    /* 0x1D */ unsigned char tmpc;
    /* 0x1E */ short tmpad;

    /* 0x20 */ unsigned char ngs;
    /* 0x21 */ unsigned char ngc;
    /* 0x22 */ unsigned char ngg;
    /* 0x23 */ unsigned char last_gate;
    /* 0x24 */ unsigned char ngo;
    /* 0x25 */ unsigned char note;
    /* 0x26 */ unsigned char pad_26[2];

    /* 0x28 */ int swpd;
    /* 0x2C */ short inst_tune;
    /* 0x2E */ short ptps;
    /* 0x30 */ short tund;
    /* 0x32 */ short lp1_freq;
    /* 0x34 */ short lp2_freq;
    /* 0x36 */ short vibrato_offset;
    /* 0x38 */ unsigned short rand_offset;

    /* 0x3A */ unsigned short pvod;
    /* 0x3C */ unsigned char unk_3c[4];
    /* 0x40 */ short lp1_vol;
    /* 0x42 */ short lp2_vol;
    /* 0x44 */ short pvoad;
    /* 0x46 */ unsigned char pvom;
    /* 0x47 */ unsigned char pvoc;
    /* 0x48 */ unsigned char vol;

    /* 0x49 */ unsigned char env_step;
    /* 0x4A */ unsigned short env_volume;
    /* 0x4C */ unsigned short env_time;
    /* 0x4E */ unsigned short atk_time;
    /* 0x50 */ unsigned short decay_time;
    /* 0x52 */ unsigned short sustain_time;
    /* 0x54 */ unsigned short decay_step;
    /* 0x56 */ unsigned short release_time;

    /* 0x58 */ unsigned short pand;
    /* 0x5A */ unsigned char panm;
    /* 0x5B */ unsigned char panc;
    /* 0x5C */ short panad;

    /* 0x5E */ unsigned char lp1_cnt;
    /* 0x5F */ unsigned char pad_5f;
    /* 0x60 */ unsigned char *lp1_addr;
    /* 0x64 */ unsigned char lp2_cnt;
    /* 0x65 */ unsigned char pad_65[3];
    /* 0x68 */ unsigned char *lp2_addr;
    /* 0x6C */ unsigned char *lp3_addr;
    /* 0x70 */ unsigned char kakfg;
    /* 0x71 */ unsigned char pad_71[3];
    /* 0x74 */ unsigned char *kak1ptr;
    /* 0x78 */ unsigned char *kak2ptr;

    /* 0x7C */ unsigned char swphc;
    /* 0x7D */ unsigned char swpc;
    /* 0x7E */ unsigned char pad_7e[2];
    /* 0x80 */ int swpm;
    /* 0x84 */ int swpad;
    /* 0x88 */ unsigned char swshc;
    /* 0x89 */ unsigned char swsc;
    /* 0x8A */ short swss;
    /* 0x8C */ unsigned char swsk;

    /* 0x8D */ unsigned char rdmo;
    /* 0x8E */ unsigned short rdmd;
    /* 0x90 */ unsigned short rdmc;
    /* 0x92 */ unsigned char rdms;

    /* 0x93 */ unsigned char vibhs;
    /* 0x94 */ unsigned char vibhc;
    /* 0x95 */ unsigned char vibcad;
    /* 0x96 */ unsigned short vib_tmp_cnt;
    /* 0x98 */ unsigned char vib_tbl_cnt;
    /* 0x99 */ unsigned char vib_tc_ofst;
    /* 0x9A */ unsigned short vibdm;
    /* 0x9C */ unsigned short vibd;
    /* 0x9E */ unsigned char vibcs;
    /* 0x9F */ unsigned char vibcc;
    /* 0xA0 */ unsigned short vibad;
    /* 0xA2 */ short pad_a2;

    /* 0xA4 */ float pitch;
    /* 0xA8 */ unsigned short last_volume[2];
    /* 0xAC */ unsigned char mute;
    /* 0xAD */ unsigned char pad_ad;
    /* 0xAE */ unsigned short volume_scale;
} SdWork;  // size = 0xB0

#endif  // SD_WORK_H
