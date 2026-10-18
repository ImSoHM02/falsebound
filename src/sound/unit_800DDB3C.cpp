// Konami sound driver, unit 2: 0x800DDB3C-0x800E00AC (docs/sound-splits.md).
// Stream control: pause/resume/stop masks, fades, the sound-effect script interpreter and the stream start requests.
// Written in descending address order (-inline deferred,auto emits functions in reverse source order).
/* fn_800DEC70 / fn_800DEC44 take the sound id as a u16 in this unit (driver_internal.h) */
#define SND_SCRIPT_U16_ARG
#include <sound/driver_internal.h>

extern "C" {

// 0x800DFEC8: queue a stream start request, or retarget the stream when it already plays the same sound
void fn_800DFEC8(u16 id, int path, int key, int offset, int stream, u32 mask, u32 flags, u32 fade, int delay, int a18, int a1C,
                 int vol1, int vol2, u32 kind)
{
    SndStreamReq* rq = &g_sd->req[stream];
    SndStream* st = &g_sd->stream[stream];
    int j;
    int found = 0;

    if (rq->pending == 0 && st->key == key) {
        if (kind & 0x40000000) {
            for (j = 0; j < 3; j++) {
                if (st->fade[j].cmd & 0x2000) {
                    fn_800DE6C8(mask, j, a18, a1C, 0x1000, 1);
                    found = 1;
                }
            }
            if (found == 0) {
                if (delay != 0) {
                    st->timer = delay;
                } else {
                    fn_800DE348(mask);
                }
            }
            st->f14 = id;
            return;
        }
        if (st->f14 == id) {
            return;
        }
    }
    if (rq->pending == 0 && st->key == key && (kind & 0x40000000)) {
        if (st->state & 0x80000020) {
            if (delay == 0) {
                fn_800DE348(1 << stream);
            } else {
                st->timer = delay;
            }
            st->f14 = id;
            return;
        }
    }
    if (kind == 0x40000000 && delay != 0) {
        kind = 0x80000000;
    }
    if (fade != -1) {
        fn_800DE6C8(1 << stream, 0, fade, 0, 0x2000, 1);
    }
    rq->id = id;
    rq->path = path;
    rq->key = key;
    rq->f0C = offset;
    rq->flags = flags;
    rq->arg14 = delay;
    rq->arg18 = a18;
    rq->arg1C = a1C;
    rq->arg20 = vol1;
    rq->arg24 = vol2;
    rq->mask = mask;
    rq->pending = kind;
}

// 0x800DFD28: start the streams whose requests are pending and whose stream is free
void fn_800DFD28(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        SndStreamReq* rq = &g_sd->req[i];
        if (rq->pending != 0) {
            SndStream* s = &g_sd->stream[i];
            if (s->flags == 0) {
                u32 m;
                fn_800DFC90(i, rq->path, 0xA, rq->flags);
                m = 1 << i;
                s->flags = rq->flags;
                s->state = rq->pending | 0x40;
                s->mask = rq->mask;
                s->timer = rq->arg14;
                s->id = rq->path;
                s->key = rq->key;
                s->f14 = rq->id;
                s->fB8 = rq->f0C;
                s->fade[0].cur = 0x7F;
                s->fade[1].cur = 0x7F;
                s->fade[2].cur = 0x7F;
                s->fade[0].cur = 0;
                fn_800DE6C8(m, 0, rq->arg18, rq->arg1C, 0x1000, 1);
                fn_800DE948(m, 1, rq->arg20);
                fn_800DE948(m, 2, rq->arg24);
                rq->pending = 0;
            }
        }
    }
}

// 0x800DFC90: queue an event for the host; returns 0 when the queue is full
int fn_800DFC90(int stream, int id, int code, u32 flags)
{
    u32 tail = g_sd->ev_tail;
    u32 next = (tail + 1) & 0x1F;
    SndEvent* e;
    SndStream* s;

    if (g_sd->ev_head == next) {
        return 0;
    }
    s = &g_sd->stream[stream];
    e = &g_sd->event[tail];
    e->stream = stream;
    e->id = id;
    e->code = code;
    e->flags = flags;
    e->serial = s->f3C;
    s->f3C = GAME_MODU((s->f3C + 1), s->f30);
    g_sd->ev_tail = next;
    return 1;
}

