/*
 * Author: unknown
 */

#include "common.h"
#include "sd_work.h"
#include "sys/bgm_tbl.h"
#include "sys/sd_sub1.h"
#include "files/bgm.h"
#include "files/se_tbl.h"
#include "files/sound.h"
#include "files/sound_room.h"

#if defined(JAPAN_0) || defined(JAPAN_1)
#include "prevent_bss_reordering.h"
#endif

void SsAllOff(void);
void SsBgmOff(void);
void sd_main_volume_down(void);
void sd_main_volume_up(void);
void SsStereo(void);
void SsMono(void);
void SsFadeOut(void);
void SsTempoUpSet(void);
void SsTempoUpClr(void);
void SsVolDownSet(void);
void SsVolDownClr(void);

#define HEAP_SIZE (SD_BANKS_SIZE + 0x35860)

// clang-format off

// <<<<< bss >>>>>
unsigned char  g_sd_main_group_bgm_id;
unsigned char  g_sd_main_group_bgm_restart;
unsigned char  g_sd_main_echo_on[2];
unsigned short g_sd_main_adjust_code;
unsigned short g_sd_main_adjust_vol;
unsigned short g_sd_main_adjust_pan;
ALPlayer       g_sd_main_pl;
ALHeap         g_sd_main_heap;
ALBankFile    *g_sd_main_banks[SD_BANK_COUNT];
unsigned char  g_sd_main_heap_buf[HEAP_SIZE];
unsigned char  g_sd_main_start_delay;
unsigned char  g_sd_main_req_lock;
unsigned short g_sd_main_tick_count;
unsigned char  g_sd_main_voice_id;
unsigned char  g_sd_main_bgm_paused;
signed char    g_sd_main_volume_step;
unsigned char  g_sd_main_volume;
unsigned char  g_sd_main_mono;
unsigned char  g_sd_main_bgm_fade_speed;
unsigned char  g_sd_main_bgm_fade_timer;
unsigned char  g_sd_main_bgm_fade_volume;
unsigned char  g_sd_main_fade_speed;
unsigned char  g_sd_main_fade_timer;
unsigned char  g_sd_main_fade_volume;
unsigned short g_sd_main_tempo_add;
unsigned char  g_sd_main_tempo_up_timer;
signed char    g_sd_main_bgm_volume_step;
unsigned char  g_sd_main_bgm_volume;
unsigned char  g_sd_main_se_fade_volumes[4];
unsigned short g_sd_main_se_fade_codes[4];
SdStartSet     g_sd_main_start_set;
unsigned char  g_sd_main_bgm_id;
unsigned char  g_sd_main_req_count;
unsigned int   g_sd_main_reqs[8];
unsigned int   g_sd_main_code;
unsigned short g_sd_main_next_bgm_id;
unsigned char  g_sd_main_load_delay[2];
unsigned char *g_sd_main_track_addrs[16];
ALVoice        g_sd_main_voices[16];
SdWork         g_sd_main_works[16];
SdWork        *g_sd_main;
unsigned char *g_sd_main_cmd;
unsigned char  g_sd_main_bgm_buf[BGM_BUFFER_SIZE];
void          *g_sd_main_fx_ref;

// clang-format on

// Included below the bss to prevent their declarations from changing its order
#include "segments.h"
#include "sys/audiomgr.h"
#include "sys/decode.h"
#include "sys/demo.h"
#include "sys/main.h"
#include "sys/sys.h"

// clang-format off
// <<<<< data >>>>>
unsigned int g_sd_main_bank_rom_starts[SD_BANK_COUNT] = {
#define SOUND_BANK(name) FILE_ROM_START(sound_##name##_ctl),
#include "files/sound_banks.h"
};

unsigned int g_sd_main_bank_rom_ends[SD_BANK_COUNT] = {
#define SOUND_BANK(name) FILE_ROM_END(sound_##name##_ctl),
#include "files/sound_banks.h"
};

unsigned char *g_sd_main_wave_rom_starts[SD_BANK_COUNT] = {
#define SOUND_BANK(name) _sound_##name##_tblSegmentRomStart,
#include "files/sound_banks.h"
};

SdData *g_sd_main_se_tables[3] = {
    g_se_tbl_1_sounds,
    g_se_tbl_2_sounds,
    g_se_tbl_3_sounds,
};

