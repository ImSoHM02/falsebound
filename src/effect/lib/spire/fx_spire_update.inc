/*
 * One frame of the spire effects (b025 family): aims the effect from the start point at the target (the first
 * matrix is kept in the work area for the sprites), puts the tip point 0.4 of the way along the line and a little
 * below, aims the effect again from there (the second matrix is kept for the bolts), places and draws the parts on a
 * scratch area on the stack whose first words are the start point, the target, their difference and its length,
 * and advances the progress of every part. The stage grows one step at a time (set by the effect function): the
 * sprites start at stage 1, the tip sprites at 2, the first ring and the helix at 3, the bolts at 4, the sparks at
 * 5; at 0xFFFF everything fades out. The effect never lights the scene.
 */
struct FxMotes128cWork;
struct FxMotes128cScratch;
struct FxOrbit64cWork_fxorbit64cplacer1;
struct FxOrbit64cScratch_fxorbit64cplacer1;
struct FxOrbit64cDrawWork_fxorbit64cdrawr2;
struct FxOrbit64cScratch_fxorbit64cdrawr2;
struct FxRings2x2Work;
struct FxRings2x2Scratch;
struct FxHelix64bWork_fxhelix64bplacer2;
struct FxHelix64bScratch_fxhelix64bplacer2;
struct FxHelix64bDrawWork_fxhelix64bdrawr2;
struct FxHelix64bScratch_fxhelix64bdrawr2;
struct FxDisc33Work;
struct FxDisc33Scratch;
struct FxHalo33DrawWork_fxhalo33drawr2;
struct FxHalo33Scratch_fxhalo33drawr2;
struct FxCopyWork;
struct FxCopyScratch;
static void fx_motes128c_place(void* unused, struct FxMotes128cWork* w, struct FxMotes128cScratch* s);
static void fx_orbit64c_place_r1(void* unused, struct FxOrbit64cWork_fxorbit64cplacer1* w, struct FxOrbit64cScratch_fxorbit64cplacer1* s);
static void fx_orbit64c_draw_r2(FxWaveHost230* host, struct FxOrbit64cDrawWork_fxorbit64cdrawr2* w, struct FxOrbit64cScratch_fxorbit64cdrawr2* s);
static void fx_rings2x2_place(void* unused, struct FxRings2x2Work* w, struct FxRings2x2Scratch* s);
static void fx_helix64b_place_r2(void* unused, struct FxHelix64bWork_fxhelix64bplacer2* w, struct FxHelix64bScratch_fxhelix64bplacer2* s);
static void fx_helix64b_draw_r2(FxWaveHost230* host, struct FxHelix64bDrawWork_fxhelix64bdrawr2* w, struct FxHelix64bScratch_fxhelix64bdrawr2* s);
static void fx_disc33_place(void* unused, struct FxDisc33Work* w, struct FxDisc33Scratch* s);
static void fx_halo33_draw_r2(FxWaveHost230* host, struct FxHalo33DrawWork_fxhalo33drawr2* w, struct FxHalo33Scratch_fxhalo33drawr2* s);
static void fx_copy_params(FxWaveCtl* ctl, struct FxCopyWork* w, struct FxCopyScratch* s);
static void fx_spire_bolts_place(void* unused, FxSpire* w, FxSpireScratch* s);
static void fx_spire_sprites_draw(void* unused, FxSpire* w, FxSpireScratch* s);
static void fx_spire_bolts_draw(void* unused, FxSpire* w, FxSpireScratch* s);
static void fx_spire_rings_draw(FxWaveHost230* host, FxSpire* w, FxSpireScratch* s);
static void fx_spire_tip_draw(FxWaveHost230* host, FxSpire* w, FxSpireScratch* s);