static inline void snd_stream_room(void)
{
    u32 best_pri = 0x1E;
    int best;
    int i;
    int count = 0;
    u32 best_age;
    best_age = 0;

    for (i = 0; i < 64; i++) {
        SndVoice* w = &g_sd->voice[i];
        if (w->flags != 0) {
            count++;
            if (w->flags & SND_VF_GROUP_MASK) {
                u32 pri = w->vpb->priority;
                if (best_pri > pri) {
                    best_age = w->age;
                    best = i;
                    best_pri = pri;
                } else if (best_pri == pri) {
                    if (best_age <= w->age) {
                        best = i;
                        best_age = w->age;
                    }
                }
            }
        }
    }
    if (count >= 0x40) {
        fn_800DBDB0(&g_sd->voice[best]);
    }
}

static inline void snd_stream_mark(u32 mask)
{
    int en = OSDisableInterrupts();
    int i;

    for (i = 0; i < 6; i++) {
        if (mask & 1) {
            SndStream* t = &g_sd->stream[i];
            if (t->flags != 0) {
                t->state |= 0x20;
                g_sd->voice[t->voice[0]].state |= 0x20;
                if (t->flags & 0x20000000) {
                    g_sd->voice[t->voice[1]].state |= 0x20;
                }
            }
        }
        mask >>= 1;
    }
    OSRestoreInterrupts(en);
}

// 0x800DF6F8: start the stream voice for sound `sound` of stream bank `bank`
int fn_800DF6F8(int bank, int sound)
{
    AXVPB* vp;
    AXPBADPCM* ad;
    SndSound* snd;
    SndVoice* v;
    SndStream* s;
    int i;
    int en;
    u32 prev;
    int vi;
    int ok;
    ok = 1;

    en = OSDisableInterrupts();
    snd_stream_room();
    snd = &g_sd->stream_bank[bank].sound[sound];
    vi = fn_800DBE44(snd->priority);
    if (vi == -1) {
        OSRestoreInterrupts(en);
        return 0;
    }
    s = &g_sd->stream[bank];
    s->voice[sound] = vi;
    s->pitch = snd->sample_rate;
    v = &g_sd->voice[vi];
    v->flags = s->flags;
    v->state |= 0x80;
    v->age = 0;
    v->owner = bank;
    v->slot = sound;
    v->f18 = snd->f4A;
    v->mix_vol = snd->volume;
    v->pan = g_sd->stereo == 0 ? 0x40 : snd->pan;
    v->span = g_sd->stereo == 0 ? 0x7F : snd->span;
    v->vol = 0x7F;
    v->vol_delta = 0;
    v->f38 = 0;
    v->f3C = 0;
    vp = v->vpb;
    ad = &vp->pb.adpcm;
    vp->pb.addr.loopFlag = s->mono != 0 ? 1 : snd->loop_flag;
    vp->pb.addr.format = snd->format;
    vp->pb.addr.loopAddressHi = s->loop_hi >> 16;
    vp->pb.addr.loopAddressLo = s->loop_hi;
    vp->pb.addr.endAddressHi = s->loop_end >> 16;
    vp->pb.addr.endAddressLo = s->loop_end;
    vp->pb.addr.currentAddressHi = s->pos >> 16;
    vp->pb.addr.currentAddressLo = s->pos;
    vp->pb.src.ratioHi = (u32)(s->pitch << 16) / 2097152000;
    vp->pb.src.ratioLo = (u32)(s->pitch << 16) / 32000;
    vp->pb.src.currentAddressFrac = 0;
    vp->pb.src.last_samples[0] = 0;
    vp->pb.src.last_samples[1] = 0;
    vp->pb.src.last_samples[2] = 0;
    vp->pb.src.last_samples[3] = 0;
    vp->pb.type = s->mono != 0;
    fn_800E24EC(ad->a, snd->coef, 0x10);
    ad->gain = snd->gain;
    ad->pred_scale = snd->pred_scale;
    ad->yn1 = snd->yn1;
    ad->yn2 = snd->yn2;
    vp->pb.adpcmLoop.loop_pred_scale = s->mono != 0 ? 0 : snd->loop_pred_scale;
    vp->pb.adpcmLoop.loop_yn1 = s->mono != 0 ? 0 : snd->loop_yn1;
    vp->pb.adpcmLoop.loop_yn2 = s->mono != 0 ? 0 : snd->loop_yn2;
    vp->pb.mix.vL = (v->mix_vol * (0x80 - v->pan) * 4) & 0xFFFC;
    vp->pb.mix.vDeltaL = 0;
    vp->pb.mix.vR = (v->mix_vol * v->pan * 4) & 0xFFFC;
    vp->pb.mix.vDeltaR = 0;
    vp->pb.mix.vAuxAL = 0;
    vp->pb.mix.vDeltaAuxAL = 0;
    vp->pb.mix.vAuxAR = 0;
    vp->pb.mix.vDeltaAuxAR = 0;
    vp->pb.mix.vAuxBL = 0;
    vp->pb.mix.vDeltaAuxBL = 0;
    vp->pb.mix.vAuxBR = 0;
    vp->pb.mix.vDeltaAuxBR = 0;
    vp->pb.mix.vAuxBS = 0;
    vp->pb.mix.vDeltaAuxBS = 0;
    vp->pb.mix.vS = v->span;
    vp->pb.mix.vDeltaS = 0;
    vp->pb.mix.vAuxAS = 0;
    vp->pb.mix.vDeltaAuxAS = 0;
    vp->pb.ve.currentVolume = 0;
    vp->pb.ve.currentDelta = 0;
    vp->pb.mixerCtrl = 3;
    vp->pb.state = 0;
    v->vpb->sync = 0x16121E;
    prev = s->state & 0xC0000000;
    s->state &= 0x3FFFFFBF;
    s->state |= 0x80;
    g_sd->voice[s->voice[0]].state |= 0x80;
    if (s->flags & 0x20000000) {
        g_sd->voice[s->voice[1]].state |= 0x80;
    }
    switch ((s32)prev) {
    case 0x40000000:
        fn_800DE348(s->mask);
        break;
    case (s32)0x80000000:
        snd_stream_mark(1 << bank);
        break;
    default:
        ok = 0;
        break;
    }
    OSRestoreInterrupts(en);
    return ok;
}

