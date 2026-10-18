/*
 * One frame of z069's travelling vortex (work area at +0x30C of the controller): keeps the source point in `a`
 * (the original copies it twice, once only before the fade), walks `cur` along the chain of target points copied
 * on the first frame (from tgt[seg] to tgt[seg + 1] by prog / 16384; seg advances when prog wraps at 0x4000 until
 * the last pair; a second counter counts the targets reached; both run while `moving` is set, and with a single
 * target cur is that target), moves the centre of the parts from `a` towards `cur` by 16384 * (1 - cos(phase)) /
 * 32768 of the way with a sideways wobble of wobble * sin(2 * phase), sets the draw mode of slot 3, places and draws
 * the parts (water surface, band, two ring sets, cylinders, spark pairs) and advances the counters: the phase runs from stage 1 of
 * the first part and ends the run at 0x8000, the ring progress counters wrap at 0x4000 from stage 2 (the cylinders
 * and sparks from stage 1), the water fades in by 0x400 a frame (out by half the level rate from stage 0xFFFF),
 * stage 0xFFFF fades the level out (the test that would set the stage to 0x10000 can never pass: z069's vortex
 * never reports done).
 */
static void fx_vz069_water_place(void* unused, FxVz069Work* w, FxVz069Scratch* s);
static void fx_vz069_band_place(void* unused, FxVz069Work* w, FxVz069Scratch* s);
static void fx_vz069_rings_place(void* unused, FxVz069Work* w, FxVz069Scratch* s);
struct FxOrbRings16Work_fxorbrings16placez069;
struct FxOrbRings16Scratch_fxorbrings16placez069;
struct FxCyls16Work_fxcyls16placer1;
struct FxCyls16Scratch_fxcyls16placer1;
struct FxPairs160Work_fxpairs160placer2;
struct FxPairs160Scratch_fxpairs160placer2;
struct FxOrbs100Work_fxorbs100drawr1;
struct FxOrbs100Scratch_fxorbs100drawr1;
static void fx_orbrings16_place_z069(void* unused, struct FxOrbRings16Work_fxorbrings16placez069* w,
                                        struct FxOrbRings16Scratch_fxorbrings16placez069* s);
static void fx_cyls16_place_r1(void* unused, struct FxCyls16Work_fxcyls16placer1* w, struct FxCyls16Scratch_fxcyls16placer1* s);
static void fx_pairs160_place_r2(void* unused, struct FxPairs160Work_fxpairs160placer2* w, struct FxPairs160Scratch_fxpairs160placer2* s);
static void fx_vz069_water_draw(FxOrbView* view3d, FxVz069Work* w, FxVz069Scratch* s);
static void fx_vz069_band_draw(FxOrbView* view3d, FxVz069Work* w, FxVz069Scratch* s);
static void fx_vz069_rings_draw(FxOrbView* view3d, FxVz069Work* w, FxVz069Scratch* s);
static void fx_orbs100_draw_r1(FxOrbView* view3d, struct FxOrbs100Work_fxorbs100drawr1* w, struct FxOrbs100Scratch_fxorbs100drawr1* s);
static void fx_vz069_cyls_draw(FxOrbView* view3d, FxVz069Work* w, FxVz069Scratch* s);
static void fx_vz069_pairs_draw(FxOrbView* view3d, FxVz069Work* w, FxVz069Scratch* s);