unsigned char g_sd_main_bgm_group = 0;

s32 g_sd_main_fx_params[10] = {
    1, 12000,
    0, 7160, 12000, 0, 32767, 0, 0, 0,
};

unsigned int g_sd_main_bgm_rom_starts[95] = {
#define BGM(name) FILE_ROM_START(name),
#include "bgm_files.h"
};

unsigned int g_sd_main_bgm_rom_ends[95] = {
    FILE_ROM_END(bgm_10), FILE_ROM_END(bgm_11), FILE_ROM_END(bgm_12),
    FILE_ROM_END(bgm_13), FILE_ROM_END(bgm_14), FILE_ROM_END(bgm_15),
    FILE_ROM_END(bgm_16), FILE_ROM_END(bgm_17), FILE_ROM_END(bgm_18),
    FILE_ROM_END(bgm_19), FILE_ROM_END(bgm_1a), FILE_ROM_END(bgm_1b),
    FILE_ROM_END(bgm_1c), FILE_ROM_END(bgm_1d), FILE_ROM_END(bgm_1e),
    FILE_ROM_END(bgm_1f), FILE_ROM_END(bgm_20), FILE_ROM_END(bgm_21),
    FILE_ROM_END(bgm_22), FILE_ROM_END(bgm_23), FILE_ROM_END(bgm_24),
    FILE_ROM_END(bgm_25), FILE_ROM_END(bgm_26), FILE_ROM_END(bgm_27),
    FILE_ROM_END(bgm_28), FILE_ROM_END(bgm_29), FILE_ROM_END(bgm_2a),
    FILE_ROM_END(bgm_2b), FILE_ROM_END(bgm_2c), FILE_ROM_END(bgm_2d),
    FILE_ROM_END(bgm_2e), FILE_ROM_END(bgm_2f), FILE_ROM_END(bgm_30),
    FILE_ROM_END(bgm_31), FILE_ROM_END(bgm_32), FILE_ROM_END(bgm_33),
    FILE_ROM_END(bgm_34), FILE_ROM_END(bgm_35), FILE_ROM_END(bgm_36),
    FILE_ROM_END(bgm_37), FILE_ROM_END(bgm_38), FILE_ROM_END(bgm_39),
    FILE_ROM_END(bgm_3a), FILE_ROM_END(bgm_3b), FILE_ROM_END(bgm_3c),
    FILE_ROM_END(bgm_3d), FILE_ROM_END(bgm_3e), FILE_ROM_END(bgm_3f),
    FILE_ROM_END(bgm_40), FILE_ROM_END(bgm_41), FILE_ROM_END(bgm_42),
    FILE_ROM_END(bgm_43), FILE_ROM_END(bgm_44), FILE_ROM_END(bgm_45),
    FILE_ROM_END(bgm_46), FILE_ROM_END(bgm_47), FILE_ROM_END(bgm_48),
    FILE_ROM_END(bgm_49), FILE_ROM_END(bgm_4a), FILE_ROM_END(bgm_4b),
    FILE_ROM_END(bgm_4c), FILE_ROM_END(bgm_4d), FILE_ROM_END(bgm_4e),
    FILE_ROM_END(bgm_4f), FILE_ROM_END(bgm_50), FILE_ROM_END(bgm_51),
    FILE_ROM_END(bgm_52), FILE_ROM_END(bgm_53), FILE_ROM_END(bgm_54),
    FILE_ROM_END(bgm_55), FILE_ROM_END(bgm_56), FILE_ROM_END(bgm_57),
    FILE_ROM_END(bgm_58), FILE_ROM_END(bgm_59), FILE_ROM_END(bgm_5a),
    FILE_ROM_END(bgm_5b), FILE_ROM_END(bgm_5c), FILE_ROM_END(bgm_5d),
    FILE_ROM_END(bgm_5e), FILE_ROM_END(bgm_5f), FILE_ROM_END(bgm_60),
    FILE_ROM_END(bgm_61), FILE_ROM_END(bgm_62), FILE_ROM_END(bgm_63),
    FILE_ROM_END(bgm_64), FILE_ROM_END(bgm_65), FILE_ROM_END(bgm_66),
    FILE_ROM_END(bgm_67), FILE_ROM_END(bgm_68), FILE_ROM_END(bgm_69),
    FILE_ROM_END(bgm_6a), FILE_ROM_END(bgm_6b), FILE_ROM_END(bgm_6c),
    FILE_ROM_END(bgm_6d), FILE_ROM_END(bgm_6e),
};