// 0x800DF684: start the sound of stream bank `bank` unless its format cannot be streamed
int fn_800DF684(int bank, int sound)
{
    u16 format = g_sd->stream_bank[bank].sound[sound].format;

    if (format == 0) {
        if (fn_800DF6F8(bank, sound) == 0) {
            return 0;
        }
    } else if (format == 25 || format == 10) {
        return 0;
    }
    return 1;
}

// 0x800DEC70: run one sound script (a -1 terminated list of commands) for event `id`
static inline void fadePitch(u32 mask, int time, int pitch, u32 bits)
{
    int en = OSDisableInterrupts();
    int i;
    int steps;

    if (pitch < 0x200) {
        pitch = 0x200;
    }
    if (pitch > 0x17700) {
        pitch = 0x17700;
    }
    if (time < 5) {
        time = 5;
    }
    bits &= 0xF0000;
    steps = time / 5;
    for (i = 0; i < 6; i++) {
        if (mask & 1) {
            SndStreamTail* t = SND_TAIL(SndStreamTail, i, 0xEC);
            if (t->s.flags != 0) {
                t->s.pitch_flags &= ~0xF0000;
                t->s.pitch_flags |= bits;
                t->s.pitch_target = pitch;
                t->s.pitch_fixed = t->s.pitch << 8;
                t->s.pitch_delta = ((pitch - t->s.pitch) << 8) / steps;
                if (t->s.pitch_delta == 0) {
                    fn_800DB604(SND_VF_STREAM_MASK, i, 0, bits);
                }
            }
        }
        mask >>= 1;
    }
    OSRestoreInterrupts(en);
}

