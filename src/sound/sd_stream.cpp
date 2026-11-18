// Konami sound driver, unit 2: 0x800DDB3C-0x800E00AC (docs/sound-splits.md).
// Stream control: pause/resume/stop masks, fades, the sound-effect script interpreter and the stream start requests.
// Written in descending address order (-inline deferred,auto emits functions in reverse source order).
// sd_script_run / sd_script_run_ok take the sound id as a u16 in this unit (driver_internal.h)
#define SND_SCRIPT_U16_ARG
#include <sound/driver_internal.h>

extern "C" {

// Queue a stream start request, or retarget the stream when it already plays the same sound
void sd_stream_request(u16 id, int path, int key, int offset, int stream, u32 mask, u32 flags, u32 fade, int delay, int fade_in_time, int fade_in_volume,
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
                    sd_streams_fade(mask, j, fade_in_time, fade_in_volume, 0x1000, 1);
                    found = 1;
                }
            }
            if (found == 0) {
                if (delay != 0) {
                    st->timer = delay;
                } else {
                    sd_streams_stop(mask);
                }
            }
            st->sound_id = id;
            return;
        }
        if (st->sound_id == id) {
            return;
        }
    }
    if (rq->pending == 0 && st->key == key && (kind & 0x40000000)) {
        if (st->state & 0x80000020) {
            if (delay == 0) {
                sd_streams_stop(1 << stream);
            } else {
                st->timer = delay;
            }
            st->sound_id = id;
            return;
        }
    }
    if (kind == 0x40000000 && delay != 0) {
        kind = 0x80000000;
    }
    if (fade != -1) {
        sd_streams_fade(1 << stream, 0, fade, 0, 0x2000, 1);
    }
    rq->id = id;
    rq->path = path;
    rq->key = key;
    rq->file_offset = offset;
    rq->flags = flags;
    rq->stop_delay = delay;
    rq->fade_in_time = fade_in_time;
    rq->fade_in_volume = fade_in_volume;
    rq->volume1 = vol1;
    rq->volume2 = vol2;
    rq->mask = mask;
    rq->pending = kind;
}

// Start the streams whose requests are pending and whose stream is free
void sd_stream_requests_run(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (g_sd->req[i].pending != 0) {
            SndStreamReq* rq = &g_sd->req[i];
            if (g_sd->stream[i].flags == 0) {
                SndStream* s = &g_sd->stream[i];
                u32 m;
                sd_event_post(i, rq->path, SND_LOAD_START, rq->flags);
                s->flags = rq->flags;
                m = 1 << i;
                s->state = rq->pending | 0x40;
                s->mask = rq->mask;
                s->timer = rq->stop_delay;
                s->id = rq->path;
                s->key = rq->key;
                s->sound_id = rq->id;
                s->file_offset = rq->file_offset;
                s->fade[0].cur = 0x7F;
                s->fade[1].cur = 0x7F;
                s->fade[2].cur = 0x7F;
                s->fade[0].cur = 0;
                sd_streams_fade(m, 0, rq->fade_in_time, rq->fade_in_volume, 0x1000, 1);
                sd_streams_set_volume(m, 1, rq->volume1);
                sd_streams_set_volume(m, 2, rq->volume2);
                rq->pending = 0;
            }
        }
    }
}

// Queue an event for the host; returns 0 when the queue is full
int sd_event_post(int stream, int id, int code, u32 flags)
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
    e->serial = s->fill_chunk;
    s->fill_chunk = GAME_MODU((s->fill_chunk + 1), s->chunk_count);
    g_sd->ev_tail = next;
    return 1;
}

