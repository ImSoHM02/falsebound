// Konami sound driver, unit 1: 0x800DAF34-0x800DDB3C (docs/sound-splits.md).
// Voice, volume and AX frame callback code. The functions are written in descending address order
// (-inline deferred,auto emits them in reverse source order).
#include <sound/driver_internal.h>

extern "C" {

// 0x800DD3A0: shut the driver down: cancel everything of the three volume classes, wait for the voices, AXQuit
void fn_800DD3A0(void)
{
    int i;
    int busy = 0x40;
    int en;

    en = OSDisableInterrupts();
    for (i = 0; i < 32; i++) {
        if (g_sd->event[i].flags & SND_VF_VOL_B) {
            g_sd->event[i].code = 0x270F;
        }
    }
    for (i = 0; i < 6; i++) {
        if (g_sd->req[i].flags & SND_VF_VOL_B) {
            g_sd->req[i].pending = 0;
        }
    }
    for (i = 0; i < 64; i++) {
        SndVoice* v = &g_sd->voice[i];
        if (v->flags & SND_VF_VOL_B) {
            fn_800DBBA4(v);
        }
    }
    OSRestoreInterrupts(en);

    en = OSDisableInterrupts();
    for (i = 0; i < 32; i++) {
        if (g_sd->event[i].flags & SND_VF_VOL_A) {
            g_sd->event[i].code = 0x270F;
        }
    }
    for (i = 0; i < 6; i++) {
        if (g_sd->req[i].flags & SND_VF_VOL_A) {
            g_sd->req[i].pending = 0;
        }
    }
    for (i = 0; i < 64; i++) {
        SndVoice* v = &g_sd->voice[i];
        if (v->flags & SND_VF_VOL_A) {
            fn_800DBBA4(v);
        }
    }
    for (i = 0; i < 4; i++) {
        SndSlot08* p = &g_sd->f32A08[i];
        p->a = 0;
        p->b = 0;
    }
    OSRestoreInterrupts(en);

    en = OSDisableInterrupts();
    for (i = 0; i < 32; i++) {
        if (g_sd->event[i].flags & SND_VF_VOL_C) {
            g_sd->event[i].code = 0x270F;
        }
    }
    for (i = 0; i < 6; i++) {
        if (g_sd->req[i].flags & SND_VF_VOL_C) {
            g_sd->req[i].pending = 0;
        }
    }
    for (i = 0; i < 64; i++) {
        SndVoice* v = &g_sd->voice[i];
        if (v->flags & SND_VF_VOL_C) {
            fn_800DBBA4(v);
        }
    }
    OSRestoreInterrupts(en);

    while (busy != 0) {
        busy = 0;
        for (i = 0; i < 64; i++) {
            if (g_sd->voice[i].flags != 0) {
                busy++;
            }
        }
    }
    AXQuit();
}

// 0x800DD9F4: reset a stream record and cancel its queued events
int fn_800DD9F4(int stream)
{
    int i;
    SndStream* s;

    for (i = 0; i < 32; i++) {
        if (g_sd->event[i].stream == stream) {
            g_sd->event[i].code = 0x270F;
        }
    }
    s = &g_sd->stream[stream];
    s->flags = 0;
    s->state = 0;
    s->stop_mask = 0;
    s->timer = 0;
    s->f10 = 0x270F;
    s->f14 = 0;
    s->id = -1;
    s->key = -1;
    s->f3C = 0;
    s->fade[0].cmd = 0;
    s->fade[0].cur = 0;
    s->fade[0].delta = 0;
    s->fade[0].timer = 0;
    s->fade[0].mode = 0;
    s->fade[1].cmd = 0;
    s->fade[1].cur = 0;
    s->fade[1].delta = 0;
    s->fade[1].timer = 0;
    s->fade[1].mode = 0;
    s->fade[2].cmd = 0;
    s->fade[2].cur = 0;
    s->fade[2].delta = 0;
    s->fade[2].timer = 0;
    s->fade[2].mode = 0;
    s->pitch_flags = 0;
    s->pitch_delta = 0;
    s->fA8 = 0;
    s->fAC = 0;
    s->voice[0] = -1;
    s->voice[1] = -1;
    return 1;
}

}