static inline void resumePaused(u32 mask)
{
    int en = OSDisableInterrupts();
    int i;
    int j;
    u32 bit;

    if (mask == -1) {
        mask = 0;
        for (i = 5; i >= 0; i--) {
            mask <<= 1;
            if (g_sd->stream[i].flags != 0 && (g_sd->stream[i].state & 0x10)) {
                mask |= 1;
            }
        }
    }
    {
        u32 m = mask;
        for (i = 0; i < 6; i++) {
            if (m & 1) {
                SndStream* s = &g_sd->stream[i];
                if (s->flags != 0) {
                    s->state &= ~0x10;
                    g_sd->voice[s->voice[0]].state &= ~0x10;
                    g_sd->voice[s->voice[1]].state &= ~0x10;
                }
            }
            m >>= 1;
        }
    }
    bit = 1;
    for (j = 0; j < 6; j++) {
        if ((mask & bit) && (g_sd->stream[j].flags == 0 || (g_sd->stream[j].state & 0x7F0))) {
            mask &= ~bit;
        }
        bit <<= 1;
    }
    for (i = 0; i < 6; i++) {
        if (mask & 1) {
            SndStream* s = &g_sd->stream[i];
            AXVPB* vp = g_sd->voice[s->voice[0]].vpb;
            vp->pb.state = 1;
            vp->sync |= 4;
            if (s->flags & 0x20000000) {
                vp = g_sd->voice[s->voice[1]].vpb;
                vp->pb.state = 1;
                vp->sync |= 4;
            }
        }
        mask >>= 1;
    }
    OSRestoreInterrupts(en);
}

extern u32 lbl_801D15A0[];
extern u32* lbl_8018E118[];

int fn_800DEC70(u16 arg, int id)
{
    int vol1[6];
    int vol2[6];
    u32* p;
    u32 mask;
    int ok;
    int done;
    u32 flags;
    int en;
    int i;
    int time;
    int pitch;

    en = OSDisableInterrupts();
    for (i = 0; i < 6; i++) {
        vol1[i] = 0x7F;
        vol2[i] = 0x7F;
    }
    p = lbl_8018E118[id & 0xFFFF];
    flags = (id & 0x70000) | 0x80000;
    mask = 0;
    ok = 1;
    done = 0;
    while (done == 0) {
        switch (*p++) {
        case 1:
            mask = *p++;
            break;
        case 2: {
            u32 key = p[0];
            u32 slot = p[1];
            int fade = p[2];
            int delay = p[3];
            int a18 = p[4];
            int a1C = p[5];
            p += 6;
            if (mask == 0) {
                mask = 1 << slot;
            }
            fn_800DFEC8(arg, fn_800DC054("/sd_strm/", "str.pac"), key, lbl_801D15A0[key], slot, mask, flags, fade, delay, a18,
                        a1C, vol1[slot], vol2[slot], 0x40000000);
            break;
        }
        case 4: {
            u32 op = p[0];
            u32 m = p[1];
            p += 2;
            switch (op) {
            case 16:
                fn_800DE6C8(m, p[0], p[1], p[2], 0x4000, 2);
                p += 3;
                break;
            case 17:
                time = p[0];
                pitch = p[1];
                p += 2;
                fadePitch(m, time, pitch, 0x40000);
                break;
            default:
                ok = 0;
                break;
            }
            break;
        }
        case 5: {
            u32 op = p[0];
            u32 m = p[1];
            p += 2;
            resumePaused(m);
            switch (op) {
            case 16:
                fn_800DE6C8(m, p[0], p[1], p[2], 0x1000, 1);
                p += 3;
                break;
            case 17:
                time = p[0];
                pitch = p[1];
                p += 2;
                fadePitch(m, time, pitch, 0x10000);
                break;
            default:
                ok = 0;
                break;
            }
            break;
        }
        case 6: {
            u32 key = p[0];
            u32 slot = p[1];
            int fade = p[2];
            int delay = p[3];
            int a18 = p[4];
            int a1C = p[5];
            p += 6;
            if (mask == 0) {
                mask = 1 << slot;
            }
            fn_800DFEC8(arg, fn_800DC054("/sd_strm/", "str.pac"), key, lbl_801D15A0[key], slot, mask, flags, fade, delay, a18,
                        a1C, vol1[slot], vol2[slot], 0x80000000);
            break;
        }
        case 7: {
            u32 m = *p++;
            fn_800DE348(m);
            break;
        }
        case 16: {
            u32 a = p[0];
            int b = p[1];
            int c = p[2];
            int d = p[3];
            int type = p[4];
            u32 cmd;
            p += 5;
            switch (type) {
            case 2:
            case 8:
                cmd = 0x1000;
                break;
            case 3:
                cmd = 0x2000;
                break;
            case 4:
                cmd = 0x4000;
                break;
            default:
                cmd = 0;
                ok = 0;
                break;
            }
            fn_800DE6C8(a, b, c, d, cmd, 2);
            break;
        }
        case 17: {
            u32 m = p[0];
            time = p[1];
            pitch = p[2];
            int type = p[3];
            u32 bits;
            p += 4;
            switch (type) {
            case 2:
            case 8:
                bits = 0x10000;
                break;
            case 3:
                bits = 0x20000;
                break;
            case 4:
                bits = 0x40000;
                break;
            default:
                bits = 0;
                ok = 0;
                break;
            }
            fadePitch(m, time, pitch, bits);
            break;
        }
        case 32: {
            u32 m = p[0];
            int type = p[1];
            int val = p[2];
            p += 3;
            for (i = 0; i < 6; i++) {
                if (m & 1) {
                    switch (type) {
                    case 1:
                        vol1[i] = val;
                        break;
                    case 2:
                        vol2[i] = val;
                        break;
                    }
                }
                m >>= 1;
            }
            break;
        }
        case 33: {
            u32 m = p[0];
            int slot = p[1];
            int vol = p[2];
            p += 3;
            fn_800DE948(m, slot, vol);
            break;
        }
        case -1:
            done = 1;
            break;
        }
    }
    OSRestoreInterrupts(en);
    return ok;
}

