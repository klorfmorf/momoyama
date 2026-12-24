/*
 * Author: unknown
 */

#include "sys/sd_sub2.h"
#include "sd_work.h"
#include "sys/sd_main.h"
#include "sys/sd_sub1.h"
#include "data/files/sound.h"

// clang-format off

// <<<<< data >>>>>
static unsigned short env_times[128] = {
    0x0000, 0x0001, 0x0002, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000A,
    0x000B, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F, 0x0010, 0x0011, 0x0012, 0x0013, 0x0014, 0x0015,
    0x0016, 0x0018, 0x001A, 0x001C, 0x001E, 0x001F, 0x0020, 0x0022, 0x0024, 0x0026, 0x0028, 0x002A,
    0x002C, 0x002E, 0x0032, 0x0036, 0x003A, 0x003E, 0x0042, 0x0046, 0x004A, 0x004D, 0x0050, 0x0054,
    0x0058, 0x005E, 0x0066, 0x006E, 0x0076, 0x007C, 0x0084, 0x008C, 0x0094, 0x009A, 0x00A0, 0x00A8,
    0x00B0, 0x00C0, 0x00D0, 0x00E0, 0x00F0, 0x00FE, 0x010C, 0x011C, 0x012C, 0x013A, 0x0148, 0x0158,
    0x0168, 0x0186, 0x01A4, 0x01C2, 0x01E0, 0x01F8, 0x0210, 0x022A, 0x0244, 0x0262, 0x0280, 0x029E,
    0x02BC, 0x02F8, 0x0334, 0x0370, 0x03AC, 0x03E8, 0x0424, 0x0460, 0x049C, 0x04D8, 0x0514, 0x0550,
    0x058C, 0x05F0, 0x0668, 0x06E0, 0x0758, 0x07D0, 0x0848, 0x08D4, 0x0960, 0x09C4, 0x0A28, 0x0A8C,
    0x0AF0, 0x0BE0, 0x0CD0, 0x0DD4, 0x0ED8, 0x0FC8, 0x10B8, 0x11BC, 0x12C0, 0x13B0, 0x14A0, 0x15A4,
    0x16A8, 0x1838, 0x19C8, 0x1B58, 0x1DB0, 0x2008, 0x2260, 0x2580,
};

static unsigned char vibrato_wave[32] = {
    0x00, 0x20, 0x38, 0x50, 0x68, 0x80, 0x90, 0xA0, 0xB0, 0xC0, 0xD0, 0xE0, 0xE8, 0xF0, 0xF8, 0xFC,
    0xFF, 0xFC, 0xF8, 0xF0, 0xE8, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x68, 0x50, 0x38, 0x20,
};

static unsigned char rand_table[128] = {
    0x9F, 0x3C, 0xB2, 0x52, 0xAF, 0x45, 0xC7, 0x89, 0x10, 0x7F, 0xE0, 0x9D, 0xDC, 0x1F, 0x61, 0x16,
    0x39, 0xC9, 0x9C, 0xEB, 0x57, 0x08, 0x66, 0xF8, 0x5A, 0x24, 0xBF, 0x0E, 0x3E, 0x15, 0x4B, 0xDB,
    0xAB, 0xF5, 0x31, 0x0C, 0x43, 0x02, 0x55, 0xDE, 0x41, 0xDA, 0xBD, 0xAE, 0x19, 0xB0, 0x48, 0x57,
    0xBA, 0xA3, 0x36, 0x0B, 0xF9, 0xDF, 0x17, 0xA8, 0x04, 0x0C, 0xE0, 0x91, 0x18, 0x5D, 0xDD, 0xD3,
    0x28, 0x8A, 0xF2, 0x11, 0x59, 0x6F, 0x06, 0x0A, 0x34, 0x2A, 0x79, 0xAC, 0x5E, 0xA7, 0x83, 0xC6,
    0x39, 0xC1, 0xB4, 0x3A, 0x3F, 0xFE, 0x4F, 0xEF, 0x1F, 0x00, 0x30, 0x99, 0x4C, 0x28, 0x83, 0xED,
    0x8A, 0x2F, 0x2C, 0x66, 0x3F, 0xD6, 0x6C, 0xB7, 0x49, 0x22, 0xBC, 0x65, 0xFA, 0xCF, 0x02, 0xB1,
    0x46, 0xF0, 0x9A, 0xD7, 0xE2, 0x0F, 0x11, 0xC5, 0x74, 0xF6, 0x7A, 0x2C, 0x8F, 0xFB, 0x19, 0x6A,
};