void (*g_sd_main_cmds[14])(void) = {
    SsAllOff,
    SsBgmOff,
    sd_main_volume_down,
    sd_main_volume_up,
    SsStereo,
    SsMono,
    SsFadeOut,
    SsFadeOut,
    SsFadeOut,
    SsFadeOut,
    SsTempoUpSet,
    SsTempoUpClr,
    SsVolDownSet,
    SsVolDownClr,
};

unsigned char g_sd_main_fade_speeds[4] = {
    1, 2, 8, 8,
};

// clang-format on

#include "sys/sd_main.h"

void SdSysInit(void)
{
    ALSynConfig config;
    amConfig am_config;
    int i;
    unsigned int j;
    unsigned int size;
    unsigned char *ptr;

    alHeapInit(&g_sd_main_heap, g_sd_main_heap_buf, HEAP_SIZE);

    for (i = 0; i < SD_BANK_COUNT; i++) {
        size = g_sd_main_bank_rom_ends[i] - g_sd_main_bank_rom_starts[i];
        g_sd_main_banks[i] = alHeapDBAlloc(0, 0, &g_sd_main_heap, 1, size);
        ptr = (unsigned char *)g_sd_main_banks[i];

        // clang-format off
        for (j = 0; j < size; j++) { *ptr++ = 0; }
        // clang-format on

        main_read_rom(g_sd_main_bank_rom_starts[i], g_sd_main_banks[i], size);
    }

    for (i = 0; i < SD_BANK_COUNT; i++) {
        alBnkfNew(g_sd_main_banks[i], g_sd_main_wave_rom_starts[i]);
    }

    config.maxVVoices = 16;
    config.maxPVoices = 16;
    config.maxUpdates = 160;
    config.dmaproc = NULL;
    config.outputRate = 0;
    config.heap = &g_sd_main_heap;
    config.fxType = AL_FX_CUSTOM;
    config.params = g_sd_main_fx_params;

    am_config.outputRate = 44100;
    am_config.framesPerField = 1;
    am_config.maxACMDSize = 4096;

    amCreateAudioMgr(&config, 12, &am_config);
    SdWorkInit(&g_sd_main_pl);
}

void SdWorkInit(ALPlayer *player)
{
    g_sd_main_start_delay = 6;
    g_sd_main_tick_count = g_sd_main_req_count = g_sd_main_bgm_paused = g_sd_main_mono =
        g_sd_main_bgm_id = 0;
    g_sd_main_volume = g_sd_main_volume_step = 0;

    player->next = NULL;
    player->handler = sd_main_handler;
    player->clientData = player;
    alSynAddPlayer(&alGlobals->drvr, player);
}

ALMicroTime sd_main_handler(void *node)
{
    if (g_sd_main_start_delay != 0) {
        if (g_sd_main_start_delay == 6) {
            sd_main_init_voices();
        }

        g_sd_main_start_delay--;
    } else {
        if (g_sd_main_next_bgm_id != 0) {
            sd_main_load_bgm();
        }
        if (g_sd_main_adjust_code != 0) {
            SdParamChangeSet();
        }
        if (g_sd_main_req_lock == 0) {
            SoundSet();
        }

        SdSeqInt();
        g_sd_main_tick_count++;

        if (g_sd_main_group_bgm_restart != 0) {
            g_sd_main_group_bgm_restart = 0;
            sd_main_play_group_bgm(1, g_sd_main_group_bgm_id, 0);
        }
    }

    return 5000;
}