// 0x800DEC44: run a sound script and report whether it ran
int fn_800DEC44(u16 arg, int id)
{
    return fn_800DEC70(arg, id) != 0;
}

// 0x800DEBDC: place stream `stream` in ARAM at `offset` (relative to the AR base address)
int fn_800DEBDC(int stream, int offset, int size)
{
    SndStream* s = &g_sd->stream[stream];

    s->aram_addr = offset + ARGetBaseAddress();
    s->aram_size = size;
    return s->aram_addr;
}

// 0x800DE948: set the volume of fade `slot` of the selected streams and push it to their voices
int fn_800DE948(u32 mask, int slot, int volume)
{
    SndStream* s;
    SndVoice* v;
    SndFade* f;
    int master;
    int i;
    int j;
    int ok;
    int en;

    en = OSDisableInterrupts();
    ok = 1;
    if (volume < 0 || volume > 0x7F) {
        ok = 0;
    } else {
        if (mask == -1) {
            mask = 0;
            for (i = 5; i >= 0; i--) {
                mask <<= 1;
                if (g_sd->stream[i].flags != 0) {
                    mask |= 1;
                }
            }
        }
        for (i = 0; i < 6; i++) {
            if (mask & 1) {
                if (g_sd->stream[i].flags != 0) {
                    s = &g_sd->stream[i];
                    f = &s->fade[slot];
                    f->cur = volume;
                    f->delta = 0;
                    switch (s->flags & SND_VF_VOL_MASK) {
                    case SND_VF_VOL_B:
                        master = g_sd->volume_b;
                        break;
                    case SND_VF_VOL_A:
                        master = g_sd->volume_a;
                        break;
                    case SND_VF_VOL_C:
                        master = g_sd->volume_c;
                        break;
                    }
                    for (j = 0; j < 2; j++) {
                        v = &g_sd->voice[s->voice[j]];
                        if (v->vpb != 0) {
                            AXPBVE ve;
                            ve.currentVolume = (master * 0x3FFF) / 127 * fn_800E16C0(fn_800DB8A0(s->flags, i)) / 1024 *
                                               fn_800E16C0(v->vol) / 1024;
                            ve.currentDelta = 0;
                            AXSetVoiceVe(v->vpb, &ve);
                        }
                    }
                }
            }
            mask >>= 1;
        }
    }
    OSRestoreInterrupts(en);
    return ok;
}