#include "data/files/sd_sub2_insts.inc"

static InstParam inst_default = { 0, 0, 127, 0, 0, 31, 64 };

static DrumInstParam drums[] = {
#include "data/files/sd_sub2_drums.inc"
};

// clang-format on

void tps_set(void)
{
    g_sd->tmp = *g_sd_cmd++ << 8;
    g_sd->tmpc = 0;
}

void tpm_set(void)
{
    int diff;

    g_sd->tmpc = *g_sd_cmd;
    g_sd_cmd++;
    g_sd->tmpm = *g_sd_cmd;
    g_sd_cmd++;
    diff = (unsigned short)(g_sd->tmpm << 8) - g_sd->tmp;
    g_sd->tmpad = diff / g_sd->tmpc;
}

void tempo_ch(void)
{
    int v;

    g_sd->tmpc--;
    if (g_sd->tmpc != 0) {
        v = g_sd->tmp;
        v += g_sd->tmpad;

        if (v < 0x100) {
            v = 0x100;
        } else if (v > 0xFF00) {
            v = 0xFF00;
        }

        g_sd->tmp = v;
        return;
    }

    g_sd->tmp = g_sd->tmpm << 8;
}

void sno_set(void)
{
    unsigned int pan;
    InstParam *params;

    pan = g_sd->code & 0x7F0000;
    if (pan != 0) {
        pan >>= 8;

        if (pan > 0x7F00) {
            pan = 0x7F00;
        }

        g_sd->panc = 0;
        g_sd->pand = pan | 0x8000;
        pan_set2();
    }

    g_sd->snos = *g_sd_cmd;
    g_sd_cmd++;

    if (g_sd->bank < SD_PARAM_BANK_COUNT) {
        params = insts[g_sd->bank];
        params += g_sd->snos;
    } else {
        params = &inst_default;
    }

    tone_set((signed char *)params);
}

void tone_set(signed char *params)
{
    ALBank *bank;
    ALInstrument *in;
    ALSound *snd;
    unsigned char byte;

    bank = g_sd_banks[g_sd->bank]->bankArray[0];
    in = bank->instArray[g_sd->snos];
    snd = in->soundArray[0];
    g_sd->wavetable = snd->wavetable;
    g_sd->inst_tune = *params++ << 8;
    g_sd->inst_tune += *params++ << 2;
    g_sd->atk_time = env_times[127 - *params++];

    byte = *params++;
    g_sd->decay_time = env_times[61 - ((byte & 0xF0) >> 2)];
    g_sd->decay_step = (byte & 0xF) << 2;

    byte = *params++;
    if (byte == 0) {
        g_sd->sustain_time = 0;
    } else {
        g_sd->sustain_time = env_times[127 - byte] + 1;
    }

    g_sd->release_time = env_times[125 - *params * 4];
    params++;

    if (g_sd->pand < 0x8000) {
        g_sd->pand = *params << 8;
        g_sd->panc = 0;
    }

    pan_set2();
}

void drum_set(void)
{
    signed char *d;

    d = (signed char *)&drums[g_sd->note - 72];
    g_sd->snos = *d++;
    tone_set(d);
}

void svl_set(void)
{
    vol_set();
    sno_set();
}

void svp_set(void)
{
    vol_set();
    sno_set();
    pan_set();
}

void vol_set(void)
{
    unsigned char v;

    v = *g_sd_cmd++;

    if (g_sd->code >> 24) {
        g_sd->pvod = v * (g_sd->code / 0x1000000);
    } else {
        g_sd->pvod = v << 8;
    }

    g_sd->pvoc = 0;
}

void vom_set(void)
{
    int diff;

    g_sd->pvoc = *g_sd_cmd;
    g_sd_cmd++;
    g_sd->pvom = *g_sd_cmd;
    g_sd_cmd++;
    diff = (unsigned short)(g_sd->pvom << 8) - g_sd->pvod;
    g_sd->pvoad = diff / g_sd->pvoc;
}