void sd_main_init_voices(void)
{
    ALVoiceConfig config;
    int i;
    ALBank *bank;
    ALInstrument *instrument;
    ALSound *sound;
    ALVoice *voice;

    for (i = 0; i < 16; i++) {
        voice = &g_sd_main_voices[i];
        config.priority = 10;
        config.fxBus = 0;
        config.unityPitch = 0;

        alSynAllocVoice(&alGlobals->drvr, voice, &config);
        g_sd_main = &g_sd_main_works[i];
        g_sd_main->bank = g_sd_main->snos = 0;
        bank = g_sd_main_banks[g_sd_main->bank]->bankArray[0];
        instrument = bank->instArray[g_sd_main->snos];
        sound = instrument->soundArray[0];
        g_sd_main->wavetable = sound->wavetable;
        g_sd_main->pitch = 0.0f;
        g_sd_main->last_volume[0] = 0;
        g_sd_main->last_volume[1] = 0;
        g_sd_main->voice_on = 1;
        alSynStartVoiceParams(&alGlobals->drvr, voice, g_sd_main->wavetable, 0.0f, 0, 0x40, 0, 0);
    }

    SsAllOff();
    g_sd_main_fx_ref = alSynGetFXRef(&alGlobals->drvr, 0, 0);
}

void SdSet(unsigned short id)
{
    SdSetPosVol(id, 0, 0);
}

void SdSet2(unsigned short id)
{
    SdSetPosVol(id, 0, 0);
}

void SdSetPos(unsigned short id, unsigned char pan)
{
    SdSetPosVol(id, pan, 0);
}

void SdSetPosVol(unsigned short id, unsigned char pan, unsigned char vol)
{
    unsigned int cmd;
    int i;

    if (!id) {
        return;
    }

    g_sd_main_req_lock = 0xFF;

    if (!pan || pan >= 0x80) {
        cmd = id;
    } else {
        cmd = id + (pan << 16);
    }

    if (vol) {
        cmd |= vol << 24;
    }

    if (g_sd_main_req_count < 8) {
        if (g_sd_main_req_count != 0) {
            for (i = 0; i < g_sd_main_req_count; i++) {
                if (id == (g_sd_main_reqs[i] & 0xFFFF)) {
                    g_sd_main_req_lock = 0;
                    return;
                }
            }
        }

        g_sd_main_reqs[g_sd_main_req_count++] = cmd;
    }

    g_sd_main_req_lock = 0;
}

void sd_main_enable_echo(void)
{
    SdSetPosVol(SD_ECHO_ON, 0, 0);
}

void sd_main_disable_echo(void)
{
    SdSetPosVol(SD_ECHO_OFF, 0, 0);
}

void sd_main_set_echo(void)
{
    if (g_sd_main_code == SD_ECHO_ON) {
        g_sd_main_echo_on[0] = 1;
    } else {
        g_sd_main_echo_on[0] = 0;
    }
}

void SdParamChange(unsigned short id, unsigned short vol, unsigned char pan)
{
    if (!vol) {
        vol++;
    } else if (vol > 0x100) {
        vol = 0x100;
    }

    if (pan < 0) {
        pan = 0;
    } else if (pan > 0x7F) {
        pan = 0x7F;
    }

    g_sd_main_adjust_code = id;
    g_sd_main_adjust_vol = vol;
    g_sd_main_adjust_pan = pan << 8;
}

void SdParamChangeSet(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        g_sd_main = &g_sd_main_works[i];
        if ((g_sd_main->code & 0x7FFF) == g_sd_main_adjust_code) {
            if (g_sd_main->volume_scale != g_sd_main_adjust_vol) {
                g_sd_main->flags |= SD_VOLUME_CHANGED;
                g_sd_main->volume_scale = g_sd_main_adjust_vol;
            }

            if ((g_sd_main->pand & 0x7F00) != g_sd_main_adjust_pan) {
                g_sd_main->flags |= SD_VOLUME_CHANGED;
                g_sd_main->pand = g_sd_main_adjust_pan | 0x8000;
                alSynSetPan(&alGlobals->drvr, &g_sd_main_voices[i], g_sd_main_adjust_pan >> 8);
            }
        }
    }

    g_sd_main_adjust_code = 0;
}

void SoundSet(void)
{
    int i;
    unsigned short id;
    int run;

    i = 0;

    while (g_sd_main_req_count != 0) {
        g_sd_main_code = g_sd_main_reqs[i++];
        id = g_sd_main_code & 0xFFFF;
        g_sd_main_req_count--;
        run = 1;

        if ((g_sd_main_works[0].code & 0x7FFF) == 0x50 && demo_is_staff_roll() != 0) {
            run = 0;

            if (id == 0xC0) {
                g_sd_main_code = SD_FADE_OUT_SLOW_2;
                SsFadeOut();
            }
        }

        if (run) {
            if (id < 0x100) {
                if (id < 0x10) {
                    g_sd_main_cmds[id - 1]();
                } else if (id < 0xF0) {
                    sd_main_start_bgm();
                } else {
                    sd_main_set_echo();
                }
            } else if (id < SD_SE_FADE_OUT) {
                SeSet();
            } else {
                SsFadeOutX();
            }
        }
    }
}

