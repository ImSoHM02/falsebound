// Konami sound driver, unit 7: 0x800E2CC0-0x800E3264 (docs/sound-splits.md).
// Reverb set-up and the timed sound sequences ("jingles": lists of one-shot sounds that start with a probability and a
// random volume / pan). Written in descending address order (-inline deferred,auto emits functions in reverse source
// order).
#include <sound/driver_internal.h>

// One reverb preset (0x18 bytes): the fields go to the AXFX reverb g_sd->reverb.
typedef struct SndReverbPreset {
    u32 disable;     /* tempDisableFX */
    f32 time;
    f32 pre_delay;
    f32 damping;
    f32 coloration;
    f32 mix;
} SndReverbPreset;

SndReverbPreset sd_reverb_presets[2] = {
    { 0, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f },
    { 0, 3.0f, 0.1f, 0.5f, 0.5f, 0.5f },
};

// Sequence data: u16 header (key), u16 probability of the first entry, then per entry five u16 (sound id 0x9nbb,
// volume min, volume max, pan min, pan max) followed by the probability of the next entry; 0xFFFF ends the list.
// sd_seq_by_cmd is indexed by the low 12 bits of the command for sd_seq_start and sd_seq_by_id by the sequence id
// stored in the slot (each table has a single entry in this game).
u16 sd_seq_0[4] = { 0x0000, 0x0064, 0xFFFF, 0x0000 };
u16 sd_seq_empty[2] = { 0x0000, 0xFFFF };
u16* sd_seq_by_cmd[1] = { sd_seq_0 };
u16* sd_seq_by_id[1] = { sd_seq_empty };

extern "C" {

// Play sound `slot` of group `group` as a one-shot of a sequence (volume class A, like sd_play_a).
static inline int snd_seq_play(int group, int slot, int key, u16 id, u16 vol, u16 pan)
{
    int group_vol;

    // the group's volume: the master volume through fade curve 0, then through fade curve 1
    group_vol = sd_volume_curve(g_sd->group[group].fade[1].cur) *
        ((g_sd->volume_a * 0x3FFF) / 127 * sd_volume_curve(g_sd->group[group].fade[0].cur) / 1024) / 1024;
    return sd_play_check(group, slot, SND_VF_GROUP_PLAY | SND_VF_GROUP | SND_VF_VOL_A, key, id, group_vol, vol, pan);
}

// Run the entries of a sequence: `p` points at the probability of the first entry. Each entry whose probability hits
// plays at once; returns 0 when an entry is not a 0x9nbb sound or fails to play, 1 at the 0xFFFF end.
static inline int snd_seq_run(u16* p, int key)
{
    u16 prob;
    u16 w0;
    u16 vol_min;
    u16 vol_max;
    u16 pan_min;
    u16 pan_max;

    prob = *p;
    p += 1;
    while (prob != 0xFFFF) {
        if (sd_rand() < prob) {
            w0 = p[0];
            vol_min = p[1];
            vol_max = p[2];
            pan_min = p[3];
            pan_max = p[4];
            p += 5;
            switch (w0 & 0xF000) {
            case 0x9000:
                if (snd_seq_play((w0 >> 8) & 0xF, w0 & 0xFF, key, w0, sd_rand_range(vol_min, vol_max), sd_rand_range(pan_min, pan_max)) == 0) {
                    return 0;
                }
                break;
            default:
                return 0;
            }
        } else {
            p += 5;
        }
        prob = *p;
        p += 1;
    }
    return 1;
}

// Start sequence `cmd` in the free slot `slot`: stop the running one with the same key (fading its sounds out), then play
// the entries whose probability hits.
// Matching shape: docs/hard-functions.md, snd_seq_begin.
static inline int snd_seq_begin(SndSeqSlot* slot, int cmd)
{
    s32 time;
    int key;
    u16* p;
    int en;
    int i;
    int hit;
    u16 prob;
    u16 w0;
    u16 vol_min;
    u16 vol_max;
    u16 pan_min;
    u16 pan_max;

    p = sd_seq_by_cmd[cmd & 0xFFF];
    key = p[0];
    if (key != 0) {
        time = p[1];
        en = OSDisableInterrupts();
        hit = 0;
        for (i = 0; i < 4; i++) {
            SndSeqView* view = SND_VIEW(SndSeqView, i, 8);
            if (view->seq.key == key) {
                view->seq.id = 0;
                view->seq.key = 0;
                hit = 1;
            }
        }
        if (hit != 0) {
            for (i = 0; i < 64; i++) {
                if (g_sd->voice[i].seq_key == key) {
                    sd_group_sound_fade(g_sd->voice[i].owner, g_sd->voice[i].slot, time, 0, 0x8000);
                }
            }
        }
        OSRestoreInterrupts(en);
    }
    slot->id = cmd;
    slot->key = key;
    p += 2;
    prob = *p;
    p += 1;
    while (prob != 0xFFFF) {
        if (sd_rand() < prob) {
            w0 = p[0];
            vol_min = p[1];
            vol_max = p[2];
            pan_min = p[3];
            pan_max = p[4];
            p += 5;
            switch (w0 & 0xF000) {
            case 0x9000:
                if (snd_seq_play((w0 >> 8) & 0xF, w0 & 0xFF, key, w0, sd_rand_range(vol_min, vol_max), sd_rand_range(pan_min, pan_max)) == 0) {
                    return 0;
                }
                break;
            default:
                return 0;
            }
        } else {
            p += 5;
        }
        prob = *p;
        p += 1;
    }
    return 1;
}

// Start timed sequence `cmd` (0xFnnn) in a free slot
int sd_seq_start(int cmd)
{
    int i;
    SndSeqSlot* slot;
    int en;
    int ok;

    en = OSDisableInterrupts();
    if ((u16)cmd <= 0xF000) {
        for (i = 0; i < 4; i++) {
            if (g_sd->seq_slot[i].id == 0) {
                slot = &g_sd->seq_slot[i];
                break;
            }
        }
        if (i != 4) {
            ok = snd_seq_begin(slot, cmd);
        } else {
            ok = 0;
        }
    } else {
        ok = 0;
    }
    OSRestoreInterrupts(en);
    return ok;
}

// Every 16th frame step the running sequences: start the entries whose probability hits
int sd_seq_step(void)
{
    int i;
    u16* p;

    if ((++g_sd->seq_frame & 0xF) != 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        // the slot's sequence id, read through the slot address.
        // Matching shape: docs/hard-functions.md, sd_seq_step.
        if (*(u16*)&g_sd->seq_slot[i] != 0) {
            p = sd_seq_by_id[g_sd->seq_slot[i].id & 0xFFF];
            snd_seq_run(p + 1, p[0]);
        }
    }
    return 1;
}

// Set up the reverb (command 0x2nnn selects preset nnn) and register it as the AUX A callback
int sd_reverb_setup(int cmd)
{
    SndReverbPreset* preset;

    switch (cmd & 0xF000) {
    case 0x2000:
        preset = &sd_reverb_presets[cmd & 0xFFF];
        g_sd->reverb.tempDisableFX = preset->disable;
        g_sd->reverb.time = preset->time;
        g_sd->reverb.preDelay = preset->pre_delay;
        g_sd->reverb.damping = preset->damping;
        g_sd->reverb.coloration = preset->coloration;
        g_sd->reverb.mix = preset->mix;
        AXFXReverbStdInit(&g_sd->reverb);
        AXRegisterAuxACallback((void (*)(void*, void*))AXFXReverbStdCallback, &g_sd->reverb);
        break;
    default:
        return 0;
    }
    return 1;
}
}