void vol_compute(void)
{
    int v;

    g_sd->flags |= SD_VOLUME_CHANGED;
    g_sd->pvoc--;
    if (g_sd->pvoc != 0) {
        v = g_sd->pvod;
        v += g_sd->pvoad;

        if (v < 0) {
            v = 0;
        } else if (v > 0xFF00) {
            v = 0xFF00;
        }

        g_sd->pvod = v;
        return;
    }

    g_sd->pvod = g_sd->pvom << 8;
}

void ads_set(void)
{
    unsigned char v;

    g_sd->atk_time = env_times[0x7F - *g_sd_cmd];
    g_sd_cmd++;
    v = *g_sd_cmd;
    g_sd_cmd++;
    g_sd->decay_time = env_times[0x3D - ((v & 0xF0) >> 2)];
    g_sd->decay_step = (v & 0xF) * 4;
}

void srs_set(void)
{
    int sustain;
    unsigned short old;

    sustain = *g_sd_cmd++;
    if (sustain == 0) {
        g_sd->sustain_time = 0;

        if (g_sd->ngg == 0 && g_sd->env_step == SD_ENV_SUSTAIN) {
            g_sd->env_time = 0x7FFF;
        }
    } else {
        old = g_sd->sustain_time;
        g_sd->sustain_time = env_times[0x7F - sustain] + 1;

        if (g_sd->ngg == 0 && g_sd->env_step == SD_ENV_SUSTAIN) {
            g_sd->env_time = g_sd->sustain_time;

            if (old == 0) {
                g_sd->env_volume = 0;
            }
        }
    }
}

void rrs_set(void)
{
    g_sd->release_time = env_times[125 - *g_sd_cmd * 4];
    g_sd_cmd++;

    if (g_sd->ngg == 0 && g_sd->env_step == SD_ENV_RELEASE) {
        g_sd->env_time = g_sd->release_time;
    }
}

void echo_param_set(void)
{
    int v;
    int param;

    if (g_sd->fx_mix != 0) {
        alSynSetFXMix(&alGlobals->drvr, &g_voices[g_voice_id], 0);
    }

    v = *g_sd_cmd++;
    param = v * 0x28;
    if (param == 0) {
        param = g_fx_params[3];
    }

    alSynSetFXParam(&alGlobals->drvr, g_fx_refs[0], 3, &param);
    v = *g_sd_cmd++;
    param = v << 7;
    if (param == 0) {
        param = g_fx_params[4];
    }

    alSynSetFXParam(&alGlobals->drvr, g_fx_refs[0], 4, &param);

    if (g_sd->fx_mix != 0) {
        alSynSetFXMix(&alGlobals->drvr, &g_voices[g_voice_id], g_sd->fx_mix);
    }
}

void pan_set(void)
{
    int v;

    g_sd->panc = 0;
    v = *g_sd_cmd++;
    g_sd->pand = v << 8;
    pan_set2();
}

void pan_set2(void)
{
    unsigned char pan;

    if (g_sd_mono != 0) {
        pan = 0x40;
    } else {
        pan = (g_sd->pand >> 8) & 0x7F;
    }

    alSynSetPan(&alGlobals->drvr, &g_voices[g_voice_id], pan);
}

void pam_set(void)
{
    int diff;

    g_sd->panc = *g_sd_cmd;
    g_sd_cmd++;
    g_sd->panm = *g_sd_cmd;
    g_sd_cmd++;

    if (g_sd->pand >= 0x8000 || !(g_sd->flags & SD_DRUM)) {
        diff = (unsigned short)(g_sd->panm << 8) - (g_sd->pand & 0x7FFF);
        g_sd->panad = diff / g_sd->panc;
    }
}

void pan_generate(void)
{
    unsigned short flag;
    int v;

    g_sd->flags |= SD_VOLUME_CHANGED;
    flag = g_sd->pand & 0x8000;

    g_sd->panc--;
    if (g_sd->panc != 0) {
        v = g_sd->pand;
        v = (v & 0x7FFF) + g_sd->panad;
        if (v < 0) {
            v = 0;
        } else if (v >= 0x8000) {
            v = 0x7F00;
        }

        g_sd->pand = v;
    } else {
        g_sd->pand = g_sd->panm << 8;
    }

    g_sd->pand |= flag;
    pan_set2();
}

void trn_set(void)
{
    g_sd->ptps = *g_sd_cmd++ << 8;
}