// 0x800DE6C8: start a fade of slot `slot` of the selected streams to `volume` over `time`; mode 1 linear, 2 timed
int fn_800DE6C8(u32 mask, int slot, int time, int volume, u32 cmd, int mode)
{
    int ok;
    int i;
    int en = OSDisableInterrupts();

    ok = 1;
    if (mask == -1) {
        mask = 0;
        for (i = 5; i >= 0; i--) {
            mask <<= 1;
            if (g_sd->stream[i].flags != 0) {
                mask |= 1;
            }
        }
    }
    if (volume < 0 || volume > 0x7F) {
        ok = 0;
    }
    if (!(mode & 3)) {
        ok = 0;
    }
    if (time < 5) {
        time = 5;
    }
    if (ok != 0) {
        u32 c = cmd & 0xF000;
        int steps = time / 5;
        for (i = 0; i < 6; i++) {
            if (mask & 1) {
                if (g_sd->stream[i].flags != 0) {
                    SndFade* f = &g_sd->stream[i].fade[slot];
                    f->cmd &= ~0xF000;
                    f->cmd |= c;
                    f->target = volume;
                    f->fixed = f->cur << 16;
                    f->delta = ((volume - f->cur) << 16) / steps;
                    f->mode = mode;
                    switch (mode) {
                    case 1:
                        f->timer = 0;
                        if (f->delta == 0 && fn_800DB604(SND_VF_STREAM_MASK, i, slot, c) == 0) {
                            ok = 0;
                        }
                        break;
                    case 2:
                        f->timer = steps;
                        if (f->timer == 0 && fn_800DB604(SND_VF_STREAM_MASK, i, slot, c) == 0) {
                            ok = 0;
                        }
                        break;
                    default:
                        ok = 0;
                        break;
                    }
                }
            }
            mask >>= 1;
        }
    }
    OSRestoreInterrupts(en);
    return ok;
}

// 0x800DE348: stop the selected streams (fade out is the caller's business)
int fn_800DE348(u32 mask)
{
    int ok = 1;
    int en = OSDisableInterrupts();
    u32 m;
    int i;
    u32 bit;

    m = mask;
    for (i = 0; i < 6; i++) {
        if (m & 1) {
            SndStream* s = &g_sd->stream[i];
            if (s->flags != 0) {
                if (s->state & 0x80000000) {
                    ok = 0;
                    s->state &= 0x7FFFFFFF;
                    s->state |= 0x40000000;
                } else if (!(s->state & 0x80) || s->timer != 0) {
                    ok = 0;
                }
                s->state &= ~0x20;
                g_sd->voice[s->voice[0]].state &= ~0x20;
                g_sd->voice[s->voice[1]].state &= ~0x20;
            } else {
                ok = 0;
            }
        }
        m >>= 1;
    }
    if (ok != 0) {
        m = mask;
        for (i = 0; i < 6; i++) {
            if (m & 1) {
                SndStream* s = &g_sd->stream[i];
                s->state &= ~0x80;
                g_sd->voice[s->voice[0]].state &= ~0x80;
                g_sd->voice[s->voice[1]].state &= ~0x80;
            }
            m >>= 1;
        }
        m = mask;
        bit = 1;
        for (i = 0; i < 6; i++) {
            if ((m & bit) && (g_sd->stream[i].flags == 0 || (g_sd->stream[i].state & 0x7F0))) {
                m &= ~bit;
            }
            bit <<= 1;
        }
        for (i = 0; i < 6; i++) {
            if (m & 1) {
                SndStream* s = &g_sd->stream[i];
                SndVoice* v = &g_sd->voice[s->voice[0]];
                v->vpb->pb.state = 1;
                v->vpb->sync |= 4;
                if (s->flags & 0x20000000) {
                    v = &g_sd->voice[s->voice[1]];
                    v->vpb->pb.state = 1;
                    v->vpb->sync |= 4;
                }
            }
            m >>= 1;
        }
    }
    OSRestoreInterrupts(en);
    return ok;
}

