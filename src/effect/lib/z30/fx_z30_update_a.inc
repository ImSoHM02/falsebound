/*
 * One frame of the first effect of the z030 family (three rings of 16 points, a ring of 16 orbs, a ring of 48-sparks'
 * single band and its draws): remembers the controller's source point, builds the scratch (the band's moved centre
 * lands at +0xC of the scratch and is the origin every restarted point is born at), draws everything, then advances
 * the progress of the band, the rings and the orbs (a point that passes its end starts again while the effect runs,
 * else it stays at the end) and fades the point light in and out.
 */
struct FxBand2dWork;
struct FxBand2dScratch;
struct FxRings3Work;
struct FxRings3Scratch;
struct FxOrbs16Work;
struct FxOrbs16Scratch;
struct FxBand2eWork;
struct FxBand2eScratch;
struct FxBand2fDrawWork;
struct FxBand2fDrawScratch;
struct FxRings3DrawWork;
struct FxRings3DrawScratch;
struct FxSwarm128fWork_fxswarm128fdrawr2;
struct FxSwarm128fScratch_fxswarm128fdrawr2;
struct FxBand3DrawWork;
struct FxBand3DrawScratch;
static void fx_band2d_place(FxWaveCtl* ctl, struct FxBand2dWork* w, struct FxBand2dScratch* s);
static void fx_rings3_place(void* unused, struct FxRings3Work* w, struct FxRings3Scratch* s);
static void fx_orbs16_place(void* unused, struct FxOrbs16Work* w, struct FxOrbs16Scratch* s);
static void fx_band2e_place(void* unused, struct FxBand2eWork* w, struct FxBand2eScratch* s);
static void fx_band2f_draw(FxWaveHost230* host, struct FxBand2fDrawWork* w, struct FxBand2fDrawScratch* s);
static void fx_rings3_draw(struct FxOrbView* view3d, struct FxRings3DrawWork* w, struct FxRings3DrawScratch* s);
static void fx_swarm128f_draw_r2(FxWaveHost230* host, struct FxSwarm128fWork_fxswarm128fdrawr2* w, struct FxSwarm128fScratch_fxswarm128fdrawr2* s);
static void fx_band3_draw(FxWaveHost230* host, struct FxBand3DrawWork* w, struct FxBand3DrawScratch* s);

typedef struct FxZ30UpdWork {
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ Vec src;
    /* 0x044 */ u8 pad44[4];
    /* 0x048 */ s32 frame;
    /* 0x04C */ s32 stage;
    /* 0x050 */ Vec org_a;
    /* 0x05C */ s32 size;
    /* 0x060 */ s32 size_rate;
    /* 0x064 */ s32 prog_b;
    /* 0x068 */ s32 rate_b;
    /* 0x06C */ s32 mode;
    /* 0x070 */ u8 pad70[0x94 - 0x70];
    /* 0x094 */ Vec org_r[16];
    /* 0x154 */ s32 prog_r[16];
    /* 0x194 */ s32 phase_r[16];
    /* 0x1D4 */ s32 rate_r;
    /* 0x1D8 */ u8 pad1D8[0x22C - 0x1D8];
    /* 0x22C */ Vec org_o[16];
    /* 0x2EC */ s32 prog_o[16];
    /* 0x32C */ u8 pad32C[0x350 - 0x32C];
    /* 0x350 */ s32 rate_o;
    /* 0x354 */ u8 pad354[0x3A0 - 0x354];
    /* 0x3A0 */ Vec org_b;
    /* 0x3AC */ s32 prog_c;
    /* 0x3B0 */ s32 rate_c;
    /* 0x3B4 */ u8 pad3B4[0x3D4 - 0x3B4];
    /* 0x3D4 */ s32 light_mode;
    /* 0x3D8 */ s32 light_lv;
    /* 0x3DC */ s32 light_slot;
    /* 0x3E0 */ s32 light_flags;
    /* 0x3E4 */ u8 light_rgb[3];
    /* 0x3E7 */ u8 pad3E7;
    /* 0x3E8 */ Vec light_pos;
} FxZ30UpdWork;

