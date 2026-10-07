// Konami sound driver, unit 7: 0x800E2CC0-0x800E3264 (docs/sound-splits.md).
// Reverb set-up and the timed sound sequences ("jingles": lists of one-shot sounds that start with a probability and a
// random volume / pan). Written in descending address order (-inline deferred,auto emits functions in reverse source
// order).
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

SndReverbPreset lbl_8018E230[2] = {
    { 0, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f },
    { 0, 3.0f, 0.1f, 0.5f, 0.5f, 0.5f },
};

/*
 * Sequence data: u16 header (key), u16 probability of the first entry, then per entry five u16 (sound id 0x9nbb,
 * volume min, volume max, pan min, pan max) followed by the probability of the next entry; 0xFFFF ends the list.
 * lbl_8018E26C is indexed by the low 12 bits of the command for fn_800E2F58 and lbl_8018E270 by the sequence id
 * stored in the slot (each table has a single entry in this game).
 */
u16 lbl_8018E260[4] = { 0x0000, 0x0064, 0xFFFF, 0x0000 };
u16 lbl_8018E268[2] = { 0x0000, 0xFFFF };
u16* lbl_8018E26C[1] = { lbl_8018E260 };
u16* lbl_8018E270[1] = { lbl_8018E268 };

extern "C" {

// 0x800E2F58: start timed sequence `cmd` (0xFnnn): free the slot of the same key (fading its sounds out) and play the entries
int fn_800E2F58(int cmd)
{
    int key;
    u16 w0;
    int i;
    SndSlot08* slot;
    u16* p;
    int en;
    int time;
    int en2;
    int hit;
    int j;
    int prob;
    int ok;
    u16 a;
    u16 b;
    u16 c;
    u16 d;

    en = OSDisableInterrupts();
    if ((u16)cmd <= 0xF000) {
        for (i = 0; i < 4; i++) {
            if (SND_TAIL(SndSlotTail, i, 8)->s.a == 0) {
                slot = &SND_TAIL(SndSlotTail, i, 8)->s;
                break;
            }
        }
        if (i != 4) {
            p = lbl_8018E26C[cmd & 0xFFF];
            key = p[0];
            if (key != 0) {
                time = p[1];
                en2 = OSDisableInterrupts();
                hit = 0;
                for (j = 0; j < 4; j++) {
                    SndSlotRow* t = SND_ROW(SndSlotRow, j, 8);
                    if (t->s.b == key) {
                        t->s.a = 0;
                        t->s.b = 0;
                        hit = 1;
                    }
                }
                if (hit != 0) {
                    for (j = 0; j < 64; j++) {
                        if (g_sd->voice[j].f3C == key) {
                            fn_800E0C4C(g_sd->voice[j].owner, g_sd->voice[j].slot, time, 0, 0x8000);
                        }
                    }
                }
                OSRestoreInterrupts(en2);
            }
            slot->a = cmd;
            slot->b = key;
            prob = p[2];
            p += 3;
            ok = 1;
            while ((u16)prob != 0xFFFF) {
                if (fn_800DC190() < (u16)prob) {
                    w0 = p[0];
                    a = p[1];
                    b = p[2];
                    c = p[3];
                    d = p[4];
                    p += 5;
                    switch (w0 & 0xF000) {
                    case 0x9000:
                        if (fn_800E10BC((w0 >> 8) & 0xF, w0 & 0xFF, 0x10220000, key, w0,
                                        fn_800E16C0(g_sd->group[(w0 >> 8) & 0xF].fade[1].cur) *
                                            ((g_sd->volume_a * 0x3FFF) / 127 *
                                             fn_800E16C0(g_sd->group[(w0 >> 8) & 0xF].fade[0].cur) / 1024) /
                                            1024,
                                        fn_800DC138(a, b), fn_800DC138(c, d)) == 0) {
                            ok = 0;
                            goto done;
                        }
                        break;
                    default:
                        ok = 0;
                        goto done;
                    }
                } else {
                    p += 5;
                }
                prob = *p;
                p += 1;
            }
        } else {
            ok = 0;
        }
    } else {
        ok = 0;
    }
done:
    OSRestoreInterrupts(en);
    return ok;
}

// 0x800E2DA4: every 16th frame step the running sequences: start the entries whose probability hits
int fn_800E2DA4(void)
{
    u16 w0;
    u16* p;
    int key;
    u16 b;
    int i;
    u16 a;
    int prob;
    u16 c;
    u16 d;
    u32 tick;

    tick = g_sd->f32A04 + 1;
    g_sd->f32A04 = tick;
    if ((tick & 0xF) != 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (SND_TAIL(SndSlotTail, i, 8)->s.a == 0) {
            continue;
        }
        p = lbl_8018E270[SND_TAIL(SndSlotTail, i, 8)->s.a & 0xFFF];
        key = p[0];
        prob = p[1];
        p += 2;
        while ((u16)prob != 0xFFFF) {
            if (fn_800DC190() < (u16)prob) {
                w0 = p[0];
                a = p[1];
                b = p[2];
                c = p[3];
                d = p[4];
                p += 5;
                switch (w0 & 0xF000) {
                case 0x9000:
                    if (fn_800E10BC((w0 >> 8) & 0xF, w0 & 0xFF, 0x10220000, key, w0,
                                    fn_800E16C0(g_sd->group[(w0 >> 8) & 0xF].fade[1].cur) *
                                        ((g_sd->volume_a * 0x3FFF) / 127 *
                                         fn_800E16C0(g_sd->group[(w0 >> 8) & 0xF].fade[0].cur) / 1024) /
                                        1024,
                                    fn_800DC138(a, b), fn_800DC138(c, d)) == 0) {
                        goto next;
                    }
                    break;
                default:
                    goto next;
                }
            } else {
                p += 5;
            }
            prob = *p;
            p += 1;
        }
    next:;
    }
    return 1;
}

// 0x800E2CC0: set up the reverb (command 0x2nnn selects preset nnn) and register it as the AUX A callback
int fn_800E2CC0(int cmd)
{
    SndReverbPreset* r;

    switch (cmd & 0xF000) {
    case 0x2000:
        r = &lbl_8018E230[cmd & 0xFFF];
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