static void fx_spire_update(FxWaveCtl* ctl, s32 unused, FxSpire* w)
{
    FxSpireScratch sc;
    FxSpireScratch* sp = &sc;
    Vec d;
    Vec b;
    Vec a;
    Vec b2;
    Vec a2;
    Vec b3;
    Vec a3;
    s32 i;

    ctl->pos = ctl->mid0;
    PSVECSubtract(&ctl->dst, &ctl->pos, &d);
    w->len = PSVECMag(&d);
    a = ctl->pos;
    b = ctl->dst;
    fx_beam_aim(ctl, &a, &b);
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx1);
    w->center = ctl->src;
    sc.src = ctl->mid0;
    sc.dst = ctl->dst;
    ctl->pos = sc.src;
    PSVECSubtract(&sp->dst, &sp->src, &sp->dir);
    sc.len = PSVECMag(&sp->dir);
    a2 = sc.src;
    b2 = sc.dst;
    fx_beam_aim(ctl, &a2, &b2);
    fx_beam_mtx(ctl);
    w->p94.x = sc.src.x + 0.4f * sc.dir.x;
    w->p94.y = sc.src.y + 0.4f * sc.dir.y;
    w->p94.z = sc.src.z + 0.4f * sc.dir.z;
    w->p94.z = w->p94.z - w->kB4;
    w->p444.x = sc.src.x + 0.4f * sc.dir.x;
    w->p444.y = sc.src.y + 0.4f * sc.dir.y;
    w->p444.z = sc.src.z + 0.4f * sc.dir.z;
    w->p444.z = w->p444.z - w->kB4;
    ctl->pos = w->p444;
    PSVECSubtract(&ctl->dst, &w->p444, &w->d450);
    w->len45c = PSVECMag(&w->d450);
    a3 = w->p444;
    b3 = ctl->dst;
    fx_beam_aim(ctl, &a3, &b3);
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx2);
    fx_motes128c_place(ctl, (struct FxMotes128cWork*)w, (struct FxMotes128cScratch*)&sc);
    fx_orbit64c_place_r1(ctl, (struct FxOrbit64cWork_fxorbit64cplacer1*)w, (struct FxOrbit64cScratch_fxorbit64cplacer1*)&sc);
    fx_rings2x2_place(ctl, (struct FxRings2x2Work*)w, (struct FxRings2x2Scratch*)&sc);
    fx_spire_bolts_place(ctl, w, &sc);
    fx_helix64b_place_r2(ctl, (struct FxHelix64bWork_fxhelix64bplacer2*)w, (struct FxHelix64bScratch_fxhelix64bplacer2*)&sc);
    fx_disc33_place(ctl, (struct FxDisc33Work*)w, (struct FxDisc33Scratch*)&sc);
    fx_copy_params(ctl, (struct FxCopyWork*)w, (struct FxCopyScratch*)&sc);
    fx_spire_sprites_draw(ctl, w, &sc);
    fx_orbit64c_draw_r2((FxWaveHost230*)ctl, (struct FxOrbit64cDrawWork_fxorbit64cdrawr2*)w, (struct FxOrbit64cScratch_fxorbit64cdrawr2*)&sc);
    fx_spire_bolts_draw(ctl, w, &sc);
    fx_halo33_draw_r2((FxWaveHost230*)ctl, (struct FxHalo33DrawWork_fxhalo33drawr2*)w, (struct FxHalo33Scratch_fxhalo33drawr2*)&sc);
    fx_spire_rings_draw((FxWaveHost230*)ctl, w, &sc);
    fx_helix64b_draw_r2((FxWaveHost230*)ctl, (struct FxHelix64bDrawWork_fxhelix64bdrawr2*)w, (struct FxHelix64bScratch_fxhelix64bdrawr2*)&sc);
    fx_spire_tip_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->stage >= 1) {
        if (w->stage < 0xFFFF) {
            w->prog_a += w->rate_a;
            if (w->prog_a >= 0x4000) {
                w->prog_a = 0x4000;
            }
        } else {
            w->prog_a -= w->rate_a;
            if (w->prog_a < 0) {
                w->prog_a = 0;
            }
        }
    }
    if (w->stage >= 2) {
        if (w->stage < 0xFFFF) {
            w->prog_b += w->rate_b;
            if (w->prog_b >= 0x4000) {
                w->prog_b = 0x4000;
            }
        } else {
            w->prog_b -= w->rate_b;
            if (w->prog_b < 0) {
                w->prog_b = 0;
            }
        }
    }
    if (w->stage >= 3) {
        if (w->stage < 0xFFFF) {
            w->prog_c += w->rate_cd;
            if (w->prog_c >= 0x4000) {
                w->prog_c = 0x4000;
            }
        } else {
            w->prog_c -= w->rate_cd / 2;
            if (w->prog_c < 0) {
                w->prog_c = 0;
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 32; i++) {
            w->prog32[i] += w->rate32;
            if (w->prog32[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog32[i] -= 0x4000;
                    w->lap32[i]++;
                } else {
                    w->prog32[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        ctl->running = 1;
        for (i = 0; i < 96; i++) {
            w->prog96[i] += w->rate96;
            if (w->prog96[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog96[i] -= 0x4000;
                    w->lap96[i]++;
                } else {
                    w->prog96[i] = 0x4000;
                }
            }
        }
        if (w->stage < 0xFFFF) {
            w->prog_d += w->rate_cd;
            if (w->prog_d >= 0x4000) {
                w->prog_d = 0x4000;
            }
        } else {
            w->prog_d -= w->rate_cd;
            if (w->prog_d < 0) {
                w->prog_d = 0;
            }
        }
    }
    if (w->stage >= 3) {
        if (w->stage < 0xFFFF) {
            w->prog_e += w->rate_e;
            if (w->prog_e > 0x4000) {
                w->prog_e = 0x4000;
                w->flag_e = 1;
            }
        } else {
            w->prog_e = 0x4000;
            w->prog_f += w->rate_e / 2;
            if (w->prog_f >= 0x4000) {
                w->prog_f = 0x4000;
            }
        }
    }
    if (w->stage >= 3) {
        w->prog_g += w->rate_g;
        if (w->prog_g > 0x4000) {
            w->prog_g = 0x4000;
        }
    }
    w->frame++;
}