// Frees the lowest-priority, oldest group voice when all 64 voices are in use.
static inline void snd_stream_room(void)
{
    int best;
    SndVoice* w;
    int i;
    u32 pri;
    int count = 0;
    u32 best_age = 0;
    u32 best_pri = 0x1E;

    for (i = 0; i < 64; i++) {
        w = &g_sd->voice[i];
        if (w->flags != 0) {
            count++;
            if (w->flags & SND_VF_GROUP_MASK) {
                pri = w->vpb->priority;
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
        sd_voice_free(&g_sd->voice[best]);
    }
}

// Sets state bit 0x20 on the streams in mask and on their voices.
static inline void snd_stream_mark(u32 mask)
{
    int en = OSDisableInterrupts();
    int i;

    for (i = 0; i < 6; i++) {
        if (mask & 1) {
            SndStream* st = &g_sd->stream[i];
            if (st->flags != 0) {
                st->state |= 0x20;
                g_sd->voice[st->voice[0]].state |= 0x20;
                if (st->flags & SND_SF_STEREO) {
                    g_sd->voice[st->voice[1]].state |= 0x20;
                }
            }
        }
        mask >>= 1;
    }
    OSRestoreInterrupts(en);
}

// Start the stream voice for sound `sound` of stream bank `bank`
int sd_stream_start(int bank, int sound)
{
    AXVPB* vp;
    AXPBADPCM* ad;
    SndSound* snd;
    SndVoice* voice;
    SndStream* s;
    int i;
    int en;
    u32 prev;
    int vi;
    int ok = 1;

    en = OSDisableInterrupts();
    snd_stream_room();
    snd = &g_sd->stream_bank[bank].sound[sound];
    vi = sd_voice_alloc(snd->priority);
    if (vi == -1) {
        OSRestoreInterrupts(en);
        return 0;
    }
    s = &g_sd->stream[bank];
    s->voice[sound] = vi;
    s->pitch = snd->sample_rate;
    voice = &g_sd->voice[vi];
    voice->flags = s->flags;
    voice->state |= 0x80;
    voice->age = 0;
    voice->owner = bank;
    voice->slot = sound;
    voice->excl_class = snd->excl_class;
    voice->mix_vol = snd->volume;
    voice->pan = g_sd->stereo == 0 ? 0x40 : snd->pan;
    voice->span = g_sd->stereo == 0 ? 0x7F : snd->span;
    voice->vol = 0x7F;
    voice->vol_delta = 0;
    voice->sound_id = 0;
    voice->seq_key = 0;
    vp = voice->vpb;
    ad = &vp->pb.adpcm;
    vp->pb.addr.loopFlag = (s->mono != 0) ? (u16)1 : snd->loop_flag;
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
    sd_copy_halfwords(ad->a, snd->coef, 0x10);
    ad->gain = snd->gain;
    ad->pred_scale = snd->pred_scale;
    ad->yn1 = snd->yn1;
    ad->yn2 = snd->yn2;
    vp->pb.adpcmLoop.loop_pred_scale = s->mono != 0 ? 0 : snd->loop_pred_scale;
    vp->pb.adpcmLoop.loop_yn1 = s->mono != 0 ? 0 : snd->loop_yn1;
    vp->pb.adpcmLoop.loop_yn2 = s->mono != 0 ? 0 : snd->loop_yn2;
    vp->pb.mix.vL = (voice->mix_vol * (0x80 - voice->pan) * 4) & 0xFFFC;
    vp->pb.mix.vDeltaL = 0;
    vp->pb.mix.vR = (voice->mix_vol * voice->pan * 4) & 0xFFFC;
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
    vp->pb.mix.vS = voice->span;
    vp->pb.mix.vDeltaS = 0;
    vp->pb.mix.vAuxAS = 0;
    vp->pb.mix.vDeltaAuxAS = 0;
    vp->pb.ve.currentVolume = 0;
    vp->pb.ve.currentDelta = 0;
    vp->pb.mixerCtrl = 3;
    vp->pb.state = 0;
    voice->vpb->sync = 0x16121E;
    prev = s->state & 0xC0000000;
    s->state &= 0x3FFFFFBF;
    s->state |= 0x80;
    g_sd->voice[s->voice[0]].state |= 0x80;
    if (s->flags & SND_SF_STEREO) {
        g_sd->voice[s->voice[1]].state |= 0x80;
    }
    switch ((s32)prev) {
    case 0x40000000:
        sd_streams_stop(s->mask);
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

// Start the sound of stream bank `bank` unless its format cannot be streamed
int sd_stream_start_checked(int bank, int sound)
{
    u16 format = g_sd->stream_bank[bank].sound[sound].format;

    if (format == 0) {
        if (sd_stream_start(bank, sound) == 0) {
            return 0;
        }
    } else if (format == 25 || format == 10) {
        return 0;
    }
    return 1;
}

// Restart the voices of the selected streams that are still playing and not busy (state 0x7F0).
static inline void snd_streams_restart(u32 m)
{
    SndStream* s;
    u32 bit;
    int i;

    bit = 1;
    for (i = 0; i < 6; i++) {
        if (m & bit) {
            s = &g_sd->stream[i];
            if (s->flags == 0 || (s->state & 0x7F0)) {
                m &= ~bit;
            }
        }
        bit <<= 1;
    }
    for (i = 0; i < 6; i++) {
        if (m & 1) {
            s = &g_sd->stream[i];
            SndVoice* voice = &g_sd->voice[s->voice[0]];
            voice->vpb->pb.state = 1;
            voice->vpb->sync |= 4;
            if (s->flags & SND_SF_STEREO) {
                voice = &g_sd->voice[s->voice[1]];
                voice->vpb->pb.state = 1;
                voice->vpb->sync |= 4;
            }
        }
        m >>= 1;
    }
}

// Run one sound script (a -1 terminated list of commands) for event `id`
static inline void fadePitch(u32 mask, s32 time, s32 pitch, u32 bits)
{
    int i;
    int en = OSDisableInterrupts();
    s32 p = pitch; /* the clamped pitch is a local declared after en (numbered above it) */
    int steps;

    if (p < 0x200) {
        p = 0x200;
    }
    if (p > 0x17700) {
        p = 0x17700;
    }
    if (time < 5) {
        time = 5;
    }
    steps = time / 5;
    for (i = 0; i < 6; i++) {
        if (mask & 1) {
            if (g_sd->stream[i].flags != 0) {
                SndStream* st = &g_sd->stream[i];
                u32 fade_bits = bits & 0xF0000;
                st->pitch_flags &= ~0xF0000;
                st->pitch_flags |= fade_bits;
                st->pitch_target = p;
                st->pitch_fixed = st->pitch << 8;
                st->pitch_delta = ((p - st->pitch) << 8) / steps;
                if (st->pitch_delta == 0) {
                    sd_fade_finish(SND_VF_STREAM_MASK, i, 0, fade_bits);
                }
            }
        }
        mask >>= 1;
    }
    OSRestoreInterrupts(en);
}

// Resumes the paused streams in mask (-1: every paused stream) and restarts them.
static inline void resumePaused(u32 mask)
{
    int en = OSDisableInterrupts();
    int i;
    SndStream* s;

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
                s = &g_sd->stream[i];
                if (s->flags != 0) {
                    s->state &= ~0x10;
                    g_sd->voice[s->voice[0]].state &= ~0x10;
                    g_sd->voice[s->voice[1]].state &= ~0x10;
                }
            }
            m >>= 1;
        }
    }
    snd_streams_restart(mask);
    OSRestoreInterrupts(en);
}

extern u32 sd_str_header[];
extern u32* sd_event_scripts[];

// The script commands (word, then operands; times in ms, 5 ms per step; masks select streams 0-5):
//   1 mask            the stream mask of the following starts (0 at first: the first start sets 1 << its stream)
//   2 / 6 key stream fade delay in_time in_vol   start str.pac entry `key` on `stream` (request kind 0x40000000 /
//                     0x80000000); fade != -1 first fades the stream's sound out over `fade` and stops it; delay != 0
//                     stops the stream after `delay`; fade slot 0 rises to in_vol over in_time; slots 1 and 2 start
//                     at the levels command 32 set
//   4 16 mask slot time vol / 4 17 mask time pitch       volume / pitch ramp, then pause the streams
//   5 (same operands)  resume the mask's script-paused streams (-1: all), then the same ramps without the pause
//   7 mask            stop the streams
//   16 mask slot time vol type   volume ramp of fade slot `slot`; type 2 or 8 plain, 3 then stop, 4 then pause
//   17 mask time pitch type      pitch ramp (pitch clamped 0x200..0x17700), the same types
//   32 mask which vol  set start level 1 (which 1) or 2 (which 2) of the mask's streams for later starts
//   33 mask slot vol   set fade slot `slot` of the playing streams at once
//   -1                end
// Other words in -1..33 (the jump table's range) and outside it do nothing and take no operands. A bad sub-command or
// type makes the result 0.
int sd_script_run(u16 arg, int id)
{
    int vol1[6];
    int vol2[6];
    u32* p;
    u32 mask;
    u32 m;
    int type;
    int val;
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
    p = sd_event_scripts[id & 0xFFFF];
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
            int fade_in_time = p[4];
            int fade_in_volume = p[5];
            p += 6;
            if (mask == 0) {
                mask = 1 << slot;
            }
            sd_stream_request(arg, sd_path_entry("/sd_strm/", "str.pac"), key, sd_str_header[key], slot, mask, flags, fade, delay, fade_in_time,
                        fade_in_volume, vol1[slot], vol2[slot], 0x40000000);
            break;
        }
        case 4: {
            u32 op = p[0];
            m = p[1];
            p += 2;
            switch (op) {
            case 16:
                {
                    int slot = p[0];
                    int fade_time = p[1];
                    int vol = p[2];
                    p += 3;
                    sd_streams_fade(m, slot, fade_time, vol, 0x4000, 2);
                }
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
            m = p[1];
            p += 2;
            resumePaused(p[-1]); /* the mask word read again: the helper tests its own copy */
            switch (op) {
            case 16:
                {
                    int slot = p[0];
                    int fade_time = p[1];
                    int vol = p[2];
                    p += 3;
                    sd_streams_fade(m, slot, fade_time, vol, 0x1000, 1);
                }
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
            int fade_in_time = p[4];
            int fade_in_volume = p[5];
            p += 6;
            if (mask == 0) {
                mask = 1 << slot;
            }
            sd_stream_request(arg, sd_path_entry("/sd_strm/", "str.pac"), key, sd_str_header[key], slot, mask, flags, fade, delay, fade_in_time,
                        fade_in_volume, vol1[slot], vol2[slot], 0x80000000);
            break;
        }
        case 7: {
            m = *p++;
            sd_streams_stop(m);
            break;
        }
        case 16: {
            u32 fade_mask = p[0];
            int fade_slot = p[1];
            int fade_time = p[2];
            int fade_vol = p[3];
            type = p[4];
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
            sd_streams_fade(fade_mask, fade_slot, fade_time, fade_vol, cmd, 2);
            break;
        }
        case 17: {
            m = p[0];
            time = p[1];
            pitch = p[2];
            type = p[3];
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
            m = p[0];
            type = p[1];
            val = p[2];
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
            m = p[0];
            int slot = p[1];
            int vol = p[2];
            p += 3;
            sd_streams_set_volume(m, slot, vol);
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

// Run a sound script and report whether it ran
int sd_script_run_ok(u16 arg, int id)
{
    return sd_script_run(arg, id) != 0;
}

// Place stream `stream` in ARAM at `offset` (relative to the AR base address)
int sd_stream_place(int stream, int offset, int size)
{
    SndStream* s = &g_sd->stream[stream];

    s->aram_addr = offset + ARGetBaseAddress();
    s->aram_size = size;
    return s->aram_addr;
}

// Set the volume of fade `slot` of the selected streams and push it to their voices
int sd_streams_set_volume(u32 mask, int slot, int volume)
{
    SndStream* s;
    SndVoice* voice;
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
                        voice = &g_sd->voice[s->voice[j]];
                        if (voice->vpb != 0) {
                            AXPBVE ve;
                            ve.currentVolume = (master * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(s->flags, i)) / 1024 *
                                               sd_volume_curve(voice->vol) / 1024;
                            ve.currentDelta = 0;
                            AXSetVoiceVe(voice->vpb, &ve);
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

// Start a fade of slot `slot` of the selected streams to `volume` over `time`; mode 1 linear, 2 timed
int sd_streams_fade(u32 mask, int slot, int time, int volume, u32 cmd, int mode)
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
        int steps = time / 5;
        for (i = 0; i < 6; i++) {
            if (mask & 1) {
                if (g_sd->stream[i].flags != 0) {
                    SndFade* f = &g_sd->stream[i].fade[slot];
                    u32 fade_bits = cmd & 0xF000;
                    f->cmd &= ~0xF000;
                    f->cmd |= fade_bits;
                    f->target = volume;
                    f->fixed = f->cur << 16;
                    f->delta = ((volume - f->cur) << 16) / steps;
                    f->mode = mode;
                    switch (mode) {
                    case 1:
                        f->timer = 0;
                        if (f->delta == 0 && sd_fade_finish(SND_VF_STREAM_MASK, i, slot, fade_bits) == 0) {
                            ok = 0;
                        }
                        break;
                    case 2:
                        f->timer = steps;
                        if (f->timer == 0 && sd_fade_finish(SND_VF_STREAM_MASK, i, slot, fade_bits) == 0) {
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

// Stop the selected streams (fade out is the caller's business)
int sd_streams_stop(u32 mask)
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
        snd_streams_restart(mask);
    }
    OSRestoreInterrupts(en);
    return ok;
}

// Pause the selected streams (flag 0x200, the driver's own pause)
int sd_streams_pause(u32 mask)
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
                    SndVoice* voice = &g_sd->voice[s->voice[0]];
                    voice->state |= 0x200;
                    voice->vpb->pb.state = 0;
                    voice->vpb->sync |= 4;
                    if (s->flags & SND_SF_STEREO) {
                        voice = &g_sd->voice[s->voice[1]];
                        voice->state |= 0x200;
                        voice->vpb->pb.state = 0;
                        voice->vpb->sync |= 4;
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

// Resume the streams paused by sd_streams_pause
int sd_streams_resume(u32 mask)
{
    int ok = 1;
    int i;
    SndStream* s;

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
                s = &g_sd->stream[i];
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
    snd_streams_restart(mask);
    return ok;
}

// Is sound `id` loaded far enough to play (all its streams buffered)?
int sd_sound_ready(u16 id)
{
    int i;
    u32 m;

    for (i = 0; i < 6; i++) {
        if (g_sd->stream[i].sound_id == id) {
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
                if (s->read_offset < s->aram_size) {
                    return 0;
                }
            } else {
                if (s->read_offset < ((s->end_addr + 0x3F) & ~0x3F) / 2) {
                    return 0;
                }
            }
        }
        m >>= 1;
    }
    return 1;
}

// Pause the selected streams (flag 0x10, a pause the script can undo)
int sd_streams_pause_script(u32 mask)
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
                SndVoice* voice;
                s->state |= 0x10;
                voice = &g_sd->voice[s->voice[0]];
                voice->state |= 0x10;
                voice->vpb->pb.state = 0;
                voice->vpb->sync |= 4;
                if (s->flags & SND_SF_STEREO) {
                    voice = &g_sd->voice[s->voice[1]];
                    voice->state |= 0x10;
                    voice->vpb->pb.state = 0;
                    voice->vpb->sync |= 4;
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
