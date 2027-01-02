/*
 * Author: unknown
 */

#include "sys/sd_sub1.h"
#include "sd_work.h"
#include "sys/sd_main.h"
#include "sys/sd_sub2.h"

// clang-format off

// <<<<< data >>>>>
void *g_sd_sub1_cmds[48] = {
    tps_set,
    tpm_set,
    sno_set,
    svl_set,
    svp_set,
    vol_set,
    vom_set,
    ads_set,
    srs_set,
    rrs_set,
    echo_param_set,
    end_set,
    end_set,
    pan_set,
    pam_set,
    trn_set,
    dts_set,
    vib_set,
    vch_set,
    rdm_set,
    swp_set,
    sws_set,
    por_set,
    l1s_set,
    l1e_set,
    l2s_set,
    l2e_set,
    l3s_set,
    l3e_set,
    kks_set,
    kke_set,
    eto_set,
    bank_set,
    use_set,
    kyu_set,
    tie_set,
    end_set,
    end_set,
    end_set,
    end_set,
    end_set,
    end_set,
    end_set,
    end_set,
    end_set,
    end_set,
    end_set,
    end_set,
};

float g_sd_sub1_pitch_table[76] = {
    1.0f / 32, 1.059463f / 32, 1.122462f / 32, 1.189207f / 32, 1.259921f / 32, 1.334839f / 32,
    1.414213f / 32, 1.498306f / 32, 1.5874f / 32, 1.681791f / 32, 1.781796f / 32, 1.887747f / 32,
    1.0f / 16, 1.059463f / 16, 1.122462f / 16, 1.189207f / 16, 1.259921f / 16, 1.334839f / 16,
    1.414213f / 16, 1.498306f / 16, 1.5874f / 16, 1.681791f / 16, 1.781796f / 16, 1.887747f / 16,
    1.0f / 8, 1.059463f / 8, 1.122462f / 8, 1.189207f / 8, 1.259921f / 8, 1.334839f / 8,
    1.414213f / 8, 1.498306f / 8, 1.5874f / 8, 1.681791f / 8, 1.781796f / 8, 1.887747f / 8,
    1.0f / 4, 1.059463f / 4, 1.122462f / 4, 1.189207f / 4, 1.259921f / 4, 1.334839f / 4,
    1.414213f / 4, 1.498306f / 4, 1.5874f / 4, 1.681791f / 4, 1.781796f / 4, 1.887747f / 4,
    1.0f / 2, 1.059463f / 2, 1.122462f / 2, 1.189207f / 2, 1.259921f / 2, 1.334839f / 2,
    1.414213f / 2, 1.498306f / 2, 1.5874f / 2, 1.681791f / 2, 1.781796f / 2, 1.887747f / 2,
    1.0f, 1.059463f, 1.122462f, 1.189207f, 1.259921f, 1.334839f,
    1.414213f, 1.498306f, 1.5874f, 1.681791f, 1.781796f, 1.887747f,
#if defined(JAPAN_0) || defined(JAPAN_1)
    2.0f, 0.0f, 0.0f, 0.0f,
#else
    2.0f, 2.0f, 0.0f, 0.0f,
#endif
};

// clang-format on

