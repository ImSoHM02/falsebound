// Konami sound driver, unit 7: 0x800E2CC0-0x800E3264 (docs/sound-splits.md).
// Reverb set-up and the timed sound sequences ("jingles": lists of one-shot sounds that start with a probability and a
// random volume / pan). Written in descending address order (-inline deferred,auto emits functions in reverse source
// order).
/* The original unit saw sd_group_sound_fade with an int slot (it passes a voice's slot untruncated). */
#define SND_FADE_INT_SLOT
#include <sound/driver_internal.h>

/* One reverb preset (0x18 bytes): the fields go to the AXFX reverb at +0x327B0 of the driver state. */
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

/*
 * Sequence data: u16 header (key), u16 probability of the first entry, then per entry five u16 (sound id 0x9nbb,
 * volume min, volume max, pan min, pan max) followed by the probability of the next entry; 0xFFFF ends the list.
 * sd_seq_by_cmd is indexed by the low 12 bits of the command for sd_seq_start and sd_seq_by_id by the sequence id
 * stored in the slot (each table has a single entry in this game).
 */
u16 sd_seq_0[4] = { 0x0000, 0x0064, 0xFFFF, 0x0000 };
u16 lbl_8018E268[2] = { 0x0000, 0xFFFF };
u16* sd_seq_by_cmd[1] = { sd_seq_0 };
u16* sd_seq_by_id[1] = { lbl_8018E268 };

extern "C" {

/* Play sound `slot` of group `group` as a one-shot of a sequence (volume class A, like sd_play_a). */
static inline int snd_seq_play(int group, int slot, int key, u16 id, u16 vol, u16 pan)
{
    int v;

    /* one expression: the class volume (master, then curve 0) is held across the second curve call and multiplied as
       the right operand (mullw rD,r3,a) */
    v = sd_volume_curve(g_sd->group[group].fade[1].cur) *
        ((g_sd->volume_a * 0x3FFF) / 127 * sd_volume_curve(g_sd->group[group].fade[0].cur) / 1024) / 1024;
    return sd_play_check(group, slot, 0x10220000, key, id, v, vol, pan);
}

/*
 * Run the entries of a sequence: `p` points at the probability of the first entry. Each entry whose probability hits
 * plays at once; returns 0 when an entry is not a 0x9nbb sound or fails to play, 1 at the 0xFFFF end.
 */
static inline int snd_seq_run(u16* p, int key)
{
    u16 prob;
    u16 w0;
    u16 a;
    u16 b;
    u16 c;
    u16 d;

    prob = *p;
    p += 1;
    while (prob != 0xFFFF) {
        if (sd_rand() < prob) {
            w0 = p[0];
            a = p[1];
            b = p[2];
            c = p[3];
            d = p[4];
            p += 5;
            switch (w0 & 0xF000) {
            case 0x9000:
                if (snd_seq_play((w0 >> 8) & 0xF, w0 & 0xFF, key, w0, sd_rand_range(a, b), sd_rand_range(c, d)) == 0) {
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

/*
 * Start sequence `cmd` in the free slot `slot`: stop the running one with the same key (fading its sounds out), then play
 * the entries whose probability hits. An inline helper in the original too: its locals are coloured ahead of the caller's
 * parameter and loop constants (en, p, key, time take r31..r28), and the entry loop walks `p` in place, which a call to
 * snd_seq_run(p + 2, key) does not give. The slot-free loop and the voice-fade loop share `i`: the frontend splits the
 * second live range into a late temp, which is what colours the fade counter with the caller's locals.
 */
static inline int snd_seq_begin(SndSlot08* slot, int cmd)
{
    int time;
    int key;
    u16* p;
    int en;
    int i;
    int hit;
    u16 prob;
    u16 w0;
    u16 a;
    u16 b;
    u16 c;
    u16 d;

    p = sd_seq_by_cmd[cmd & 0xFFF];
    key = p[0];
    if (key != 0) {
        time = p[1];
        en = OSDisableInterrupts();
        hit = 0;
        for (i = 0; i < 4; i++) {
            SndSlotRow* t = SND_ROW(SndSlotRow, i, 8);
            if (t->s.b == key) {
                t->s.a = 0;
                t->s.b = 0;
                hit = 1;
            }
        }
        if (hit != 0) {
            for (i = 0; i < 64; i++) {
                if (g_sd->voice[i].f3C == key) {
                    sd_group_sound_fade(g_sd->voice[i].owner, g_sd->voice[i].slot, time, 0, 0x8000);
                }
            }
        }
        OSRestoreInterrupts(en);
    }
    slot->a = cmd;
    slot->b = key;
    p += 2;
    prob = *p;
    p += 1;
    while (prob != 0xFFFF) {
        if (sd_rand() < prob) {
            w0 = p[0];
            a = p[1];
            b = p[2];
            c = p[3];
            d = p[4];
            p += 5;
            switch (w0 & 0xF000) {
            case 0x9000:
                if (snd_seq_play((w0 >> 8) & 0xF, w0 & 0xFF, key, w0, sd_rand_range(a, b), sd_rand_range(c, d)) == 0) {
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

// 0x800E2F58: start timed sequence `cmd` (0xFnnn) in a free slot
int sd_seq_start(int cmd)
{
    int i;
    SndSlot08* slot;
    int en;
    int ok;

    en = OSDisableInterrupts();
    if ((u16)cmd <= 0xF000) {
        for (i = 0; i < 4; i++) {
            if (g_sd->f32A08[i].a == 0) {
                slot = &g_sd->f32A08[i];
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

// 0x800E2DA4: every 16th frame step the running sequences: start the entries whose probability hits
int sd_seq_step(void)
{
    int i;
    u16* p;

    if ((++g_sd->f32A04 & 0xF) != 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        /* the slot's first halfword (its sequence id) read through the slot address: the original forms
           (g_sd + i * 8) + 0x32A08 here, where `.a` gives g_sd + (i * 8 + 0x32A08) */
        if (*(u16*)&g_sd->f32A08[i] != 0) {
            p = sd_seq_by_id[g_sd->f32A08[i].a & 0xFFF];
            snd_seq_run(p + 1, p[0]);
        }
    }
    return 1;
}

// 0x800E2CC0: set up the reverb (command 0x2nnn selects preset nnn) and register it as the AUX A callback
int sd_reverb_setup(int cmd)
{
    SndReverbPreset* r;

    switch (cmd & 0xF000) {
    case 0x2000:
        r = &sd_reverb_presets[cmd & 0xFFF];
        g_sd->reverb.tempDisableFX = r->disable;
        g_sd->reverb.time = r->time;
        g_sd->reverb.preDelay = r->pre_delay;
        g_sd->reverb.damping = r->damping;
        g_sd->reverb.coloration = r->coloration;
        g_sd->reverb.mix = r->mix;
        AXFXReverbStdInit(&g_sd->reverb);
        AXRegisterAuxACallback((void (*)(void*, void*))AXFXReverbStdCallback, &g_sd->reverb);
        break;
    default:
        return 0;
    }
    return 1;
}
}