void SeSet(void)
{
    unsigned short id = g_sd_main_code & 0x7FFF;
    SdData *tbl;
    unsigned char reuse;
    unsigned char voice;
    int i;

    if (id >= 0x200) {
        if (id >= SE_TBL_3_END) {
            return;
        }

        tbl = g_sd_main_se_tables[(id >> 8) - 1];
        g_sd_main_start_set.priority = tbl[id & 0xFF].priority;
        reuse = g_sd_main_start_set.priority & 0x80;
        g_sd_main_start_set.priority &= 0x1F;
        voice = tbl[id & 0xFF].voice_bank;
        g_sd_main_start_set.bank = voice & 0xF;
        voice = voice >> 4;

        if (id >= 0x35B) {
            for (i = 10; i < 16; i++) {
                if ((g_sd_main_works[i].code & 0x7FFF) >= 0x35B) {
                    if (g_sd_main_works[i].priority < g_sd_main_start_set.priority) {
                        voice = i;
                        break;
                    }

                    return;
                }
            }

            if (i == 16) {
                voice = SsChFind(1);
                if (g_sd_main_start_set.priority < g_sd_main_works[voice].priority) {
                    return;
                }
            }
        } else {
            if (voice == 0) {
                for (i = 10; i < 16; i++) {
                    if (reuse) {
                        if (g_sd_main_code == g_sd_main_works[i].code) {
                            voice = i;
                            break;
                        }
                    } else if (id == (g_sd_main_works[i].code & 0x7FFF)) {
                        voice = i;
                        break;
                    }
                }

                if (voice == 0) {
                    voice = SsChFind(1);
                }
            }

            if (g_sd_main_start_set.priority < g_sd_main_works[voice].priority) {
                return;
            }
        }

        g_sd_main_start_set.voice = voice;
        g_sd_main_start_set.tracks = 1;
        g_sd_main_start_set.addr = g_sd_main_track_addrs;
        g_sd_main_track_addrs[0] = tbl[id & 0xFF].addr;
    } else {
        SdData *multi_tbl;

        if (id >= SE_TBL_1_END) {
            return;
        }

        multi_tbl = g_sd_main_se_tables[(id >> 8) - 1];
        voice = multi_tbl[id & 0xFF].priority;
        g_sd_main_start_set.priority = voice & 0x1F;
        g_sd_main_start_set.tracks = (voice >> 5) + 1;
        voice = multi_tbl[id & 0xFF].voice_bank;
        g_sd_main_start_set.bank = voice & 0xF;
        voice = voice >> 4;

        if (g_sd_main_start_set.tracks == 2) {
            if (voice == 0) {
                for (i = 14; i > 8; i -= 2) {
                    if (id == (g_sd_main_works[i].code & 0x7FFF)) {
                        voice = i;
                        break;
                    }
                }

                if (voice == 0) {
                    voice = SsChFind(2);
                }
            }

            if (g_sd_main_start_set.priority < g_sd_main_works[voice].priority) {
                return;
            }
            if (g_sd_main_start_set.priority < g_sd_main_works[voice + 1].priority) {
                return;
            }
        }

        g_sd_main_start_set.voice = voice;
        g_sd_main_start_set.addr = (unsigned char **)multi_tbl[id & 0xFF].addr;
    }

    g_sd_main_start_set.delay = 6;
    ss_work_init();
}

void sd_main_nop(void) {}

unsigned char SsChFind(unsigned char kind)
{
    unsigned char i;
    unsigned char j;
    unsigned char best;
    unsigned char min;

    if (kind == 1) {
        best = 10;
        min = g_sd_main_works[best].priority;

        for (i = 11; i < 16; i++) {
            if (g_sd_main_works[i].priority <= min) {
                best = i;
                min = g_sd_main_works[i].priority;
            }
        }
    } else {
        best = 14;
        min = 0xFF;

        for (i = 14; i >= 10; i -= 2) {
            j = i;

            if (g_sd_main_works[i].priority < g_sd_main_works[i + 1].priority) {
                j++;
            }

            if (g_sd_main_works[j].priority <= min) {
                best = i;
                min = g_sd_main_works[j].priority;
            }
        }
    }

    return best;
}