void dts_set(void)
{
    g_sd->tund = *(signed char *)g_sd_cmd++ * 4;
}

void vib_set(void)
{
    unsigned char v;

    v = *g_sd_cmd++;
    if (v < 0x64) {
        g_sd->vibhs = v;
    } else {
        g_sd->vibhs = 0;
        g_sd->vibcs = v - 0x64;
    }

    v = *g_sd_cmd++;
    if (v < 0x40) {
        if (v < 0x20) {
            g_sd->vib_tc_ofst = 1;
            v = v * 8;
        } else {
            g_sd->vib_tc_ofst = 2;
            v = v * 4;
        }
    } else if (v < 0x80) {
        g_sd->vib_tc_ofst = 4;
        v = v * 2;
    } else if (v == 0xFF) {
        g_sd->vib_tc_ofst = 0x10;
    } else {
        g_sd->vib_tc_ofst = 8;
    }

    g_sd->vibcad = v;
    g_sd->vibdm = *g_sd_cmd << 8;
    g_sd_cmd++;

    if (g_sd->vibcs != 0) {
        g_sd->vibad = g_sd->vibdm / g_sd->vibcs;
    }
}

void sd_sub2_start_vibrato(void)
{
    g_sd->vibhc = g_sd->vibhs;
    g_sd->vibcc = g_sd->vibcs;

    if (g_sd->vibcs == 0) {
        g_sd->vibd = g_sd->vibdm;
    } else {
        g_sd->vibd = 0;
    }

    g_sd->vib_tmp_cnt = 0;
    g_sd->vib_tbl_cnt = g_sd->vib_tmp_cnt;
}

void sd_sub2_update_vibrato(void)
{
    if (g_sd->vibhc != 0) {
        g_sd->vibhc--;
        return;
    }

    if (g_sd->vibcc != 0) {
        g_sd->vibcc--;
        if (g_sd->vibcc != 0) {
            g_sd->vibd += g_sd->vibad;
        } else {
            g_sd->vibd = g_sd->vibdm;
        }
    }

    vib_compute();
}

void vib_compute(void)
{
    if (g_sd->vibhc == 0) {
        g_sd->vib_tmp_cnt += g_sd->vibcad;

        if (g_sd->vib_tmp_cnt >= 0x100) {
            g_sd->vib_tmp_cnt &= 0xFF;
            g_sd->flags |= SD_PITCH_CHANGED;
            g_sd->vib_tbl_cnt += g_sd->vib_tc_ofst;
            g_sd->vib_tbl_cnt &= 0x3F;

            if (g_sd->vibd < 0x8000) {
                g_sd->vibrato_offset = g_sd->vibd >> 7;
                g_sd->vibrato_offset =
                    (vibrato_wave[g_sd->vib_tbl_cnt & 0x1F] * g_sd->vibrato_offset) >> 8;
            } else {
                g_sd->vibrato_offset = (g_sd->vibd >> 8) & 0x7F;
                g_sd->vibrato_offset += 2;
                g_sd->vibrato_offset =
                    (vibrato_wave[g_sd->vib_tbl_cnt & 0x1F] * g_sd->vibrato_offset) >> 1;
            }

            if (g_sd->vib_tbl_cnt >= 0x20) {
                g_sd->vibrato_offset = -g_sd->vibrato_offset;
            }
        }
    }
}

void vch_set(void)
{
    unsigned char v;

    v = *g_sd_cmd;
    g_sd->vibcs = v;
    g_sd_cmd++;

    if (v != 0) {
        g_sd->vibad = g_sd->vibdm / g_sd->vibcs;
    }
}

void rdm_set(void)
{
    g_sd->rdms = *g_sd_cmd;
    g_sd->rdmd = *++g_sd_cmd << 8;
    g_sd->rdmd += *++g_sd_cmd;
    g_sd_cmd++;
    g_sd->rdmo = 0;
    g_sd->rdmc = g_sd->rdmo;

    if (g_sd->rdms == 0) {
        g_sd->rand_offset = 0;
    }
}