typedef struct FxZ30UpdScratch {
    /* 0x000 */ Vec start;
    /* 0x00C */ Vec org;
    /* 0x018 */ u8 pad18[0x680 - 0x18];
} FxZ30UpdScratch;

static void fx_z30_update_a(FxWaveCtl* ctl, s32 cmd, FxZ30UpdWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxZ30UpdScratch sb;
    HSD_LightPointDesc desc;
    GXColor col;
    s32 i;

    fn_800A1998();
    w->src = ctl->src;
    sb.start = ctl->src;
    fx_band2d_place(ctl, (struct FxBand2dWork*)w, (struct FxBand2dScratch*)&sb);
    fx_rings3_place(ctl, (struct FxRings3Work*)w, (struct FxRings3Scratch*)&sb);
    fx_orbs16_place(ctl, (struct FxOrbs16Work*)w, (struct FxOrbs16Scratch*)&sb);
    fx_band2e_place(ctl, (struct FxBand2eWork*)w, (struct FxBand2eScratch*)&sb);
    fx_band2f_draw((FxWaveHost230*)ctl, (struct FxBand2fDrawWork*)w, (struct FxBand2fDrawScratch*)&sb);
    fx_rings3_draw((struct FxOrbView*)ctl, (struct FxRings3DrawWork*)w, (struct FxRings3DrawScratch*)&sb);
    fx_swarm128f_draw_r2((FxWaveHost230*)ctl, (struct FxSwarm128fWork_fxswarm128fdrawr2*)w,
                         (struct FxSwarm128fScratch_fxswarm128fdrawr2*)&sb);
    fx_band3_draw((FxWaveHost230*)ctl, (struct FxBand3DrawWork*)w, (struct FxBand3DrawScratch*)&sb);
    w->size = w->size + w->size_rate;
    if (w->size > 0x4000) {
        w->size = 0x4000;
    }
    if (w->stage >= 4) {
        w->prog_b = w->prog_b + w->rate_b;
        if (w->prog_b >= 0 && w->mode == 0) {
            w->mode = 1;
            w->org_b = w->src;
            w->light_mode = 1;
        }
        if (w->mode == 1) {
            w->mode = 2;
        }
        if (w->prog_b > 0x4000) {
            if (w->stage < 0xFFFE) {
                w->prog_b = 0;
                w->org_a = w->src;
                w->mode = 0;
                w->org_b = w->src;
            } else {
                w->light_mode = 2;
                w->stage = 0xFFFF;
                w->prog_b = 0x4000;
                w->org_a = w->src;
                w->mode = 0;
                w->org_b = w->src;
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 16; i++) {
            w->prog_r[i] = w->prog_r[i] + w->rate_r;
            if (w->prog_r[i] > 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog_r[i] = w->prog_r[i] - 0x4000;
                } else {
                    w->prog_r[i] = 0x4000;
                }
                w->org_r[i] = sb.org;
                w->phase_r[i] = w->phase_r[i] + 1;
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 16; i++) {
            w->prog_o[i] = w->prog_o[i] + w->rate_o;
            if (w->prog_o[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog_o[i] = w->prog_o[i] - 0x4000;
                    w->org_o[i] = sb.org;
                } else {
                    w->prog_o[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 4) {
        w->prog_c = w->prog_c + w->rate_c;
        if (w->prog_c > 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog_c = 0;
                w->mode = 3;
            } else {
                w->prog_c = 0x4000;
                w->mode = 3;
            }
        }
    }
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = ctl->src;
        if (w->light_mode == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x800;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_mode == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x800;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_mode = 0;
                }
            }
        }
        col.r = (w->light_rgb[0] * w->light_lv) / 16384;
        col.g = (w->light_rgb[1] * w->light_lv) / 16384;
        col.b = (w->light_rgb[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        fn_800A46E4(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        fn_800A3740(w->light_slot);
    }
    w->frame++;
}
