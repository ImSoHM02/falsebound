/*
 * One frame of the vortex effect of the b078 family (b078, b106, b164; work area at +0x30C of the controller):
 * follows the two end points until the effect closes, builds the transform of the effect from them (as the funnel
 * does, fx_fn_update) and keeps it in the work area (+0x14), moves the centre of the parts (+0x44) along the line
 * by 16384 * (1 - cos(phase)) / 32768 of its length with a sideways wobble of k5C * sin(2 * phase), places and
 * draws the parts (a band of 32 rising rings, 16 rings and 10 rings of orbs, 16 cylinders, 160 spark pairs) and
 * advances the counters: the phase runs from stage 1 of the first part on and ends the effect's run at 0x8000,
 * the ring progress counters wrap at 0x4000 (the band sets band_wrapped when its first ring wraps), stage 0xFFFF fades the
 * alpha level out and sets the stage to 0x10000 (done).
 */
#ifndef VX_CYLDRAW
#define VX_CYLDRAW fx_cyls16_draw
#endif

typedef struct FxVortexScratch {
    /* 0x000 */ Vec dir;
    /* 0x00C */ f32 unit;
    /* 0x010 */ u8 pad10[0x7B74 - 0x10]; /* the original frame: the scratch at +0x118 of a 0x7CC0-byte frame (the parts' views reach 0x7B14) */
} FxVortexScratch;

struct FxBand32Work;
struct FxBand32Scratch;
struct FxOrbRings16Work;
struct FxOrbRings16Scratch;
struct FxOrbRings10Work;
struct FxOrbRings10Scratch;
struct FxCyls16Work;
struct FxCyls16Scratch;
struct FxPairs160Work;
struct FxPairs160Scratch;
struct FxBand32DrawWork;
struct FxOrbRings16DWork;
struct FxOrbRings16DScratch;
struct FxOrbs100Work;
struct FxOrbs100Scratch;
struct FxCyls16DrawWork;
struct FxPairs160DrawWork;
static void fx_band32_place(void* unused, struct FxBand32Work* w, struct FxBand32Scratch* s);
static void fx_orbrings16_place(void* unused, struct FxOrbRings16Work* w, struct FxOrbRings16Scratch* s);
static void fx_orbrings10_place(void* unused, struct FxOrbRings10Work* w, struct FxOrbRings10Scratch* s);
static void fx_cyls16_place(void* unused, struct FxCyls16Work* w, struct FxCyls16Scratch* s);
static void fx_pairs160_place(void* unused, struct FxPairs160Work* w, struct FxPairs160Scratch* s);
static void fx_band32_draw(FxOrbView* view3d, struct FxBand32DrawWork* w, struct FxBand32Scratch* s);
static void fx_orbrings16_draw(FxOrbView* view3d, struct FxOrbRings16DWork* w, struct FxOrbRings16DScratch* s);
static void fx_orbs100_draw(FxOrbView* view3d, struct FxOrbs100Work* w, struct FxOrbs100Scratch* s);
static void VX_CYLDRAW(FxOrbView* view3d, struct FxCyls16DrawWork* w, struct FxCyls16Scratch* s);
static void fx_pairs160_draw(FxOrbView* view3d, struct FxPairs160DrawWork* w, struct FxPairs160Scratch* s);

