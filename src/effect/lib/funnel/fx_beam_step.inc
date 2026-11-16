/*
 * One frame of the b008 family's beam effect (b008, b133, b134, b135, b156): sets up the transform of the effect
 * twice from two point pairs (the source and the destination, then the saved source and the destination again;
 * the second matrix is kept in the work area), places and draws the seven parts (two orbit shells, two bands,
 * the strands, the helix and the halo) on a scratch area on the stack whose first words are the source, the
 * destination, their difference and its length, lights the scene (stages 0..2 grow it, 3 and 4 follow the beam,
 * the end fades it) and advances the progress of every part by its rate: parts that pass 0x4000 start over and
 * count a lap while the stage is below the part's closing stage and otherwise stop at 0x4000. The stage is
 * advanced by the effect function.
 */
typedef struct FxBeamScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 len;
    /* 0x0028 */ u8 rest[0x6398 - 0x28]; /* the original frame has 0x6398 bytes from the scratch (at +0x200 of the stack frame) to the conversion temps (0x6598), the size of the halo view */
} FxBeamScratch;

struct FxOrbit64cWork;
struct FxOrbit64cScratch;
struct FxOrbit64cDrawWork;
struct FxOrbit64dWork;
struct FxOrbit64dScratch;
struct FxOrbit64dDrawWork;
struct FxBand2Work;
struct FxBand2Scratch;
struct FxBand2DrawWork;
struct FxDiscs16Work;
struct FxDiscs16Scratch;
struct FxDiscs16DrawWork;
struct FxStrands32Work;
struct FxStrands32Scratch;
struct FxStrands32DrawWork;
struct FxHelix64bWork;
struct FxHelix64bScratch;
struct FxHelix64bDrawWork;
struct FxHalo33Work;
struct FxHalo33Scratch;
struct FxHalo33DrawWork;
static void fx_orbit64c_place(void* unused, struct FxOrbit64cWork* w, struct FxOrbit64cScratch* s);
static void fx_orbit64d_place(void* unused, struct FxOrbit64dWork* w, struct FxOrbit64dScratch* s);
static void fx_band2_place(void* unused, struct FxBand2Work* w, struct FxBand2Scratch* s);
static void fx_discs16_place(void* unused, struct FxDiscs16Work* w, struct FxDiscs16Scratch* s);
static void fx_strands32_place(void* unused, struct FxStrands32Work* w, struct FxStrands32Scratch* s);
static void fx_helix64b_place(void* unused, struct FxHelix64bWork* w, struct FxHelix64bScratch* s);
static void fx_halo33_place(void* unused, struct FxHalo33Work* w, struct FxHalo33Scratch* s);
static void fx_orbit64c_draw(FxWaveHost230* host, struct FxOrbit64cDrawWork* w, struct FxOrbit64cScratch* s);
static void fx_orbit64d_draw(FxWaveHost230* host, struct FxOrbit64dDrawWork* w, struct FxOrbit64dScratch* s);
static void fx_strands32_draw(void* unused, struct FxStrands32DrawWork* w, struct FxStrands32Scratch* s);
static void fx_halo33_draw(FxWaveHost230* host, struct FxHalo33DrawWork* w, struct FxHalo33Scratch* s);
static void fx_band2_draw(FxWaveHost230* host, struct FxBand2DrawWork* w, struct FxBand2Scratch* s);
static void fx_discs16_draw(FxWaveHost230* host, struct FxDiscs16DrawWork* w, struct FxDiscs16Scratch* s);
static void fx_helix64b_draw(FxWaveHost230* host, struct FxHelix64bDrawWork* w, struct FxHelix64bScratch* s);