void SdSeqInt(void)
{
    int i;

    if (g_sd_main_volume_step != 0 && !(g_sd_main_tick_count & 1)) {
        g_sd_main_volume += g_sd_main_volume_step;

        if (g_sd_main_volume == 0xA0 || g_sd_main_volume == 0) {
            g_sd_main_volume_step = 0;
        }
    }

    if (g_sd_main_fade_volume != 0 && g_sd_main_bgm_paused == 0 && !(g_sd_main_tick_count & 3)) {
        g_sd_main_fade_timer--;
        if (g_sd_main_fade_timer == 0) {
            g_sd_main_fade_timer = g_sd_main_fade_speed;
            g_sd_main_fade_volume -= 4;

            if (g_sd_main_fade_volume < 0x10) {
                SsAllOff();
            }
        }
    }

    if (g_sd_main_bgm_fade_volume != 0 && g_sd_main_bgm_paused == 0
        && !(g_sd_main_tick_count & 3)) {
        g_sd_main_bgm_fade_timer--;
        if (g_sd_main_bgm_fade_timer == 0) {
            g_sd_main_bgm_fade_timer = g_sd_main_bgm_fade_speed;
            g_sd_main_bgm_fade_volume -= 4;

            if (g_sd_main_bgm_fade_volume < 0x10) {
                SsBgmOff();
            }
        }
    }

    if (g_sd_main_bgm_paused == 0 && !(g_sd_main_tick_count & 1)) {
        for (i = 0; i < 4; i++) {
            if (g_sd_main_se_fade_codes[i] != 0) {
                g_sd_main_se_fade_volumes[i] -= 3;

                if (g_sd_main_se_fade_volumes[i] < 0x10) {
                    FoxClear(i);
                }
            }
        }
    }

    if (g_sd_main_tempo_up_timer != 0 && g_sd_main_bgm_paused == 0 && !(g_sd_main_tick_count & 7)) {
        g_sd_main_tempo_up_timer--;
        g_sd_main_tempo_add++;
    }

    if (g_sd_main_bgm_volume_step != 0 && !(g_sd_main_tick_count & 1)) {
        g_sd_main_bgm_volume += g_sd_main_bgm_volume_step;

        if (g_sd_main_bgm_volume == 0xD0 || g_sd_main_bgm_volume == 0) {
            g_sd_main_bgm_volume_step = 0;
        }
    }

    for (g_sd_main_voice_id = 0; g_sd_main_voice_id < 0x10; g_sd_main_voice_id++) {
        g_sd_main = g_sd_main_works + g_sd_main_voice_id;
        if (g_sd_main->stop_count != 0) {
            g_sd_main->stop_count--;
            if (g_sd_main->stop_count == 0 && g_sd_main->voice_on != 0) {
                g_sd_main->voice_on = 0;
                alSynStopVoice(&alGlobals->drvr, &g_sd_main_voices[g_sd_main_voice_id]);
            }
        }

        if (g_sd_main->code != 0) {
            if (g_sd_main->delay != 0) {
                g_sd_main->delay--;
            } else if ((g_sd_main->code & 0x7FFF) < 0x100) {
                if (g_sd_main_bgm_paused == 0) {
                    g_sd_main->tmpd += g_sd_main_tempo_add;
                    sound_sub();
                }
            } else {
                sound_sub();
            }
        }
    }
}

void sound_sub(void)
{
    g_sd_main->tmpd += g_sd_main->tmp >> 8;

    if (g_sd_main->tmpd >= 0x100) {
        g_sd_main->tmpd &= 0xFF;
        g_sd_main->ngc--;
        if (g_sd_main->ngc == 0) {
            data_read();
            bendch();
        } else {
            keych();
        }

        if (g_sd_main->tmpc != 0) {
            tempo_ch();
        }
        if (g_sd_main->pvoc != 0) {
            vol_compute();
        }
        if (g_sd_main->panc != 0) {
            pan_generate();
        }
    } else {
        note_cntl();
    }

    if (g_sd_main->rdms != 0) {
        random();
    }
}

