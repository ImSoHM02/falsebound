/*
 * One frame of the orbit-and-sphere burst (z299, z257; fn_50_11C0): remembers the source point and the target point
 * (the funnel end stays on the source until the effect closes), runs the placing of the 16 streams, the sphere, the 24
 * streams and the band, then the draws (streams, sphere, 64-orb ring and the screen band) with the light flush, and
 * advances the progress of the 16 streams (they wrap with a lap counter until stage 0xFFFE), the sphere, the 24 streams
 * (until stage 0xFFFF) and the band. When the stage reaches 0xFFFF the fade runs down and ends the effect.
 */
typedef struct FxOsbScratch {
    /* 0x0000 */ u8 pad[0x2558];
} FxOsbScratch; /* the original frame (the largest callee view ends at 0x2550) */

static void fx_osb_update(FxOrb64Ctl* ctl, s32 cmd, FxOsbWork* w)
{
    FxOsbScratch sc;
    GfxOT* ot;
    s32 done;
    s32 i;
    s32 lim;

    ot = fn_800A1998();
    done = 0;
    w->c44 = ctl->src;
    w->c20 = ctl->p20;
    if (w->stage < 0xFFFF) {
        w->c14 = ctl->src;
    }
    fx_orbit16_place(ctl, (struct FxOrbit16Work*)w, (struct FxOrbit16Scratch*)&sc);
    fx_sphere13_place(ctl, (struct FxSphere13Work*)w, (struct FxSphere13Scratch*)&sc);
    fx_orbit24_place(ctl, (struct FxOrbit24Work*)w, (struct FxOrbit24Scratch*)&sc);
    fx_band2b_place_r3(ctl, (struct FxBand2bWork_fxband2bplacer2_fxband2bplacer3*)w, (struct FxBand2bScratch_fxband2bplacer2_fxband2bplacer3*)&sc);
    fx_orbit16_draw((FxWaveHost230*)ctl, (struct FxOrbit16DrawWork*)w, (struct FxOrbit16DrawScratch*)&sc);
    fx_sphere13_draw((FxWaveHost230*)ctl, (struct FxSphere13DrawWork*)w, (struct FxSphere13DrawScratch*)&sc);
    fx_orbit64_draw_r3((FxWaveHost230*)ctl, (struct FxOrbit64DrawWork_fxorbit64drawr3*)w, (struct FxOrbit64Scratch_fxorbit64drawr3*)&sc);
    fx_scrband2_draw((FxWaveHost230*)ctl, (struct FxScrBand2Work*)w, (struct FxScrBand2Scratch*)&sc);
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage >= 0) {
        lim = w->rate2 * 10 + 0x4000;
        for (i = 0; i < 16; i++) {
            w->prog16[i] = w->prog16[i] + w->rate1;
            if (lim <= w->prog16[i]) {
                if (w->stage < 0xFFFE) {
                    w->prog16[i] = w->prog16[i] - lim;
                    w->laps16[i] = w->laps16[i] + 1;
                } else {
                    w->prog16[i] = lim;
                }
            }
        }
    }
    if (w->stage >= 1) {
        w->sph_prog = w->sph_prog + w->sph_rate;
        if (w->sph_prog >= 0x4000) {
            w->sph_prog = 0x4000;
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 24; i++) {
            w->prog24[i] = w->prog24[i] + w->rate24;
            if (w->prog24[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog24[i] = w->prog24[i] - 0x4000;
                    w->laps24[i] = w->laps24[i] + 1;
                } else {
                    w->prog24[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 0xFFFF) {
            w->band_prog = w->band_prog + w->band_rate;
            if (w->band_prog >= 0x4000) {
                w->band_prog = 0x4000;
            }
        } else {
            w->band_prog = w->band_prog - w->fade_rate;
            if (w->band_prog < 0) {
                w->band_prog = 0;
            }
        }
    }
    if (0xFFFF <= w->stage) {
        w->fade = w->fade - w->fade_rate;
        if (w->fade <= 0) {
            done = 10;
            w->fade = 0x4000;
        }
    }
    w->frame = w->frame + 1;
    if (done == 10) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