// 0x800DE190: pause the selected streams (flag 0x200, the driver's own pause)
int fn_800DE190(u32 mask)
{
    int ok = 1;
    int i;

    if (mask == -1) {
        mask = 0;
        for (i = 5; i >= 0; i--) {
            mask <<= 1;
            if (g_sd->stream[i].flags != 0) {
                mask |= 1;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (mask & 1) {
            SndStream* s = &g_sd->stream[i];
            if (s->flags != 0) {
                s->state |= 0x200;
                if (s->voice[0] != -1) {
                    SndVoice* v = &g_sd->voice[s->voice[0]];
                    v->state |= 0x200;
                    v->vpb->pb.state = 0;
                    v->vpb->sync |= 4;
                    if (s->flags & 0x20000000) {
                        v = &g_sd->voice[s->voice[1]];
                        v->state |= 0x200;
                        v->vpb->pb.state = 0;
                        v->vpb->sync |= 4;
                    }
                }
            } else {
                ok = 0;
            }
        }
        mask >>= 1;
    }
    return ok;
}

// 0x800DDEF0: resume the streams paused by fn_800DE190
int fn_800DDEF0(u32 mask)
{
    int ok = 1;
    int i;
    u32 bit;

    if (mask == -1) {
        mask = 0;
        for (i = 5; i >= 0; i--) {
            mask <<= 1;
            if (g_sd->stream[i].flags != 0 && (g_sd->stream[i].state & 0x200)) {
                mask |= 1;
            }
        }
    }
    {
        u32 m = mask;
        for (i = 0; i < 6; i++) {
            if (m & 1) {
                SndStream* s = &g_sd->stream[i];
                if (s->flags != 0) {
                    s->state &= ~0x200;
                    g_sd->voice[s->voice[0]].state &= ~0x200;
                    g_sd->voice[s->voice[1]].state &= ~0x200;
                } else {
                    ok = 0;
                }
            }
            m >>= 1;
        }
    }
    bit = 1;
    for (i = 0; i < 6; i++) {
        if ((mask & bit) && (g_sd->stream[i].flags == 0 || (g_sd->stream[i].state & 0x7F0))) {
            mask &= ~bit;
        }
        bit <<= 1;
    }
    for (i = 0; i < 6; i++) {
        if (mask & 1) {
            SndStream* s = &g_sd->stream[i];
            SndVoice* v = &g_sd->voice[s->voice[0]];
            v->vpb->pb.state = 1;
            v->vpb->sync |= 4;
            if (s->flags & 0x20000000) {
                v = &g_sd->voice[s->voice[1]];
                v->vpb->pb.state = 1;
                v->vpb->sync |= 4;
            }
        }
        mask >>= 1;
    }
    return ok;
}

// 0x800DDD20: is sound `id` loaded far enough to play (all its streams buffered)?
int fn_800DDD20(u16 id)
{
    int i;
    u32 m;

    for (i = 0; i < 6; i++) {
        if (g_sd->stream[i].f14 == id) {
            break;
        }
    }
    if (i == 6) {
        return 0;
    }
    m = g_sd->stream[i].mask;
    for (i = 0; i < 6; i++) {
        if (m & 1) {
            SndStream* s = &g_sd->stream[i];
            if ((s->state & 0xA0) != 0xA0) {
                return 0;
            }
            if (s->mono != 0) {
                if (s->fB4 < s->aram_size) {
                    return 0;
                }
            } else {
                if (s->fB4 < ((s->fCC + 0x3F) & ~0x3F) / 2) {
                    return 0;
                }
            }
        }
        m >>= 1;
    }
    return 1;
}

// 0x800DDB3C: pause the selected streams (flag 0x10, a pause the script can undo)
int fn_800DDB3C(u32 mask)
{
    int ok = 1;
    int en = OSDisableInterrupts();
    int i;

    if (mask == -1) {
        mask = 0;
        for (i = 5; i >= 0; i--) {
            mask <<= 1;
            if (g_sd->stream[i].flags != 0) {
                mask |= 1;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (mask & 1) {
            SndStream* s = &g_sd->stream[i];
            if (s->flags != 0) {
                SndVoice* v;
                s->state |= 0x10;
                v = &g_sd->voice[s->voice[0]];
                v->state |= 0x10;
                v->vpb->pb.state = 0;
                v->vpb->sync |= 4;
                if (s->flags & 0x20000000) {
                    v = &g_sd->voice[s->voice[1]];
                    v->state |= 0x10;
                    v->vpb->pb.state = 0;
                    v->vpb->sync |= 4;
                }
            } else {
                ok = 0;
            }
        }
        mask >>= 1;
    }
    OSRestoreInterrupts(en);
    return ok;
}

}