void data_read(void)
{
    unsigned char cmd;
    unsigned char tie;

    tie = 0;

    if (g_sd_main->ngg == 0) {
        tie = 1;
    } else if (g_sd_main->voice_on != 0) {
        g_sd_main->stop_count = 0;
        g_sd_main->voice_on = 0;
        alSynStopVoice(&alGlobals->drvr, &g_sd_main_voices[g_sd_main_voice_id]);
    }

    g_sd_main_cmd = g_sd_main->mpointer;
    cmd = *g_sd_main_cmd++;
    while (cmd >= 0xD0) {
        ((void (*)())g_sd_sub1_cmds[cmd - 0xD0])();

        if (cmd >= 0xF2) {
            return;
        }

        cmd = *g_sd_main_cmd++;
    }

    g_sd_main->swpad = g_sd_main->swpd;

    if (cmd < 0x68) {
        g_sd_main->note = cmd;
    } else {
        g_sd_main->note = cmd - 0x68;
    }

    if (g_sd_main->note >= 0x48) {
        if (g_sd_main->note == 0x67) {
            g_sd_main->note = *g_sd_main_cmd;
            g_sd_main_cmd++;
        }

        g_sd_main->flags |= SD_DRUM;
        drum_set();
        g_sd_main->note = 0x3C;
    } else {
        g_sd_main->flags &= 0xFB;
    }

    g_sd_main->swpd = g_sd_main->note << 8;
    g_sd_main->swpd += g_sd_main->inst_tune;
    g_sd_main->swpd += g_sd_main->ptps;
    g_sd_main->swpd += g_sd_main->tund;
    g_sd_main->swpd += g_sd_main->lp1_freq;
    g_sd_main->swpd += g_sd_main->lp2_freq;

    if (cmd < 0x68) {
        g_sd_main->ngs = *g_sd_main_cmd;
        g_sd_main_cmd++;
    }

    g_sd_main->ngc = g_sd_main->ngs;
    cmd = *g_sd_main_cmd++;
    if (cmd < 0x80) {
        g_sd_main->last_gate = cmd;
        cmd = *g_sd_main_cmd++;
    }

    g_sd_main->ngg = g_sd_main->last_gate;
    if (g_sd_main->ngg == 0) {
        g_sd_main->ngo = 0;
    } else {
        g_sd_main->ngo = (g_sd_main->ngc * g_sd_main->ngg) >> 7;
        if (g_sd_main->ngo == 0) {
            g_sd_main->ngo = 1;
        }
    }

    g_sd_main->vol = cmd & 0x7F;
    g_sd_main->mpointer = g_sd_main_cmd;

    if (g_sd_main->swss == 0) {
        g_sd_main->swpc = 0;
    } else {
        note_compute();
    }

    g_sd_main->vibrato_offset = 0;

    if (g_sd_main->vibdm != 0) {
        sd_sub2_start_vibrato();
    }

    if (g_sd_main->mute == 0) {
        freq_set();

        if (tie == 0) {
            g_sd_main->last_volume[1] = 0xFFFF;
            sd_sub1_env_atk();
            g_sd_main->voice_on = 1;
            alSynStartVoice(&alGlobals->drvr, &g_sd_main_voices[g_sd_main_voice_id],
                            g_sd_main->wavetable);
        } else if (g_sd_main->env_time != 0) {
            sd_sub1_update_env();

            if (g_sd_main->env_time != 0) {
                volxset();
            }
        } else {
            volxset();
        }
    }
}

void keych(void)
{
    unsigned char ticks;

    if (g_sd_main->swpc != 0) {
        sd_sub2_update_sweep();
    }
    if (g_sd_main->vibdm != 0) {
        sd_sub2_update_vibrato();
    }
    if (g_sd_main->flags & SD_PITCH_CHANGED) {
        freq_set();
    }

    if (g_sd_main->ngg != 0 && g_sd_main->ngc == 1) {
        key_cut_off();
        return;
    }

    ticks = g_sd_main->ngo;
    if (ticks != 0) {
        g_sd_main->ngo = ticks - 1;
        if (g_sd_main->ngo == 0) {
            keyoff();
            return;
        }
    }

    if (g_sd_main->env_time != 0) {
        sd_sub1_update_env();
    }

    if (g_sd_main->flags & SD_VOLUME_CHANGED) {
        volxset();
        return;
    }

    sd_sub1_update_fade();
}

void sd_sub1_update_fade(void)
{
    unsigned int id;
    int i;

    if (g_sd_main_volume_step != 0) {
        volxset();
        return;
    }

    if (g_sd_main_fade_volume != 0) {
        volxset();
        return;
    }

    id = g_sd_main->code & 0x7FFF;
    if (id < 0x100 && (g_sd_main_bgm_fade_volume != 0 || g_sd_main_bgm_volume_step != 0)) {
        volxset();
        return;
    }

    for (i = 0; i < 4; i++) {
        if (id == g_sd_main_se_fade_codes[i]) {
            volxset();
            return;
        }
    }
}

void note_cntl(void)
{
    if (g_sd_main->swpc != 0) {
        sd_sub2_update_sweep_between_ticks();
    }
    if (g_sd_main->vibdm != 0) {
        vib_compute();
    }
    if (g_sd_main->flags & SD_PITCH_CHANGED) {
        freq_set();
    }
    if (g_sd_main->env_time != 0) {
        sd_sub1_update_env();
    }
    if (g_sd_main->flags & SD_VOLUME_CHANGED) {
        volxset();
    }
}

void freq_set(void)
{
    int note;
    unsigned short frac;
    float pitch;

    g_sd_main->flags &= 0xFD;
    note = g_sd_main->swpd + g_sd_main->rand_offset + g_sd_main->vibrato_offset;
    if (note < 0) {
        note = 0;
    } else if (note > 0x4800) {
        note = 0x4800;
    }

    frac = note & 0xFF;
    note >>= 8;
    pitch = g_sd_sub1_pitch_table[note + 1] - g_sd_sub1_pitch_table[note];
    pitch = frac * pitch / 256;
    pitch += g_sd_sub1_pitch_table[note];

    if (pitch != g_sd_main->pitch) {
        g_sd_main->pitch = pitch;
        alSynSetPitch(&alGlobals->drvr, g_sd_main_voices + g_sd_main_voice_id, pitch);
    }
}