void random(void)
{
    g_sd->rdmc += g_sd->rdms;

    if (g_sd->rdmc >= 0x100) {
        g_sd->rdmc &= 0xFF;
        g_sd->flags |= SD_PITCH_CHANGED;
        g_sd->rand_offset = rand_table[g_sd->rdmo];
        g_sd->rdmo++;
        g_sd->rdmo &= 0x7F;
        g_sd->rand_offset += rand_table[g_sd->rdmo] << 8;
        g_sd->rand_offset &= g_sd->rdmd;
    }
}

void swp_set(void)
{
    g_sd_cmd += 3;
}

void swpadset(void)
{
    unsigned short ticks;
    int diff;

    ticks = (unsigned int)(g_sd->swpc << 16) / g_sd->tmp;
    ticks++;

    diff = g_sd->swpm - g_sd->swpd;
    g_sd->swpad = diff / ticks;
    if (g_sd->swpad == 0) {
        if (diff < 0) {
            g_sd->swpad--;
            return;
        }

        g_sd->swpad++;
    }
}

void bendch(void)
{
    int key;

    if (*g_sd_cmd++ == 0xE4) {
        if (g_sd->swss == 0) {
            g_sd->swsk = 0;
            g_sd->swphc = *g_sd_cmd++;
            g_sd->swpc = *g_sd_cmd++;
            key = *g_sd_cmd++;
            key = (key - g_sd->note) << 8;
            g_sd->swpm = g_sd->swpd + key;
            swpadset();
        } else {
            g_sd_cmd += 3;
        }

        g_sd->mpointer = g_sd_cmd;
    }
}

void sd_sub2_update_sweep(void)
{
    if (g_sd->swsk == 0) {
        if (g_sd->swphc != 0) {
            g_sd->swphc--;
        } else {
            g_sd->flags |= SD_PITCH_CHANGED;
            g_sd->swpc--;
            if (g_sd->swpc != 0) {
                g_sd->swpd += g_sd->swpad;
            } else {
                g_sd->swpd = g_sd->swpm;
            }
        }
    } else {
        por_compute();
    }
}

void sd_sub2_update_sweep_between_ticks(void)
{
    if (g_sd->swsk == 0) {
        if (g_sd->swphc == 0) {
            g_sd->flags |= SD_PITCH_CHANGED;
            g_sd->swpd += g_sd->swpad;
        }
    } else {
        por_compute();
    }
}

void sws_set(void)
{
    g_sd->swsk = 0;
    g_sd->swshc = *g_sd_cmd;
    g_sd_cmd++;
    g_sd->swsc = *g_sd_cmd;
    g_sd_cmd++;
    g_sd->swss = *(signed char *)g_sd_cmd << 8;
    g_sd_cmd++;
}

void note_compute(void)
{
    if (g_sd->swsk == 0) {
        g_sd->swphc = g_sd->swshc;
        g_sd->swpc = g_sd->swsc;
        g_sd->swpm = g_sd->swpd;
        g_sd->swpd -= g_sd->swss;
        swpadset();

        return;
    }

    g_sd->swpm = g_sd->swpd;
    g_sd->swpd = g_sd->swpad;
    g_sd->swpc = 1;
}

void por_set(void)
{
    g_sd->swsk = 1;
    g_sd->swss = *g_sd_cmd++;
}

void por_compute(void)
{
    int diff;
    int step;

    g_sd->flags |= SD_PITCH_CHANGED;
    diff = g_sd->swpm - g_sd->swpd;
    step = diff;

    if (diff < 0) {
        step = -diff;
    }

    step = (g_sd->swss * step) >> 8;
    if (step == 0) {
        step = 1;
    }

    if (diff < 0) {
        g_sd->swpd = g_sd->swpd - step;
        if (g_sd->swpd < g_sd->swpm) {
            g_sd->swpd = g_sd->swpm;
        }
    } else {
        g_sd->swpd = g_sd->swpd + step;
        if (g_sd->swpm < g_sd->swpd) {
            g_sd->swpd = g_sd->swpm;
        }
    }

    if (g_sd->swpd == g_sd->swpm) {
        g_sd->swpc = 0;
    }
}

void l1s_set(void)
{
    g_sd->lp1_cnt = 0;
    g_sd->lp1_addr = g_sd_cmd;
    g_sd->lp1_vol = 0;
    g_sd->lp1_freq = g_sd->lp1_vol;
}