void sd_main_start_bgm(void)
{
    unsigned short id;
    unsigned char group;

    id = g_sd_main_code & 0x7FFF;
    if ((group = g_bgm_tbl_entries[id - 0x10].group) == 0 || group != g_sd_main_bgm_group) {
        if (g_sd_main_fade_volume != 0) {
            SsAllOff();
        } else {
            SsBgmOff();
        }
    }

    if (id < 0xC0) {
        if (id < 0x6F) {
            if (g_bgm_tbl_entries[id - 0x10].group != 0) {
                if (g_bgm_tbl_entries[id - 0x10].group != g_sd_main_bgm_group) {
                    g_sd_main_next_bgm_id = id;
                    g_sd_main_load_delay[0] = 4;
                } else {
                    sd_main_play_group_bgm(0, id, 5);
                }
            } else {
                if (id != g_sd_main_bgm_id) {
                    g_sd_main_next_bgm_id = id;
                    g_sd_main_load_delay[0] = 4;
                } else {
                    sd_main_play_bgm(id, 6);
                }
            }
        }
    } else if (id < 0xC1) {
        id -= 0xC0;
        g_sd_main_start_set.tracks = g_bgm_tbl_staff_roll[id].tracks;
        g_sd_main_start_set.bank = g_bgm_tbl_staff_roll[id].bank;
        g_sd_main_start_set.addr = g_bgm_tbl_staff_roll[id].addr;
        g_sd_main_start_set.voice = 0;
        g_sd_main_start_set.priority = 30;
        g_sd_main_start_set.delay = 6;
        ss_work_init();
    }
}

void sd_main_load_bgm(void)
{
    unsigned short index;

    g_sd_main_load_delay[0]--;

    if (g_sd_main_load_delay[0] == 0) {
        if (g_rom_busy != 0) {
            g_sd_main_load_delay[0] = 1;
            return;
        }

        index = g_sd_main_next_bgm_id - 0x10;
        g_sd_main_bgm_id = g_sd_main_next_bgm_id;

        g_sd_main_bgm_group = g_bgm_tbl_entries[index].group;
        if (g_sd_main_bgm_group != 0) {
            sd_main_load_bgm_group();
        } else {
            decode(g_sd_main_bgm_rom_starts[index], g_sd_main_bgm_buf,
                   g_sd_main_bgm_rom_ends[index] - g_sd_main_bgm_rom_starts[index]);
            sd_main_play_bgm(g_sd_main_next_bgm_id, 5);
            g_sd_main_next_bgm_id = 0;
        }
    }
}

void sd_main_play_bgm(unsigned short id, unsigned char delay)
{
    SdEntry *entry;
    unsigned short *offsets;
    int i;

    entry = &g_bgm_tbl_entries[(unsigned short)((unsigned int)id - 0x10)];
    g_sd_main_start_set.tracks = entry->tracks;
    g_sd_main_start_set.bank = entry->bank;
    g_sd_main_start_set.addr = g_sd_main_track_addrs;
    offsets = (unsigned short *)g_sd_main_bgm_buf;

    for (i = 0; i < g_sd_main_start_set.tracks; i++) {
        g_sd_main_track_addrs[i] = (unsigned char *)((unsigned int)g_sd_main_bgm_buf + offsets[i]);
    }

    g_sd_main_code = id;
    g_sd_main_start_set.voice = 0;
    g_sd_main_start_set.priority = 30;
    g_sd_main_start_set.delay = delay;
    ss_work_init();
}

void sd_main_load_bgm_group(void)
{
    int i;
    unsigned char *dest;
    unsigned short index;
    int group;
    int size;

    group = g_sd_main_bgm_group - 1;
    dest = g_sd_main_bgm_buf;

    for (i = 0; i < g_bgm_tbl_group_counts[group]; i++) {
        index = g_bgm_tbl_groups[group][i] - 0x10;
        size = g_sd_main_bgm_rom_ends[index] - g_sd_main_bgm_rom_starts[index];
        decode(g_sd_main_bgm_rom_starts[index], dest, size);
        dest += BGM_SLOT_SIZE;
    }

    sd_main_play_group_bgm(0, g_sd_main_next_bgm_id, 5);
    g_sd_main_next_bgm_id = 0;
}