void volxset(void)
{
    int vol;
    unsigned int id;
    int i;
    unsigned short *slot;

    slot = g_sd_main_se_fade_codes;
    g_sd_main->flags &= 0xFE;

    vol = g_sd_main->vol + g_sd_main->lp1_vol + g_sd_main->lp2_vol;
    vol *= g_sd_main->pvod;
    if (vol >= 0x800000) {
        vol = 0x7FFF;
    } else if (vol < 0) {
        vol = 0;
    } else {
        vol >>= 8;
    }

    vol = (g_sd_main->env_volume * vol) >> 8;

    if (g_sd_main->volume_scale != 0) {
        vol = (g_sd_main->volume_scale * vol) >> 8;
    }
    if (g_sd_main_fade_volume != 0) {
        vol = (g_sd_main_fade_volume * vol) >> 8;
    }

    id = g_sd_main->code & 0x7FFF;
    if (id < 0x100) {
        if (g_sd_main_bgm_fade_volume != 0) {
            vol = (g_sd_main_bgm_fade_volume * vol) >> 8;
        }
        if (g_sd_main_bgm_volume != 0) {
            vol = (g_sd_main_bgm_volume * vol) >> 8;
        }
    }

    if (g_sd_main_volume != 0) {
        vol = (g_sd_main_volume * vol) >> 8;
    }

    for (i = 0; i < 4; i++) {
        if (id == slot[i]) {
            vol = (g_sd_main_se_fade_volumes[i] * vol) >> 8;
            break;
        }
    }

    if ((short)g_sd_main->last_volume[0] != vol
        || g_sd_main->last_volume[1] != g_sd_main->env_time) {
        g_sd_main->last_volume[0] = vol;
        g_sd_main->last_volume[1] = g_sd_main->env_time;
        alSynSetVol(&alGlobals->drvr, &g_sd_main_voices[g_sd_main_voice_id], (unsigned short)vol,
                    g_sd_main->env_time * 5000);
    }
}

void sd_sub1_env_atk(void)
{
    g_sd_main->env_time = 0;

    if (g_sd_main->atk_time != 0) {
        g_sd_main->env_volume = 0x20;
        volxset();
        g_sd_main->env_step = SD_ENV_ATTACK;
        g_sd_main->env_volume = 0x100;
        g_sd_main->env_time = g_sd_main->atk_time;
        volxset();

        return;
    }

    g_sd_main->env_volume = 0x100;
    volxset();
    sd_sub1_env_decay();
}

void sd_sub1_env_decay(void)
{
    if (g_sd_main->decay_step != 0) {
        g_sd_main->env_step = SD_ENV_DECAY;
        g_sd_main->env_volume -= g_sd_main->decay_step;
        g_sd_main->env_time = g_sd_main->decay_time;
        volxset();
    } else {
        sd_sub1_env_sustain();
    }
}

void sd_sub1_env_sustain(void)
{
    g_sd_main->env_step = SD_ENV_SUSTAIN;

    if (g_sd_main->sustain_time != 0) {
        g_sd_main->env_volume = 0;
        g_sd_main->env_time = g_sd_main->sustain_time;
        volxset();
    }
}

void keyoff(void)
{
    g_sd_main->env_step = SD_ENV_RELEASE;
    g_sd_main->env_volume = 0;
    g_sd_main->env_time = g_sd_main->release_time;
    volxset();
}

void key_cut_off(void)
{
    g_sd_main->stop_count = 1;
    g_sd_main->env_step = SD_ENV_RELEASE;
    g_sd_main->env_volume = 0;
    g_sd_main->env_time = 1;
    volxset();
}

void sd_sub1_update_env(void)
{
    g_sd_main->env_time--;
    if (g_sd_main->env_time == 0) {
        switch (g_sd_main->env_step) {
            case SD_ENV_ATTACK:
                sd_sub1_env_decay();
                break;
            case SD_ENV_DECAY:
                sd_sub1_env_sustain();
                break;
        }
    }
}
