// Konami sound driver, unit 1: 0x800DAF34-0x800DDB3C (docs/sound-splits.md).
// Voice, volume and AX frame callback code. The functions are written in descending address order
// (-inline deferred,auto emits them in reverse source order).
#include <sound/driver_internal.h>

extern "C" {

// 0x800DD9F4: reset a stream record and cancel its queued events
int sd_stream_reset(int stream)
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
    s->mask = 0;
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

// Cancels the events, requests and voices of the volume classes in mask.
static inline void snd_cancel_class(u32 mask)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (g_sd->event[i].flags & mask) {
            g_sd->event[i].code = 0x270F;
        }
    }
    for (i = 0; i < 6; i++) {
        if (g_sd->req[i].flags & mask) {
            g_sd->req[i].pending = 0;
        }
    }
    for (i = 0; i < 64; i++) {
        SndVoice* v = &g_sd->voice[i];
        if (v->flags & mask) {
            sd_voice_stop(v);
        }
    }
}

// 0x800DD3A0: shut the driver down: cancel everything of the three volume classes, wait for the voices, AXQuit
void sd_shutdown(void)
{
    int i;
    int busy = 0x40;
    int en;

    en = OSDisableInterrupts();
    snd_cancel_class(SND_VF_VOL_B);
    OSRestoreInterrupts(en);

    en = OSDisableInterrupts();
    snd_cancel_class(SND_VF_VOL_A);
    for (i = 0; i < 4; i++) {
        SndSlot08* p = &g_sd->f32A08[i];
        p->a = 0;
        p->b = 0;
    }
    OSRestoreInterrupts(en);

    en = OSDisableInterrupts();
    snd_cancel_class(SND_VF_VOL_C);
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

// 0x800DD1F0: ramp the sample rate of the streams (pitch fades)
void sd_update_pitch(void)
{
    SndStream* s;
    int i;
    int j;

    for (i = 0; i < 6; i++) {
        s = &g_sd->stream[i];
        if (s->pitch_delta != 0 && !(s->state & 0x7F0) && s->flags != 0) {
            u16 hi;
            u16 lo;
            s->pitch_fixed += s->pitch_delta;
            if (s->pitch_fixed < 0x20000) {
                s->pitch_fixed = 0x20000;
            } else if (s->pitch_fixed > 0x1770000) {
                s->pitch_fixed = 0x1770000;
            }
            s->pitch = s->pitch_fixed >> 8;
            if ((s->pitch_delta < 0 && s->pitch <= s->pitch_target) || (s->pitch_delta > 0 && s->pitch >= s->pitch_target)) {
                s->pitch = s->pitch_target;
                sd_fade_finish(0x180000, i, 0, s->pitch_flags & SND_VF_VOL_MASK);
            }
            u32 ratio = ((u32)s->pitch << 16) / 32000;
            hi = ratio >> 16;
            lo = ratio;
            for (j = 0; j < 2; j++) {
                int vi = s->voice[j];
                if (vi != -1) {
                    AXVPB* vp = g_sd->voice[vi].vpb;
                    vp->pb.src.ratioHi = hi;
                    vp->pb.src.ratioLo = lo;
                    vp->sync |= 0x80000;
                }
            }
        }
    }
}

// 0x800DC5FC: per-frame voice update: step the group, stream and voice fades, then push the volumes to the AX voices
void sd_update_voices(void)
{
    u32 vmask[2];
    u32 gmask;
    u32 smask;
    int i;
    int k;
    AXPBVE ve;

    gmask = 0;
    smask = 0;
    vmask[0] = 0;
    vmask[1] = 0;
    for (i = 0; i < 8; i++) {
        for (k = 0; k < 3; k++) {
            SndGroup* gr = &g_sd->group[i];
            SndFade* f = &gr->fade[k];
            if (f->delta != 0 && !(gr->flags & 0x7F0)) {
                f->fixed += f->delta;
                if (f->fixed < 0) {
                    f->fixed = 0;
                } else if (f->fixed > 0x7F0000) {
                    f->fixed = 0x7F0000;
                }
                f->cur = f->fixed >> 16;
                if ((f->delta < 0 && f->cur <= f->target) || (f->delta > 0 && f->cur >= f->target)) {
                    f->cur = f->target;
                    sd_fade_finish(SND_VF_GROUP_MASK, i, k, f->cmd & 0xF000);
                }
                gmask |= 1 << i;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        for (k = 0; k < 3; k++) {
            int d;
            SndStream* s = &g_sd->stream[i];
            SndFade* f = &s->fade[k];
            d = f->delta;
            if ((d != 0 || f->timer != 0) && !(s->state & 0x7F0) && s->flags != 0) {
                f->fixed += d;
                if (f->fixed < 0) {
                    f->fixed = 0;
                } else if (f->fixed > 0x7F0000) {
                    f->fixed = 0x7F0000;
                }
                if (f->timer != 0) {
                    f->timer--;
                }
                f->cur = f->fixed >> 16;
                switch (f->mode) {
                case 1:
                    if ((f->delta < 0 && f->cur <= f->target) || (f->delta > 0 && f->cur >= f->target)) {
                        f->cur = f->target;
                        sd_fade_finish(SND_VF_STREAM_MASK, i, k, f->cmd & 0xF000);
                    }
                    break;
                case 2:
                    if (f->timer == 0) {
                        f->cur = f->target;
                        sd_fade_finish(SND_VF_STREAM_MASK, i, k, f->cmd & 0xF000);
                    }
                    break;
                }
                smask |= 1 << i;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        if (g_sd->voice[i].flags != 0) {
            SndVoice* v = &g_sd->voice[i];
            int d = v->vol_delta;
            if (d != 0 && !(v->state & 0x7B1)) {
                v->vol_fixed += d;
                if (v->vol_fixed < 0) {
                    v->vol_fixed = 0;
                } else if (v->vol_fixed > 0x7F0000) {
                    v->vol_fixed = 0x7F0000;
                }
                v->vol = v->vol_fixed >> 16;
                if ((v->vol_delta < 0 && v->vol <= v->vol_target) || (v->vol_delta > 0 && v->vol >= v->vol_target)) {
                    v->vol = v->vol_target;
                    sd_voice_fade_finish(v, v->state & 0x9000);
                }
                vmask[i / 32] |= 1 << (i % 32);
            }
        }
    }
    for (i = 0; i < 64; i++) {
        SndVoice* v = &g_sd->voice[i];
        if (v->flags & SND_VF_GROUP_MASK) {
            if (((vmask[i / 32] >> i) & 1) || ((gmask >> v->owner) & 1)) {
                if (v->vpb != 0) {
                    switch (v->flags & SND_VF_VOL_MASK) {
                    case SND_VF_VOL_B:
                        ve.currentVolume = (g_sd->volume_b * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(v->flags, v->owner)) / 1024 *
                                           sd_volume_curve(v->vol) / 1024;
                        break;
                    case SND_VF_VOL_A:
                        ve.currentVolume = (g_sd->volume_a * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(v->flags, v->owner)) / 1024 *
                                           sd_volume_curve(v->vol) / 1024;
                        break;
                    case SND_VF_VOL_C:
                        ve.currentVolume = (g_sd->volume_c * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(v->flags, v->owner)) / 1024 *
                                           sd_volume_curve(v->vol) / 1024;
                        break;
                    }
                    ve.currentDelta = 0;
                    AXSetVoiceVe(v->vpb, &ve);
                } else {
                    v->flags = 0;
                }
            }
        } else if (v->flags & SND_VF_STREAM_MASK) {
            if ((smask >> v->owner) & 1) {
                if (v->vpb != 0) {
                    switch (v->flags & SND_VF_VOL_MASK) {
                    case SND_VF_VOL_B:
                        ve.currentVolume = (g_sd->volume_b * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(v->flags, v->owner)) / 1024 *
                                           sd_volume_curve(v->vol) / 1024;
                        break;
                    case SND_VF_VOL_A:
                        ve.currentVolume = (g_sd->volume_a * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(v->flags, v->owner)) / 1024 *
                                           sd_volume_curve(v->vol) / 1024;
                        break;
                    case SND_VF_VOL_C:
                        ve.currentVolume = (g_sd->volume_c * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(v->flags, v->owner)) / 1024 *
                                           sd_volume_curve(v->vol) / 1024;
                        break;
                    }
                    ve.currentDelta = 0;
                    AXSetVoiceVe(v->vpb, &ve);
                } else {
                    v->flags = 0;
                }
            }
        }
    }
}

// Ages every voice that is not paused by one tick (saturating).
static inline void snd_age_voices(void)
{
    int i;
    SndVoice* v;

    for (i = 0; i < 64; i++) {
        v = &g_sd->voice[i];
        if (v->flags != 0 && !(v->state & 0x10)) {
            if (~v->age) {
                v->age++;
            }
        }
    }
}

// Counts down the stream timers and stops a stream whose timer runs out.
static inline void snd_stream_timers(void)
{
    int i;
    SndStream* s;

    for (i = 0; i < 6; i++) {
        s = &g_sd->stream[i];
        if (s->timer != 0 && !(s->state & 0x10)) {
            s->timer -= 5;
            if (s->timer <= 0) {
                s->timer = 0;
                sd_streams_stop(s->mask);
            }
        }
    }
}

// Stops voices that reached the end of their ARAM data and frees releasing voices once they are quiet.
static inline void snd_voice_ends(void)
{
    SndVoice* v;
    int i;

    for (i = 0; i < 64; i++) {
        v = &g_sd->voice[i];
        if (v->flags != 0) {
            if (((v->vpb->pb.addr.currentAddressHi << 16) | v->vpb->pb.addr.currentAddressLo) == g_sd->aram_chunk * 2 + 2) {
                sd_voice_stop(v);
            }
            if (v->state & 1) {
                if ((s16)v->vpb->pb.ve.currentVolume < 0x780) {
                    sd_voice_free(v);
                }
            }
        }
    }
}

// Tracks each stream's play position: re-arms the ADPCM loop on a wrap and posts a position event when the block changes.
static inline void snd_stream_pos(void)
{
    SndState* sd;
    SndStream* s;
    int i;

    for (i = 0; i < 6; i++) {
        sd = g_sd;
        s = &sd->stream[i];
        if (s->flags != 0) {
            int vi = s->voice[0];
            if (vi != -1) {
                SndVoice* v = &sd->voice[vi];
                s->pos_prev = s->pos;
                s->pos = (v->vpb->pb.addr.currentAddressHi << 16) | v->vpb->pb.addr.currentAddressLo;
                if (s->pos < s->pos_prev) {
                    AXSetVoiceAdpcmLoop(v->vpb, &s->adpcm_loop);
                    if (s->state & 2) {
                        AXVPB* vp;
                        s->state &= ~2;
                        vp = g_sd->voice[s->voice[0]].vpb;
                        AXSetVoiceLoop(vp, 0);
                        AXSetVoiceLoopAddr(vp, g_sd->aram_chunk * 2 + 2);
                        AXSetVoiceEndAddr(vp, s->end_off + s->aram_addr * 2);
                    }
                }
                s->f38 = GAME_DIVU(((s->pos >> 1) - s->aram_addr), s->f34);
                if (s->f38 != s->f3C && s->fC0 != 0) {
                    sd_event_post(i, s->id, 0x64, s->flags);
                }
            }
        }
    }
}

// 0x800DC1E8: AX frame callback: age the voices, run the stream timers and loops, then the per-frame updates
void sd_ax_callback(void)
{
    snd_age_voices();
    snd_stream_timers();
    snd_voice_ends();
    snd_stream_pos();
    sd_update_pitch();
    sd_update_voices();
    sd_seq_step();
    sd_stream_requests_run();
    if (g_sd->ev_head != g_sd->ev_tail && g_sd->ev_stream == -1) {
        g_sd->ev_stream = g_sd->event[g_sd->ev_head].stream;
        g_sd->stream[g_sd->ev_stream].f10 = g_sd->event[g_sd->ev_head].code;
    } else if (g_sd->f32440 != g_sd->f32444 && g_sd->f32448 == 0) {
        g_sd->f32448 = 1;
    }
    sd_poll();
}

// 0x800DC1D0: srand
void sd_srand(int seed)
{
    g_sd->seed = seed;
}

// 0x800DC190: rand (LCG 214013, 2531011)
int sd_rand(void)
{
    g_sd->seed = g_sd->seed * 0x343FD + 0x269EC3;
    return (g_sd->seed >> 16) & 0x7FFF;
}

// 0x800DC138: random number in [lo, hi]
int sd_rand_range(int lo, int hi)
{
    return lo + GAME_MOD(sd_rand(), ((hi - lo) + 1));
}

// 0x800DC094: A
int sd_aram_used(void)
{
    int base = ARGetBaseAddress();
    int total = g_sd->stream[0].aram_size + 0x640;

    total += g_sd->stream[1].aram_size;
    total += g_sd->stream[2].aram_size;
    total += g_sd->stream[3].aram_size;
    total += g_sd->stream[4].aram_size;
    total += g_sd->stream[5].aram_size;
    total += g_sd->group[0].aram_size;
    total += g_sd->group[1].aram_size;
    total += g_sd->group[2].aram_size;
    total += g_sd->group[3].aram_size;
    total += g_sd->group[4].aram_size;
    total += g_sd->group[5].aram_size;
    total += g_sd->group[6].aram_size;
    total += g_sd->group[7].aram_size;
    return total + base;
}

// 0x800DC054: DVD entry number of dir + name
int sd_path_entry(char* dir, char* name)
{
    char path[0x40];

    sprintf(path, "%s%s", dir, name);
    return DVDConvertPathToEntrynum(path);
}

// 0x800DBE44: take an AX voice and a free slot of the voice table; -1 when the table is full
int sd_voice_alloc(u32 priority)
{
    AXVPB* vpb = AXAcquireVoice(priority, 0, 0);
    int i;

    for (i = 0; i < 64; i++) {
        SndState* b = (SndState*)((char*)g_sd + i * 0x40);
        if (b->voice[0].vpb == vpb) {
            b->voice[0].vpb = 0;
            b->voice[0].flags = 0;
            b->voice[0].state = 0;
        }
    }
    if (i == 64) {
        for (i = 0; i < 64; i++) {
            if (g_sd->voice[i].flags == 0) {
                break;
            }
        }
    }
    if (i == 64) {
        return -1;
    }
    {
        SndVoice* v = &g_sd->voice[i];
        v->vpb = vpb;
        v->flags = 0;
        v->state = 0;
    }
    return i;
}

// 0x800DBDB0: free a voice
int sd_voice_free(SndVoice* v)
{
    if (v->vpb != 0) {
        AXSetVoiceState(v->vpb, 0);
        AXSetVoicePriority(v->vpb, 1);
        v->vpb = 0;
        v->flags = 0;
        v->state = 0;
        v->vol = 0x7F;
        v->vol_delta = 0;
        v->f38 = 0;
        v->f3C = 0;
    } else {
        v->flags = 0;
        v->state = 0;
        v->vol = 0x7F;
        v->vol_delta = 0;
        v->f38 = 0;
        v->f3C = 0;
    }
    return 1;
}

// 0x800DBBA4: stop a voice: free it at once when it is quiet, else fade it out
int sd_voice_stop(SndVoice* v)
{
    int en = OSDisableInterrupts();
    u32 stream = v->flags & SND_VF_STREAM_MASK;

    if (stream != 0 && v->slot != 0) {
        OSRestoreInterrupts(en);
        return 0;
    }
    if (stream != 0) {
        u32* p = &g_sd->stream[v->owner].state; u32 st = *p; int vi = ((int*)p)[8];
        if (vi != -1) {
            SndVoice* o = &g_sd->voice[((int*)p)[8]];
            AXVPB* ov = o->vpb;
            if ((s16)ov->pb.ve.currentVolume < 0x780 || ov->pb.state == 0) {
                sd_voice_free(o);
            } else {
                o->state |= 1;
                AXSetVoiceVeDelta(o->vpb, -0x18);
            }
        }
        sd_stream_reset(v->owner);
    }
    if (v->vpb != 0) {
        AXVPB* vp = v->vpb;
        if ((s16)vp->pb.ve.currentVolume < 0x780 || vp->pb.state == 0 || (v->state & 0x7B0) != 0) {
            sd_voice_free(v);
        } else {
            v->state |= 1;
            AXSetVoiceVeDelta(v->vpb, -0x18);
        }
    }
    OSRestoreInterrupts(en);
    return 1;
}

// 0x800DB9B4: set the output mode: 0 stereo, 1 mono-ish (surround), and refresh every voice's mix
int sd_set_output_mode(int stereo)
{
    int i;

    switch (stereo) {
    case 0:
        AXSetMode(0);
        g_sd->stereo = 0;
        OSSetSoundMode(0);
        break;
    case 1:
        AXSetMode(0);
        g_sd->stereo = 1;
        OSSetSoundMode(1);
        break;
    default:
        return 0;
    }
    for (i = 0; i < 64; i++) {
        if (g_sd->voice[i].flags != 0) {
            SndVoice* v = &g_sd->voice[i];
            SndSound* snd;
            AXPBMIX mix;
            if (v->flags & SND_VF_GROUP_MASK) {
                snd = &g_sd->group_bank[v->owner].sound[v->slot];
            } else {
                snd = &g_sd->stream_bank[v->owner].sound[v->slot];
            }
            v->pan = sd_get_output_mode() == 0 ? 0x40 : snd->pan;
            v->span = sd_get_output_mode() == 0 ? 0x7F : snd->span;
            mix.vL = (v->mix_vol * (0x80 - v->pan) * 4) & 0xFFFC;
            mix.vDeltaL = 0;
            mix.vR = (v->mix_vol * v->pan * 4) & 0xFFFC;
            mix.vDeltaR = 0;
            mix.vAuxAL = 0;
            mix.vDeltaAuxAL = 0;
            mix.vAuxAR = 0;
            mix.vDeltaAuxAR = 0;
            mix.vAuxBL = 0;
            mix.vDeltaAuxBL = 0;
            mix.vAuxBR = 0;
            mix.vDeltaAuxBR = 0;
            mix.vAuxBS = 0;
            mix.vDeltaAuxBS = 0;
            mix.vS = v->span;
            mix.vDeltaS = 0;
            mix.vAuxAS = 0;
            mix.vDeltaAuxAS = 0;
            AXSetVoiceMix(v->vpb, &mix);
        }
    }
    return 1;
}

// 0x800DB99C: output mode (0 stereo/mono, 1 surround)
int sd_get_output_mode(void)
{
    return g_sd->stereo;
}

// 0x800DB978: store two driver settings
void sd_set_voice_limits(int a, int b)
{
    g_sd->f325AC = a;
    g_sd->f325B0 = b;
}

// 0x800DB8A0: the volume a voice owner (group or stream) contributes: the product of its three fades
u32 sd_owner_volume(u32 flags, int owner)
{
    if (flags & SND_VF_GROUP_MASK) {
        SndGroup* g = &g_sd->group[owner];
        int v = g->fade[0].cur;
        v = v * g->fade[1].cur / 127;
        return v * g->fade[2].cur / 127;
    }
    if (flags & SND_VF_STREAM_MASK) {
        int v;
        SndStream* s = &g_sd->stream[owner];
        v = s->fade[0].cur;
        v = v * s->fade[1].cur / 127;
        return v * s->fade[2].cur / 127;
    }
    return 0;
}

// 0x800DB604: finish a fade command (cmd = 0x1000 .. 0x8000 fades, 0x10000 .. 0x80000 pitch/volume class changes)
int sd_fade_finish(u32 kind, int index, int slot, int cmd)
{
    SndStream* s;
    SndGroup* g;
    SndFade* f;

    if (kind & SND_VF_STREAM_MASK) {
        s = &g_sd->stream[index];
        f = &s->fade[slot];
        switch (cmd) {
        case 0x1000:
            f->cmd &= ~0x1000;
            f->delta = 0;
            f->timer = 0;
            break;
        case 0x2000:
        case 0x8000:
            if (s->state & 0xC0000000) {
                sd_stream_reset(index);
            } else {
                sd_voice_stop(&g_sd->voice[s->voice[0]]);
            }
            break;
        case 0x4000:
            sd_streams_pause_script(1 << index);
            f->cmd &= ~0x4000;
            f->delta = 0;
            f->timer = 0;
            break;
        case 0x10000:
            s->pitch_flags &= ~0x10000;
            s->pitch_delta = 0;
            s->fA8 = 0;
            break;
        case 0x20000:
        case 0x80000:
            if (s->state & 0xC0000000) {
                sd_stream_reset(index);
            } else {
                sd_voice_stop(&g_sd->voice[s->voice[0]]);
            }
            break;
        case 0x40000:
            sd_streams_pause_script(1 << index);
            s->pitch_flags &= ~0x40000;
            s->pitch_delta = 0;
            s->fA8 = 0;
            break;
        default:
            return 0;
        }
    } else {
        g = &g_sd->group[index];
        f = &g->fade[slot];
        switch (cmd) {
        case 0x1000:
            f->cmd &= ~0x1000;
            f->delta = 0;
            break;
        case 0x2000:
            sd_group_reset(index);
            break;
        case 0x4000:
            sd_groups_pause_script(1 << index);
            f->cmd &= ~0x4000;
            f->delta = 0;
            break;
        case 0x8000:
            sd_group_stop_voices(index);
            f->cmd &= ~0x8000;
            f->delta = 0;
            break;
        default:
            return 0;
        }
    }
    return 1;
}

// 0x800DB420: set master volume B (0x325B4) and rescale its voices
int sd_set_volume_b(int volume)
{
    SndVoice* v;
    int i;
    int en = OSDisableInterrupts();
    int ok;

    if (volume > 0x7F || volume < 0) {
        ok = 0;
    } else {
        AXPBVE ve;
        ok = 0;
        g_sd->volume_b = volume;
        for (i = 0; i < 64; i++) {
            v = &g_sd->voice[i];
            if ((v->flags & SND_VF_VOL_B) && !(v->state & 1)) {
                ve.currentVolume = (volume * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(v->flags, v->owner)) / 1024 * sd_volume_curve(v->vol) / 1024;
                ve.currentDelta = 0;
                AXSetVoiceVe(g_sd->voice[i].vpb, &ve);
            }
        }
        ok = 1;
    }
    OSRestoreInterrupts(en);
    return ok;
}

// 0x800DB23C: set master volume A (0x325B8) and rescale its voices
int sd_set_volume_a(int volume)
{
    SndVoice* v;
    int i;
    int en = OSDisableInterrupts();
    int ok;

    if (volume > 0x7F || volume < 0) {
        ok = 0;
    } else {
        AXPBVE ve;
        ok = 0;
        g_sd->volume_a = volume;
        for (i = 0; i < 64; i++) {
            v = &g_sd->voice[i];
            if ((v->flags & SND_VF_VOL_A) && !(v->state & 1)) {
                ve.currentVolume = (volume * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(v->flags, v->owner)) / 1024 * sd_volume_curve(v->vol) / 1024;
                ve.currentDelta = 0;
                AXSetVoiceVe(g_sd->voice[i].vpb, &ve);
            }
        }
        ok = 1;
    }
    OSRestoreInterrupts(en);
    return ok;
}

// 0x800DB058: set master volume C (0x325BC) and rescale its voices
int sd_set_volume_c(int volume)
{
    SndVoice* v;
    int i;
    int en = OSDisableInterrupts();
    int ok;

    if (volume > 0x7F || volume < 0) {
        ok = 0;
    } else {
        AXPBVE ve;
        ok = 0;
        g_sd->volume_c = volume;
        for (i = 0; i < 64; i++) {
            v = &g_sd->voice[i];
            if ((v->flags & SND_VF_VOL_C) && !(v->state & 1)) {
                ve.currentVolume = (volume * 0x3FFF) / 127 * sd_volume_curve(sd_owner_volume(v->flags, v->owner)) / 1024 * sd_volume_curve(v->vol) / 1024;
                ve.currentDelta = 0;
                AXSetVoiceVe(g_sd->voice[i].vpb, &ve);
            }
        }
        ok = 1;
    }
    OSRestoreInterrupts(en);
    return ok;
}

// 0x800DB040: master volume B
int sd_get_volume_b(void)
{
    return g_sd->volume_b;
}

// 0x800DB028: master volume A
int sd_get_volume_a(void)
{
    return g_sd->volume_a;
}

// 0x800DAFB0: pause every stream and group, then unregister the AX frame callback
int sd_pause_all(void)
{
    int ok = 1;
    int en = OSDisableInterrupts();

    if (sd_streams_pause(-1) == 0) {
        ok = 0;
    }
    if (sd_groups_pause(-1) == 0) {
        ok = 0;
    }
    OSRestoreInterrupts(en);
    AXRegisterCallback(0);
    return ok;
}

// 0x800DAF34: register the AX frame callback and resume every stream and group
int sd_resume_all(void)
{
    int ok = 1;
    int en;

    AXRegisterCallback(sd_ax_callback);
    en = OSDisableInterrupts();
    if (sd_streams_resume(-1) == 0) {
        ok = 0;
    }
    if (sd_groups_resume(-1) == 0) {
        ok = 0;
    }
    OSRestoreInterrupts(en);
    return ok;
}

}