void sd_main_play_group_bgm(unsigned char force, unsigned short id, unsigned char delay)
{
    unsigned char *file;
    SdEntry *entry;
    int i;

    g_sd_main_group_bgm_id = id;

    if (force == 0 && g_sd_main_works[0].code != 0) {
        return;
    }

    entry = &g_bgm_tbl_entries[(unsigned short)((unsigned int)id - 0x10)];
    g_sd_main_start_set.tracks = entry->tracks;
    g_sd_main_start_set.bank = entry->bank;
    g_sd_main_start_set.addr = g_sd_main_track_addrs;
    file = &g_sd_main_bgm_buf[entry->slot * BGM_SLOT_SIZE];

    for (i = 0; i < g_sd_main_start_set.tracks; i++) {
        g_sd_main_track_addrs[i] = file + ((unsigned short *)file)[i];
    }

    g_sd_main_code = id;
    g_sd_main_start_set.voice = 0;
    g_sd_main_start_set.priority = 30;
    g_sd_main_start_set.delay = delay;
    ss_work_init();
}

void ss_work_init(void)
{
    SdWork *voice;
    int i;
    unsigned char **scripts;

    scripts = g_sd_main_start_set.addr;

    for (i = 0; i < g_sd_main_start_set.tracks; i++) {
        voice = &g_sd_main_works[g_sd_main_start_set.voice + i];

        if ((g_sd_main_code & 0x7FFF) >= 0x100) {
            if (g_sd_main_echo_on[0] != 0) {
                voice->fx_mix = 10;
                alSynSetFXMix(&alGlobals->drvr, &g_sd_main_voices[g_sd_main_start_set.voice + i],
                              10);
            } else if (voice->fx_mix != 0) {
                voice->fx_mix = 0;
                alSynSetFXMix(&alGlobals->drvr, &g_sd_main_voices[g_sd_main_start_set.voice + i],
                              0);
            }

            if (voice->voice_on != 0) {
                alSynSetVol(&alGlobals->drvr, &g_sd_main_voices[g_sd_main_start_set.voice + i], 0,
                            5000);
                voice->stop_count = 2;
            }
        }

        voice->delay = g_sd_main_start_set.delay;
        voice->code = g_sd_main_code;
        voice->priority = g_sd_main_start_set.priority;
        voice->bank = g_sd_main_start_set.bank;
        voice->mpointer = scripts[i];
        voice->tmp = 0x8000;
        voice->tmpd = 0x80;
        voice->ngc = voice->ngg = 1;
        voice->ptps = voice->tund = 0;
        voice->lp1_freq = voice->lp2_freq = 0;
        voice->lp1_vol = voice->lp2_vol = 0;
        voice->swpc = voice->swss = 0;
        voice->rdms = voice->rand_offset = 0;
        voice->vibdm = voice->vibcs = 0;
        voice->tmpc = 0;
        voice->pvoc = 0;
        voice->panc = 0;
        voice->pand = 0;
        voice->mute = 0;
        voice->volume_scale = 0;
    }

    for (i = 0; i < 4; i++) {
        if ((g_sd_main_code & 0x7FFF) == g_sd_main_se_fade_codes[i]) {
            g_sd_main_se_fade_codes[i] = 0;
            g_sd_main_se_fade_volumes[i] = 0;
        }
    }
}

void SsAllOff(void)
{
    int i;
    int j;

    g_sd_main_fade_volume = 0;

    for (i = 0; i < 16; i++) {
        g_sd_main_works[i].code = 0x10;
    }

    SsBgmOff();

    for (i = 0; i < 4; i++) {
        g_sd_main_se_fade_codes[i] = 0;
    }

    j = 0;
    while (j < 4) {
        g_sd_main_se_fade_volumes[j++] = 0;
    }

    g_sd_main_echo_on[0] = 0;
    g_sd_main_adjust_code = 0;
}