void l1e_set(void)
{
    unsigned char count = *g_sd_cmd++;

    g_sd->lp1_cnt++;
    if (!count || count != g_sd->lp1_cnt) {
        g_sd->lp1_vol += (signed char)*g_sd_cmd++;
        g_sd->lp1_freq += (signed char)*g_sd_cmd++ * 8;
        g_sd_cmd = g_sd->lp1_addr;
    } else {
        g_sd->lp1_freq = g_sd->lp1_vol = 0;
        g_sd_cmd += 2;
    }
}

void l2s_set(void)
{
    g_sd->lp2_cnt = 0;
    g_sd->lp2_addr = g_sd_cmd;
    g_sd->lp2_vol = 0;
    g_sd->lp2_freq = g_sd->lp2_vol;
}

void l2e_set(void)
{
    unsigned char count = *g_sd_cmd++;

    g_sd->lp2_cnt++;
    if (!count || count != g_sd->lp2_cnt) {
        g_sd->lp2_vol += (signed char)*g_sd_cmd++;
        g_sd->lp2_freq += (signed char)*g_sd_cmd++ * 8;
        g_sd_cmd = g_sd->lp2_addr;
    } else {
        g_sd->lp2_freq = g_sd->lp2_vol = 0;
        g_sd_cmd += 2;
    }
}

void l3s_set(void)
{
    g_sd->lp3_addr = g_sd_cmd;
}

void l3e_set(void)
{
    g_sd_cmd = g_sd->lp3_addr;
}

void kks_set(void)
{
    g_sd->kakfg = 0;
    g_sd->kak1ptr = g_sd_cmd;
}

void kke_set(void)
{
    switch (g_sd->kakfg) {
        case 0:
            g_sd->kakfg++;
            return;

        case 1:
            g_sd->kakfg++;
            g_sd->kak2ptr = g_sd_cmd;
            g_sd_cmd = g_sd->kak1ptr;
            return;

        case 2:
            g_sd->kakfg--;
            g_sd_cmd = g_sd->kak2ptr;
            return;
    }
}

void eto_set(void)
{
    unsigned char v;

    v = *g_sd_cmd;
    g_sd_cmd++;

    if (g_echo_on[0] != 0 && (g_sd->code & 0x7FFF) >= 0x100) {
        v += 10;

        if (v >= 0x80) {
            v = 0x7F;
        }
    }

    if (v != g_sd->fx_mix) {
        g_sd->fx_mix = v;
        alSynSetFXMix(&alGlobals->drvr, &g_voices[g_voice_id], v);
    }
}

void bank_set(void)
{
    g_sd->bank = *g_sd_cmd++;
}

void use_set(void)
{
    unsigned char flag;

    flag = *g_sd_cmd++ & 1;
    if (flag) {
        if ((unsigned char)g_sd->code < g_group_bgm_id) {
            g_sd->mute = 0;
        } else {
            g_sd->mute = 1;
        }
    } else if (g_group_bgm_id != (unsigned char)g_sd->code) {
        g_group_bgm_restart = 1;
    }
}

void kyu_set(void)
{
    if (g_sd->voice_on != 0) {
        g_sd->stop_count = 1;
        alSynSetVol(&alGlobals->drvr, &g_voices[g_voice_id], 0, 0x1388);
    }

    g_sd->ngc = *g_sd_cmd++;
    g_sd->ngg = 1;
    g_sd->mpointer = g_sd_cmd;
}

void tie_set(void)
{
    g_sd->ngc = *g_sd_cmd++;
    g_sd->ngg = *g_sd_cmd++;
    if (g_sd->ngg == 0) {
        g_sd->ngo = 0;
    } else {
        g_sd->ngo = (g_sd->ngc * g_sd->ngg) >> 7;
        if (g_sd->ngo == 0) {
            g_sd->ngo = 1;
        }
    }

    g_sd->mpointer = g_sd_cmd;

    if (g_sd->env_time != 0) {
        sd_sub1_update_env();

        if (g_sd->env_time != 0) {
            volxset();
        }
    } else {
        sd_sub1_update_fade();
    }
}

void end_set(void)
{
    if (g_sd->voice_on != 0) {
        g_sd->stop_count = 1;
        alSynSetVol(&alGlobals->drvr, &g_voices[g_voice_id], 0, 0x1388);
    }

    g_sd->code = 0;
    g_sd->priority = g_sd->code;
}