static void fx_beam_step(FxWaveCtl* ctl, s32 unused, FxBeamTop* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    HSD_LightPointDesc desc;
    FxBeamScratch sc;
    FxBeamScratch* sp = &sc;
    Vec aim_dst;
    Vec aim_src;
    Vec aim_dst2;
    Vec aim_src2;
    GXColor col;
    s32 i;
    s32 light_prog;
    s32 cur_stage;

    w->center = ctl->src;
    sc.src = ctl->src;
    sc.dst = ctl->dst;
    ctl->pos = sc.src;
    PSVECSubtract(&sp->dst, &sp->src, &sp->dir);
    sc.len = PSVECMag(&sp->dir);
    aim_src = sc.src;
    aim_dst = sc.dst;
    fx_beam_aim(ctl, &aim_src, &aim_dst);
    fx_beam_mtx(ctl);
    w->beam_src = sp->src;
    ctl->pos = w->beam_src;
    PSVECSubtract(&ctl->dst, &w->beam_src, &w->beam_dir);
    w->beam_len = PSVECMag(&w->beam_dir);
    aim_src2 = w->beam_src;
    aim_dst2 = ctl->dst;
    fx_beam_aim(ctl, &aim_src2, &aim_dst2);
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx);
    fx_orbit64c_place(ctl, (struct FxOrbit64cWork*)w, (struct FxOrbit64cScratch*)&sc);
    fx_orbit64d_place(ctl, (struct FxOrbit64dWork*)w, (struct FxOrbit64dScratch*)&sc);
    fx_band2_place(ctl, (struct FxBand2Work*)w, (struct FxBand2Scratch*)&sc);
    fx_discs16_place(ctl, (struct FxDiscs16Work*)w, (struct FxDiscs16Scratch*)&sc);
    fx_strands32_place(ctl, (struct FxStrands32Work*)w, (struct FxStrands32Scratch*)&sc);
    fx_helix64b_place(ctl, (struct FxHelix64bWork*)w, (struct FxHelix64bScratch*)&sc);
    fx_halo33_place(ctl, (struct FxHalo33Work*)w, (struct FxHalo33Scratch*)&sc);
    fx_orbit64c_draw((FxWaveHost230*)ctl, (struct FxOrbit64cDrawWork*)w, (struct FxOrbit64cScratch*)&sc);
    fx_orbit64d_draw((FxWaveHost230*)ctl, (struct FxOrbit64dDrawWork*)w, (struct FxOrbit64dScratch*)&sc);
    fx_strands32_draw(ctl, (struct FxStrands32DrawWork*)w, (struct FxStrands32Scratch*)&sc);
    fx_halo33_draw((FxWaveHost230*)ctl, (struct FxHalo33DrawWork*)w, (struct FxHalo33Scratch*)&sc);
    fx_band2_draw((FxWaveHost230*)ctl, (struct FxBand2DrawWork*)w, (struct FxBand2Scratch*)&sc);
    fx_discs16_draw((FxWaveHost230*)ctl, (struct FxDiscs16DrawWork*)w, (struct FxDiscs16Scratch*)&sc);
    fx_helix64b_draw((FxWaveHost230*)ctl, (struct FxHelix64bDrawWork*)w, (struct FxHelix64bScratch*)&sc);
    if (w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = sc.src;
        cur_stage = w->stage;
        if (cur_stage < 3) {
            w->light_lv += 0x100;
            if (w->light_lv > 0x100) {
                w->light_lv = 0x100;
            }
        } else if (cur_stage < 4) {
            w->light_lv += 0x800;
            if (w->light_lv > 0x2000) {
                w->light_lv = 0x2000;
            }
        } else if (cur_stage < 5) {
            w->light_prog += w->rate2;
            light_prog = w->light_prog;
            if (light_prog < 0) {
                light_prog = 0;
            } else if (light_prog >= 0x4000) {
                light_prog = 0x4000;
            }
            w->light_pos.x = sc.src.x + w->beam_dir.x * (f32)light_prog / 16384.0f;
            w->light_pos.y = sc.src.y + w->beam_dir.y * (f32)light_prog / 16384.0f;
            w->light_pos.z = sc.src.z + w->beam_dir.z * (f32)light_prog / 16384.0f;
            w->light_lv = 0x4000;
        } else if (cur_stage < FX_STAGE_END) {
            w->light_pos = sc.dst;
            w->light_lv = 0x4000;
        } else {
            w->light_pos = sc.dst;
            if (w->light_lv > 0) {
                w->light_lv -= 0x400;
                if (w->light_lv < 0) {
                    w->light_lv = 0;
                }
            }
        }
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.b = (w->lb * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 1) {
        for (i = 0; i < 64; i++) {
            w->prog1[i] += w->rate1;
            if (w->prog1[i] >= 0x4000) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog1[i] -= 0x4000;
                    w->lap1[i] += 1;
                } else {
                    w->prog1[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 2) {
        for (i = 0; i < 1; i++) {
            if (w->stage < FX_STAGE_CLOSE) {
                w->band1_prog += w->band_rate;
                if (w->band1_prog >= 0x4000) {
                    w->band1_prog = 0x4000;
                }
            } else {
                w->band1_prog -= 0x800;
                if (w->band1_prog < 0) {
                    w->band1_prog = 0;
                }
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 32; i++) {
            w->prog2[i] += w->rate2;
            if (w->prog2[i] >= 0x4000) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog2[i] -= 0x4000;
                    w->lap2[i] += 1;
                } else {
                    w->prog2[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            ctl->running = 1;
        }
        for (i = 0; i < 64; i++) {
            w->prog3[i] += w->rate3;
            if (w->prog3[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog3[i] -= 0x4000;
                    w->lap3[i] += 1;
                } else {
                    w->prog3[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 1; i++) {
            if (w->stage < FX_STAGE_END) {
                w->band2_prog += w->band_rate;
                if (w->band2_prog >= 0x4000) {
                    w->band2_prog = 0x4000;
                }
            } else {
                w->band2_prog -= 0x800;
                if (w->band2_prog < 0) {
                    w->band2_prog = 0;
                }
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 16; i++) {
            w->prog4[i] += w->rate4;
            if (w->stage < FX_STAGE_END) {
                if (w->prog4[i] >= 0x4000) {
                    w->prog4[i] -= 0x4000;
                    w->lap4[i] += 1;
                }
            } else if (w->prog4[i] >= 0x4000) {
                w->prog4[i] = 0x4000;
            }
        }
    }
    if (w->stage >= 3) {
        if (w->stage < FX_STAGE_CLOSE) {
            w->burst_prog += w->burst_rate;
            if (w->burst_prog > 0x4000) {
                w->burst_prog = 0x4000;
                w->burst_full = 1;
            }
        } else {
            w->burst_prog = 0x4000;
            w->burst_fade += w->burst_rate;
            if (w->burst_fade >= 0x4000) {
                w->burst_fade = 0x4000;
            }
        }
    }
    if (w->stage >= 3) {
        w->halo_prog += w->halo_rate;
        if (w->halo_prog > 0x4000) {
            w->halo_prog = 0x4000;
        }
    }
    w->frame += 1;
}
