// Konami sound driver, unit 3: 0x800E00AC-0x800E16C0 (docs/sound-splits.md).
// One-shot sound groups (banks of grp.pac): loading, pause/resume, stop, fades and starting a sound.
// The functions are defined in descending address order (docs/matching-notes.md, "Sound driver").
#include <sound/driver_internal.h>

extern u32 sd_grp_header[]; /* the group header read from grp.pac (offset table), defined by the init unit */

extern "C" {

// Finish a fade command of a voice: 0x1000 clears the fade flag, 0x8000 stops the voice
int sd_voice_fade_finish(SndVoice* v, int cmd)
{
    v->vol_delta = 0;
    switch (cmd) {
    case 0x1000:
        v->state &= ~0x1000;
        break;
    case 0x8000:
        v->state &= ~0x8000;
        sd_voice_stop(v);
        break;
    default:
        return 0;
    }
    return 1;
}

// Make room for sound `slot` of group `group`: stop the group's one-shot voices of the same sound class, then free the
// lowest-priority, oldest one-shot voice while the one-shot limit (one_shot_max) or all 64 voices are in use
void sd_make_room(int group, int slot)
{
    int victim;
    int total;
    int busy;
    int i;
    u32 age;
    u32 prio;
    int done;
    int cls;

    age = 0;
    prio = 0x1E;
    done = 0;
    cls = g_sd->group_bank[group].sound[slot].excl_class;
    if (cls > 0) {
        for (i = 0; i < 64; i++) {
            SndVoice* voice = &SND_VIEW(SndVoiceView, i, 0x40)->voice;
            if (voice->owner == group && voice->excl_class == cls) {
                if ((voice->flags & SND_VF_GROUP) && (voice->flags & (SND_VF_VOL_A | SND_VF_VOL_C))) {
                    sd_voice_stop(voice);
                }
            }
        }
    }
    while (done == 0) {
        total = 0;
        busy = 0;
        for (i = 0; i < 64; i++) {
            SndVoiceHiView* view = SND_HI_VIEW(SndVoiceHiView, i, 0x40);
            if (view->voice.flags != 0) {
                total++;
                if ((view->voice.flags & SND_VF_GROUP) && (view->voice.flags & (SND_VF_VOL_A | SND_VF_VOL_C))) {
                    busy++;
                    if (prio > view->voice.vpb->priority) {
                        age = view->voice.age;
                        victim = i;
                        prio = view->voice.vpb->priority;
                    } else if (prio == view->voice.vpb->priority) {
                        if (age <= view->voice.age) {
                            victim = i;
                            age = view->voice.age;
                        }
                    }
                }
            }
        }
        if (busy >= g_sd->one_shot_max || total >= 0x40) {
            sd_voice_free(&g_sd->voice[victim]);
            if (--busy < g_sd->one_shot_max || --total < 0x40) {
                done = 1;
            }
        } else {
            done = 1;
        }
    }
}

// Start sound `slot` of group `group` on a free voice; returns 0 when no voice is free
int sd_play_voice(int group, int slot, u32 flags, int seq_key, u16 sound_id, u16 ve_vol, u16 vol, u16 pan)
{
    SndSound* snd;
    SndVoice* voice;
    AXPBADPCM* ad;
    AXVPB* vp;
    int vi;
    u16 lf;
    u32 base;
    u32 loop;
    u32 end;
    u32 cur;
    u32 ratio;
    int mv;
    int pn;
    int vl;

    sd_make_room(group, slot);
    snd = &g_sd->group_bank[group].sound[slot];
    vi = sd_voice_alloc(snd->priority);
    if (vi == -1) {
        return 0;
    }
    voice = &g_sd->voice[vi];
    voice->flags = flags;
    voice->state = 0;
    voice->age = 0;
    voice->owner = group;
    voice->slot = slot;
    voice->excl_class = snd->excl_class;
    if (vol == 0xFFFF) {
        mv = snd->volume;
    } else {
        mv = vol;
    }
    voice->mix_vol = mv;
    voice->span = 0;
    voice->vol = 0x7F;
    voice->vol_delta = 0;
    voice->sound_id = sound_id;
    voice->seq_key = seq_key;
    if (g_sd->stereo != 0) {
        pn = pan;
        if (pan == 0xFFFF) {
            pn = snd->pan;
        }
        voice->pan = pn;
    } else {
        voice->pan = 0x40;
    }
    vp = voice->vpb;
    base = g_sd->group[group].aram_base * 2;
    lf = snd->loop_flag;
    if (lf != 0) {
        loop = base + snd->loop_addr;
    } else {
        loop = snd->loop_addr + g_sd->aram_chunk * 2;
    }
    end = base + snd->end_addr;
    cur = base + snd->cur_addr;
    ratio = snd->sample_rate << 16;
    ad = &voice->vpb->pb.adpcm;
    vl = ((voice->mix_vol * (0x80 - voice->pan)) & 0x3FFF) << 2;
    pn = voice->pan;
    mv = voice->mix_vol;
    vp->pb.addr.loopFlag = lf;
    vp->pb.addr.format = snd->format;
    vp->pb.addr.loopAddressHi = loop >> 16;
    vp->pb.addr.loopAddressLo = loop;
    vp->pb.addr.endAddressHi = end >> 16;
    vp->pb.addr.endAddressLo = end;
    vp->pb.addr.currentAddressHi = cur >> 16;
    vp->pb.addr.currentAddressLo = cur;
    vp->pb.src.ratioHi = ratio / 2097152000;
    vp->pb.src.ratioLo = ratio / 32000;
    vp->pb.src.currentAddressFrac = 0;
    vp->pb.src.last_samples[0] = 0;
    vp->pb.src.last_samples[1] = 0;
    vp->pb.src.last_samples[2] = 0;
    vp->pb.src.last_samples[3] = 0;
    vp->pb.type = 0;
    sd_copy_halfwords(ad->a, snd->coef, 0x10);
    ad->gain = snd->gain;
    ad->pred_scale = snd->pred_scale;
    ad->yn1 = snd->yn1;
    ad->yn2 = snd->yn2;
    vp->pb.adpcmLoop.loop_pred_scale = snd->loop_pred_scale;
    vp->pb.adpcmLoop.loop_yn1 = snd->loop_yn1;
    vp->pb.adpcmLoop.loop_yn2 = snd->loop_yn2;
    vp->pb.mix.vL = vl;
    vp->pb.mix.vDeltaL = 0;
    vp->pb.mix.vR = ((mv * pn) & 0x3FFF) << 2;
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
    vp->pb.mix.vS = 0;
    vp->pb.mix.vDeltaS = 0;
    vp->pb.mix.vAuxAS = 0;
    vp->pb.mix.vDeltaAuxAS = 0;
    vp->pb.ve.currentVolume = ve_vol;
    vp->pb.ve.currentDelta = 0;
    vp->pb.mixerCtrl = 0x33;
    vp->pb.state = 1;
    voice->vpb->sync = 0x16121E;
    return 1;
}

// Can sound `slot` of group `group` play? Starts it (sd_play_voice) when it is an ADPCM sound
int sd_play_check(int group, int slot, u32 flags, int seq_key, u16 sound_id, u16 ve_vol, u16 vol, u16 pan)
{
    u16 fmt;

    if (slot >= g_sd->group_bank[group].count || slot < 0) {
        return 0;
    }
    if (group > 8) {
        return 0;
    }
    fmt = g_sd->group_bank[group].sound[slot].format;
    if (fmt == 0) {
        if (sd_play_voice(group, slot, flags, seq_key, sound_id, ve_vol, vol, pan) == 0) {
            return 0;
        }
    } else if (fmt == 25 || fmt == 10) {
        return 0;
    }
    return 1;
}
// Play sound `slot` of group `group` as a one-shot (volume class A)
int sd_play_a(int group, u32 slot)
{
    int en;
    SndState* sd;
    int ok;

    en = OSDisableInterrupts();
    sd = g_sd;
    slot %= 256; // a bank holds 256 sounds
    ok = sd_play_check(group, slot, SND_VF_GROUP_PLAY | SND_VF_GROUP | SND_VF_VOL_A, 0, 0,
                     (sd->volume_a * 0x3FFF) / 127 * sd_volume_curve(sd->group[group].fade[0].cur) / 1024 *
                         sd_volume_curve(sd->group[group].fade[1].cur) / 1024,
                     0xFFFF, 0xFFFF);
    OSRestoreInterrupts(en);
    return ok;
}

// Play sound `slot` of group `group` (volume class B)
int sd_play_b(int group, u32 slot)
{
    int en;
    SndState* sd;
    int ok;

    en = OSDisableInterrupts();
    sd = g_sd;
    slot %= 256; // a bank holds 256 sounds
    ok = sd_play_check(group, slot, SND_VF_GROUP_PLAY | SND_VF_GROUP | SND_VF_VOL_B, 0, 0,
                     (sd->volume_b * 0x3FFF) / 127 * sd_volume_curve(sd->group[group].fade[0].cur) / 1024 *
                         sd_volume_curve(sd->group[group].fade[1].cur) / 1024,
                     0xFFFF, 0xFFFF);
    OSRestoreInterrupts(en);
    return ok;
}

// Fade command for one voice (a static helper, inlined into sd_group_sound_fade). Clamps the target volume and
// the time, sets up the ramp and finishes it at once when it needs no steps.
static int snd_voice_fade(SndVoice* v, s32 time, int volume, int cmd)
{
    int res = 1;
    if (cmd &= 0x9000) {
        if (volume < 0) {
            volume = 0;
        }
        if (volume > 0x7F) {
            volume = 0x7F;
        }
        if (time < 5) {
            time = 5;
        }
        v->state &= ~0x9000;
        v->state |= cmd;
        v->vol_target = volume;
        v->vol_fixed = v->vol << 16;
        v->vol_delta = ((volume - v->vol) << 16) / (time / 5);
        if (v->vol_delta == 0) {
            res = sd_voice_fade_finish(v, cmd);
        }
    } else {
        res = 0;
    }
    return res;
}

// Start a volume fade (cmd 0x1000 / 0x8000) of the voices of sound `slot` of group `group`
int sd_group_sound_fade(int group, int slot, s32 time, int volume, int cmd)
{
    int i;
    int ok;
    SndVoice* voice;
    int en = OSDisableInterrupts();

    slot %= 256u; // a bank holds 256 sounds; callers may pass a wider value (sd_seq passes a voice's slot as is)
    ok = 1;
    for (i = 0; i < 64; i++) {
        voice = &SND_VIEW(SndVoiceView, i, 0x40)->voice;
        u32 fl = voice->flags;
        if (fl != 0 && voice->slot == slot && voice->owner == group && (fl & SND_VF_GROUP_MASK) && !(voice->state & 1)) {
            if (snd_voice_fade(voice, time, volume, cmd) == 0) {
                ok = 0;
            }
        }
    }
    OSRestoreInterrupts(en);
    return ok;
}

// The same for sound id `id` (an 0x8nbb / 0x9nbb id: group n, sound bb)
int sd_sound_fade(u16 id, s32 time, int volume, int cmd)
{
    int en = OSDisableInterrupts();
    int ok;

    if (id <= 0x7FFF) {
        ok = 0;
    } else {
        ok = sd_group_sound_fade((id & 0xF00) >> 8, id & 0xFF, time, volume, cmd);
    }
    OSRestoreInterrupts(en);
    return ok;
}

// Stop
void sd_group_stop_voices(int group)
{
    int i;
    int en;

    en = OSDisableInterrupts();
    for (i = 0; i < 64; i++) {
        SndVoice* voice = &SND_VIEW(SndVoiceView, i, 0x40)->voice;
        if (voice->flags & SND_VF_GROUP_MASK) {
            if (voice->owner == group) {
                sd_voice_stop(voice);
            }
        }
    }
    OSRestoreInterrupts(en);
}

// Pause the selected groups (flag 0x10, a pause that can be undone by the scripts)
int sd_groups_pause_script(u32 mask)
{
    int en = OSDisableInterrupts();
    int i;
    int j;

    if (mask == -1) {
        mask = 0;
        for (i = 7; i >= 0; i--) {
            mask <<= 1;
            if (g_sd->group_bank[i].count != 0) {
                mask |= 1;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if ((mask & 1) && g_sd->group_bank[i].count != 0) {
            SndGroup* gr = &g_sd->group[i];
            gr->flags |= 0x10;
            for (j = 0; j < 64; j++) {
                SndVoice* voice = &g_sd->voice[j];
                if (voice->owner == i && (voice->flags & SND_VF_GROUP_MASK)) {
                    voice->state |= 0x10;
                    voice->vpb->pb.state = 0;
                    voice->vpb->sync |= 4;
                }
            }
        }
        mask >>= 1;
    }
    OSRestoreInterrupts(en);
    return 1;
}

// Pause the selected groups (flag 0x200, the driver's own pause)
int sd_groups_pause(u32 mask)
{
    int i;
    int j;

    if (mask == -1) {
        mask = 0;
        for (i = 7; i >= 0; i--) {
            mask <<= 1;
            if (g_sd->group_bank[i].count != 0) {
                mask |= 1;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if ((mask & 1) && g_sd->group_bank[i].count != 0) {
            SndGroup* gr = &g_sd->group[i];
            gr->flags |= 0x200;
            for (j = 0; j < 64; j++) {
                SndVoice* voice = &g_sd->voice[j];
                if (voice->owner == i && (voice->flags & SND_VF_GROUP_MASK)) {
                    voice->state |= 0x200;
                    voice->vpb->pb.state = 0;
                    voice->vpb->sync |= 4;
                }
            }
        }
        mask >>= 1;
    }
    return 1;
}

// Resume
int sd_groups_resume(u32 mask)
{
    int i;
    int g;
    int j;

    if (mask == -1) {
        mask = 0;
        for (i = 7; i >= 0; i--) {
            mask <<= 1;
            if (g_sd->group[i].flags & 0x200) {
                mask |= 1;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if ((mask & 1) && g_sd->group_bank[i].count != 0) {
            SndGroup* gr = &g_sd->group[i];
            gr->flags &= ~0x200;
            for (j = 0; j < 64; j++) {
                SndVoice* voice = &g_sd->voice[j];
                if (voice->owner == i && (voice->flags & SND_VF_GROUP_MASK)) {
                    voice->state &= ~0x200;
                    voice->vpb->pb.state = 1;
                    voice->vpb->sync |= 4;
                }
            }
        }
        mask >>= 1;
    }
    return 1;
}

// Place group `group` at ARAM offset `offset` (relative to the AR base address), `size` bytes
int sd_group_place(int group, int offset, int size)
{
    SndGroup* gr = &g_sd->group[group];

    gr->aram_base = offset + ARGetBaseAddress();
    gr->aram_size = size;
    return gr->aram_base;
}

// Stop
int sd_group_reset(int group)
{
    SndGroup* gr = &g_sd->group[group];
    int j;
    int en;
    int ret;

    en = OSDisableInterrupts();
    if (group < 8) {
        g_sd->group_bank[group].count = 0;
        for (j = 0; j < 64; j++) {
            SndVoice* voice = &SND_VIEW(SndVoiceView, j, 0x40)->voice;
            if (voice->flags & SND_VF_GROUP_MASK) {
                if (voice->owner == group) {
                    sd_voice_stop(voice);
                }
            }
        }
        gr->flags = 0;
        gr->entry = -1;
        gr->bank = -1;
        gr->fade[0].cmd = 0;
        gr->fade[0].cur = 0x7F;
        gr->fade[0].delta = 0;
        gr->fade[0].timer = 0;
        gr->fade[0].mode = 0;
        gr->fade[1].cmd = 0;
        gr->fade[1].cur = 0x7F;
        gr->fade[1].delta = 0;
        gr->fade[1].timer = 0;
        gr->fade[1].mode = 0;
        gr->fade[2].cmd = 0;
        gr->fade[2].cur = 0x7F;
        gr->fade[2].delta = 0;
        gr->fade[2].timer = 0;
        gr->fade[2].mode = 0;
        ret = 1;
    } else {
        ret = 0;
    }
    OSRestoreInterrupts(en);
    return ret;
}

// Does group `group` hold a bank?
int sd_group_has_bank(int group)
{
    return g_sd->group_bank[group].count != 0;
}

// Queue the load of bank `bank` of grp.pac into group `group`; returns 1 when it is (or will be) loaded
int sd_group_load_bank(int group, int bank)
{
    SndGroup* gr = &g_sd->group[group];
    u32 head = g_sd->greq_head;
    u32 tail = g_sd->greq_tail;
    u32 next = (tail + 1) & 0xF;
    int cur;

    gr->flags = 0;
    gr->fade[0].cmd = 0;
    gr->fade[0].cur = 0x7F;
    gr->fade[0].delta = 0;
    gr->fade[0].timer = 0;
    gr->fade[1].cmd = 0;
    gr->fade[1].cur = 0x7F;
    gr->fade[1].delta = 0;
    gr->fade[1].timer = 0;
    gr->fade[2].cmd = 0;
    gr->fade[2].cur = 0x7F;
    gr->fade[2].delta = 0;
    gr->fade[2].timer = 0;
    if (g_sd->group_bank[group].count != 0) {
        cur = g_sd->group[group].bank;
    } else {
        cur = -1;
    }
    if (bank == cur) {
        return 1;
    }
    if (head == next) {
        return 0;
    }
    g_sd->group_bank[group].count = 0;
    gr->bank = bank;
    gr->entry = sd_path_entry("/sd_intr/", "grp.pac");
    g_sd->greq[tail].offset = sd_grp_header[bank];
    cur = gr->entry;
    g_sd->greq[tail].entry = cur;
    if (cur == -1) {
        return 0;
    }
    g_sd->greq[tail].group = group;
    g_sd->greq_tail = next;
    return 1;
}
}