static void fx_vz069_update(FxOrb64Ctl* ctl, s32 unused, FxVz069Work* w)
{
    FxVz069Scratch sc;
    FxVz069Scratch* sp = &sc;
    Vec d;
    Vec* p;
    GfxOT* ot;
    f32 wob;
    s32 t;
    s32 q;
    s32 seg;
    s32 i;

    ot = fn_800A1998();
    seg = w->seg;
    q = w->prog;
    if (w->stage < 0xFFFF) {
        w->a = ctl->src;
    }
    w->a = ctl->src;
    if (q < 0) {
        q = 0;
    } else if (q > 0x4000) {
        q = 0x4000;
    }
    if (ctl->nb <= 1) {
        w->cur = w->tgt[0];
        w->reached = 1;
    } else {
        p = &w->tgt[seg];
        PSVECSubtract(&w->tgt[seg + 1], p, &d);
        w->cur.x = (d.x * (f32)q) / 16384.0f;
        w->cur.y = (d.y * (f32)q) / 16384.0f;
        w->cur.z = (d.z * (f32)q) / 16384.0f;
        PSVECAdd(p, &w->cur, &w->cur);
        if (w->moving != 0) {
            w->prog += w->seg_rate;
        }
        if (w->prog >= 0x4000) {
            if (w->seg < ctl->nb - 2) {
                w->prog -= 0x4000;
                w->seg++;
            } else {
                w->prog = 0x4000;
            }
        }
        if (w->moving == 0) {
            w->reached = 1;
        } else {
            w->prog_b += w->seg_rate;
            if (w->prog_b >= 0x4000) {
                if (w->reached < ctl->nb) {
                    w->prog_b -= 0x4000;
                    w->reached++;
                } else {
                    w->prog_b = 0x4000;
                }
            }
        }
    }
    PSVECSubtract(&w->cur, &w->a, &sp->dir);
    sp->unit = PSVECMag(&sp->dir);
    wob = w->wobble * fn_800A99F4(w->phase * 2);
    t = (s32)(16384.0f * (1.0f - fn_800A99F4(w->phase + 0x4000)));
    w->centre.x = wob + (w->a.x + (sp->dir.x * (f32)t) / 32768.0f);
    w->centre.y = 0.0f;
    w->centre.z = w->a.z + (sp->dir.z * (f32)t) / 32768.0f;
    sp->lv[0] = (w->wcol[3] * w->wfade) / 16384;
    sp->lv[1] = (w->wamp * w->wfade) / 16384;
    sp->lv[2] = (w->walpha2 * w->wfade) / 16384;
    sp->lv[3] = (w->wamp2 * w->wfade) / 16384;
    gfx_queue_tex_capture(3, ot, -1);
    fx_vz069_water_place(ctl, w, sp);
    fx_vz069_band_place(ctl, w, sp);
    fx_vz069_rings_place(ctl, w, sp);
    fx_orbrings16_place_z069(ctl, (struct FxOrbRings16Work_fxorbrings16placez069*)w,
                                (struct FxOrbRings16Scratch_fxorbrings16placez069*)sp);
    fx_cyls16_place_r1(ctl, (struct FxCyls16Work_fxcyls16placer1*)w, (struct FxCyls16Scratch_fxcyls16placer1*)sp);
    fx_pairs160_place_r2(ctl, (struct FxPairs160Work_fxpairs160placer2*)w, (struct FxPairs160Scratch_fxpairs160placer2*)sp);
    fx_vz069_water_draw((FxOrbView*)ctl, w, sp);
    fx_vz069_band_draw((FxOrbView*)ctl, w, sp);
    fx_vz069_rings_draw((FxOrbView*)ctl, w, sp);
    fx_orbs100_draw_r1((FxOrbView*)ctl, (struct FxOrbs100Work_fxorbs100drawr1*)w, (struct FxOrbs100Scratch_fxorbs100drawr1*)sp);
    fx_vz069_cyls_draw((FxOrbView*)ctl, w, sp);
    fx_vz069_pairs_draw((FxOrbView*)ctl, w, sp);
    if (w->stage < 0xFFFF) {
        w->wfade += 0x400;
        if (w->wfade >= 0x4000) {
            w->wfade = 0x4000;
        }
    } else {
        w->wfade -= w->level_rate / 2;
        if (w->wfade <= 0) {
            w->wfade = 0;
        }
    }
    if (w->stage1 >= 1) {
        w->phase += w->phase_rate;
        if (0x8000 <= w->phase) {
            w->phase = 0x8000;
            ctl->running = 1;
        }
    }
    if (w->stage >= 2) {
        w->kA0 += w->rA4;
        if (w->maxA8 <= w->kA0) {
            w->kA0 = w->maxA8;
        }
    }
    if (w->stage >= 2) {
        w->kB8 += w->rBC;
        if (w->kB8 >= 0x4000) {
            w->kB8 = 0x4000;
        }
    }
    if (w->stage >= 2) {
        for (i = 0; i < 16; i++) {
            w->band[i] += w->band_rate;
            if (w->band[i] > 0x4000) {
                w->band[i] -= 0x4000;
                if (w->k1A4 == 0) {
                    w->k1A4 = 1;
                }
            }
        }
    }
    if (w->stage >= 2) {
        w->kC0 += w->rC4;
        if (w->kC0 > 0x4000) {
            w->kC0 = 0x4000;
        }
    }
    if (w->stage >= 2) {
        w->kAC += w->rB0;
    }
    if (w->stage >= 2) {
        for (i = 0; i < 16; i++) {
            w->rings16[i] += w->rings16_rate;
            if (w->rings16[i] > 0x4000) {
                w->rings16[i] -= 0x4000;
            }
        }
    }
    if (w->stage >= 2) {
        for (i = 0; i < 8; i++) {
            w->rings8[i] += w->rings8_rate;
            if (w->rings8[i] > 0x4000) {
                w->rings8[i] -= 0x4000;
            }
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 16; i++) {
            w->cyls[i] += w->cyls_rate;
            if (w->cyls[i] >= 0x4000) {
                w->cyls[i] -= 0x4000;
            }
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 128; i++) {
            w->sparks[i] += w->sparks_rate;
            if (w->sparks[i] >= 0x4000) {
                w->sparks[i] -= 0x4000;
            }
        }
    }
    if (0xFFFF <= w->stage) {
        w->level -= w->level_rate;
        if (w->level < 0) {
            w->level = 0;
            ctl->running = 0;
        }
        /* Never true (the level was just clamped): the vortex never reports done, the effect ends at its time
         * limit. */
        if (w->level < 0 && w->wfade <= 0) {
            w->stage = 0x10000;
            ctl->running = 0;
        }
    }
    w->frame++;
}