void SsBgmOff(void)
{
    int i;
    unsigned int id;

    g_sd_main_group_bgm_restart = 0;
    g_sd_main_next_bgm_id = 0;
    g_sd_main_load_delay[0] = 0;
    g_sd_main_bgm_fade_volume = g_sd_main_tempo_up_timer = g_sd_main_tempo_add = 0;
    g_sd_main_bgm_volume_step = g_sd_main_bgm_volume = 0;

    for (i = 0; i < 16; i++) {
        id = g_sd_main_works[i].code & 0x7FFF;
        if (id >= 0x10 && id < 0x100) {
            SsChOff(i);
        }
    }
}

void SsChOff(int voice_id)
{
    g_sd_main = &g_sd_main_works[voice_id];
    g_sd_main->code = 0;
    g_sd_main->priority = 0;

    if (g_sd_main->voice_on != 0) {
        g_sd_main->stop_count = 2;
        alSynSetVol(&alGlobals->drvr, &g_sd_main_voices[voice_id], 0, 0x1388);
    }
}

void sd_main_volume_down(void)
{
    if (g_sd_main_volume != 0xA0) {
        g_sd_main_volume_step = -1;
    }
}

void sd_main_volume_up(void)
{
    if (g_sd_main_volume != 0) {
        g_sd_main_volume_step = 1;
    }
}

void SsStereo(void)
{
    int i;
    SdWork *p;
    SdWork *q;

    if (g_sd_main_mono != 0) {
        g_sd_main_mono = 0;

        for (i = 0, p = g_sd_main_works; i < 16; i++, p++) {
            q = g_sd_main = p;

            if (p->code != 0) {
                q->flags |= SD_VOLUME_CHANGED;
                alSynSetPan(&alGlobals->drvr, &g_sd_main_voices[i], (g_sd_main->pand >> 8) & 0x7F);
            }
        }
    }
}

void SsMono(void)
{
    int i;

    if (g_sd_main_mono == 0) {
        g_sd_main_mono = 1;

        for (i = 0; i < 16; i++) {
            g_sd_main = &g_sd_main_works[i];
            if (g_sd_main->code != 0) {
                g_sd_main->flags |= SD_VOLUME_CHANGED;
                alSynSetPan(&alGlobals->drvr, &g_sd_main_voices[i], 0x40);
            }
        }
    }
}

void SsFadeOut(void)
{
    if (g_sd_main_code != SD_FADE_OUT_SLOW_2) {
        if (g_sd_main_bgm_fade_volume == 0) {
            g_sd_main_bgm_fade_volume = 0xFF;
        }

        g_sd_main_bgm_fade_timer = g_sd_main_bgm_fade_speed =
            g_sd_main_fade_speeds[g_sd_main_code - SD_FADE_OUT_FAST];
        return;
    }

    if (g_sd_main_fade_volume == 0) {
        g_sd_main_fade_volume = 0xFF;
    }

    g_sd_main_fade_timer = g_sd_main_fade_speed =
        g_sd_main_fade_speeds[g_sd_main_code - SD_FADE_OUT_FAST];
}

void SsTempoUpSet(void)
{
    if (g_sd_main_tempo_add < 0x100) {
        g_sd_main_tempo_up_timer = 0xC;
    }
}

void SsTempoUpClr(void)
{
    g_sd_main_tempo_up_timer = g_sd_main_tempo_add = 0;
}

void SsVolDownSet(void)
{
    if (g_sd_main_bgm_volume == 0) {
        g_sd_main_bgm_volume_step = -1;
    }
}

void SsVolDownClr(void)
{
    if (g_sd_main_bgm_volume != 0) {
        g_sd_main_bgm_volume_step = 1;
    }
}

void SsFadeOutX(void)
{
    unsigned short *p = g_sd_main_se_fade_codes;
    int i;

    g_sd_main_code &= 0x7FFF;

    for (i = 0; i < 4; i++) {
        if (g_sd_main_code == p[i]) {
            return;
        }
    }

    for (i = 0; 1;) {
        if (p[i] == 0) {
            p[i] = g_sd_main_code;
            g_sd_main_se_fade_volumes[i] = 0xFF;
            return;
        }

        i++;
        if (i >= 4) {
            break;
        }
    }
}

void FoxClear(unsigned short index)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (g_sd_main_se_fade_codes[index] == g_sd_main_works[i].code) {
            SsChOff(i);
        }
    }

    g_sd_main_se_fade_codes[index] = g_sd_main_se_fade_volumes[index] = 0;
}