static void fx_vortex_update(FxWaveCtl* ctl, s32 unused, FxVortexWork* w)
{
    FxVortexScratch scratch;
    FxVortexScratch* scratch_p = &scratch;
    Vec to;
    Vec from;
    Vec delta;
    Vec rot;
    Mtx srt;
    Mtx view_mtx;
    Mtx billboard;
    Mtx roll;
    f32 len;
    f32 sway;
    s32 travel;
    s32 i;

    if (w->stage < FX_STAGE_END) {
        w->a = ctl->src;
        w->b = ctl->dst;
    }
    PSVECSubtract(&w->b, &w->a, &scratch_p->dir);
    scratch_p->unit = PSVECMag(&scratch_p->dir);
    ctl->pos = w->a;
    from = w->a;
    to = w->b;
    PSVECSubtract(&to, &from, &delta);
    len = fx_sqrtf(delta.x * delta.x + delta.z * delta.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, delta.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(delta.x, delta.z) / 3.1415927f);
    ctl->rz = 0;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    if (ctl->flags & 1) {
        PSMTXCopy(ctl->base, billboard);
        if (ctl->flags & 2) {
            math_mtx_scale_apply(billboard, &ctl->scale);
        }
        math_mtx_translate_apply(billboard, &ctl->pos);
        PSMTXConcat(ctl->view, billboard, ctl->full);
        if (ctl->flags & 4) {
            MTXRotRad(roll, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
            PSMTXConcat(ctl->full, roll, ctl->full);
        }
    } else {
        PSMTXCopy(ctl->view, view_mtx);
        rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
        rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
        rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
        math_build_srt(srt, &ctl->scale, &rot, &ctl->pos);
        PSMTXConcat(view_mtx, srt, ctl->full);
    }
    ctl->flags = 0;
    PSMTXCopy(ctl->full, w->view);
    sway = w->wobble * math_sin(w->phase * 2);
    travel = (s32)(16384.0f * (1.0f - math_sin(w->phase + 0x4000)));
    w->centre.x = sway + (w->a.x + (scratch_p->dir.x * (f32)travel) / 32768.0f);
    w->centre.y = 0.0f;
    w->centre.z = w->a.z + (scratch_p->dir.z * (f32)travel) / 32768.0f;
    fx_band32_place(ctl, (struct FxBand32Work*)w, (struct FxBand32Scratch*)scratch_p);
    fx_orbrings16_place(ctl, (struct FxOrbRings16Work*)w, (struct FxOrbRings16Scratch*)scratch_p);
    fx_orbrings10_place(ctl, (struct FxOrbRings10Work*)w, (struct FxOrbRings10Scratch*)scratch_p);
    fx_cyls16_place(ctl, (struct FxCyls16Work*)w, (struct FxCyls16Scratch*)scratch_p);
    fx_pairs160_place(ctl, (struct FxPairs160Work*)w, (struct FxPairs160Scratch*)scratch_p);
    fx_band32_draw((FxOrbView*)ctl, (struct FxBand32DrawWork*)w, (struct FxBand32Scratch*)scratch_p);
    fx_orbrings16_draw((FxOrbView*)ctl, (struct FxOrbRings16DWork*)w, (struct FxOrbRings16DScratch*)scratch_p);
    fx_orbs100_draw((FxOrbView*)ctl, (struct FxOrbs100Work*)w, (struct FxOrbs100Scratch*)scratch_p);
    VX_CYLDRAW((FxOrbView*)ctl, (struct FxCyls16DrawWork*)w, (struct FxCyls16Scratch*)scratch_p);
    fx_pairs160_draw((FxOrbView*)ctl, (struct FxPairs160DrawWork*)w, (struct FxPairs160Scratch*)scratch_p);
    if (w->stage1 >= 1) {
        w->phase += w->phase_rate;
        if (0x8000 <= w->phase) {
            w->phase = 0x8000;
            ctl->running = 1;
        }
    }
    if (w->stage >= 1) {
        w->twist += w->twist_rate;
        if (w->twist_max <= w->twist) {
            w->twist = w->twist_max;
        }
    }
    if (w->stage >= 1) {
        w->drift_prog += w->drift_rate;
        if (w->drift_prog >= 0x4000) {
            w->drift_prog = 0x4000;
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 32; i++) {
            w->band[i] += w->band_rate;
            if (w->band[i] > 0x4000) {
                w->band[i] -= 0x4000;
                if (w->band_wrapped == 0) {
                    w->band_wrapped = 1;
                }
            }
        }
    }
    if (w->stage >= 1) {
        w->kC0 += w->rC4;
        if (w->kC0 > 0x4000) {
            w->kC0 = 0x4000;
        }
    }
    if (w->stage >= 1) {
        w->drift_ang += w->drift_spin;
    }
    if (w->stage >= 1) {
        for (i = 0; i < 16; i++) {
            w->rings16[i] += w->rings16_rate;
            if (w->rings16[i] > 0x4000) {
                w->rings16[i] -= 0x4000;
            }
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 10; i++) {
            w->rings10[i] += w->rings10_rate;
            if (w->rings10[i] > 0x4000) {
                w->rings10[i] -= 0x4000;
            }
        }
    }
    if (w->stage >= 0) {
        for (i = 0; i < 16; i++) {
            w->cyls[i] += w->cyls_rate;
            if (w->cyls[i] >= 0x4000) {
                w->cyls[i] -= 0x4000;
            }
        }
    }
    if (w->stage >= 0) {
        for (i = 0; i < 160; i++) {
            w->sparks[i] += w->sparks_rate;
            if (w->sparks[i] >= 0x4000) {
                w->sparks[i] -= 0x4000;
            }
        }
    }
    if (FX_STAGE_END <= w->stage) {
        w->level -= w->level_rate;
        if (w->level < 0) {
            w->level = 0;
            w->stage = FX_STAGE_DONE;
            ctl->running = 0;
        }
    }
    w->frame++;
}
