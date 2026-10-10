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
typedef struct FxBeamTop {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;
    /* 0x028 */ u8 pad28[0x38 - 0x28];
    /* 0x038 */ s32 prog3[64];
    /* 0x138 */ s32 lap3[64];
    /* 0x238 */ s32 rate3;
    /* 0x23C */ u8 pad23c[0x258 - 0x23C];
    /* 0x258 */ s32 prog1[64];
    /* 0x358 */ s32 lap1[64];
    /* 0x458 */ s32 rate1;
    /* 0x45C */ u8 pad45c[0x498 - 0x45C];
    /* 0x498 */ s32 k498;
    /* 0x49C */ s32 k49c;
    /* 0x4A0 */ s32 k4a0;
    /* 0x4A4 */ u8 pad4a4[0x5B8 - 0x4A4];
    /* 0x5B8 */ s32 prog4[16];
    /* 0x5F8 */ s32 rate4;
    /* 0x5FC */ s32 lap4[16];
    /* 0x63C */ u8 pad63c[0x644 - 0x63C];
    /* 0x644 */ Mtx mtx;
    /* 0x674 */ Vec p674;
    /* 0x680 */ Vec d680;
    /* 0x68C */ f32 len68c;
    /* 0x690 */ s32 prog2[32];
    /* 0x710 */ s32 lap2[32];
    /* 0x790 */ s32 rate2;
    /* 0x794 */ u8 pad794[0x7A4 - 0x794];
    /* 0x7A4 */ s32 k7a4;
    /* 0x7A8 */ s32 k7a8;
    /* 0x7AC */ s32 k7ac;
    /* 0x7B0 */ s32 k7b0;
    /* 0x7B4 */ u8 pad7b4[0x7F0 - 0x7B4];
    /* 0x7F0 */ s32 k7f0;
    /* 0x7F4 */ s32 k7f4;
    /* 0x7F8 */ s32 light_lv;
    /* 0x7FC */ s32 k7fc;
    /* 0x800 */ s32 light_slot;
    /* 0x804 */ s32 light_flags;
    /* 0x808 */ u8 lr;
    /* 0x809 */ u8 lg;
    /* 0x80A */ u8 lb;
    /* 0x80B */ u8 pad80b;
    /* 0x80C */ Vec light_pos;
} FxBeamTop;

typedef struct FxBeamScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 len;
    /* 0x0028 */ u8 rest[0x6390 - 0x28];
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

/* The aim of the effect: the two angles of the line from a to b. */
static inline void fx_beam_aim(FxWaveCtl* ctl, Vec* a, Vec* b)
{
    Vec d;
    f32 len;

    PSVECSubtract(b, a, &d);
    len = fx_sqrtf(d.x * d.x + d.z * d.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
    ctl->rz = 0;
}

/* The matrix of the effect from its position, angles and scale (or from the host's base matrix). */
static inline void fx_beam_mtx(FxWaveCtl* ctl)
{
    Vec rot;
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Mtx m4;

    if (ctl->flags & 1) {
        PSMTXCopy(ctl->base, m1);
        if (ctl->flags & 2) {
            fn_800A2A30(m1, &ctl->scale);
        }
        fn_800A2894(m1, &ctl->pos);
        PSMTXConcat(ctl->view, m1, ctl->full);
        if (ctl->flags & 4) {
            MTXRotRad(m2, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
            PSMTXConcat(ctl->full, m2, ctl->full);
        }
    } else {
        PSMTXCopy(ctl->view, m3);
        rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
        rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
        rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
        fn_800A27F8(m4, &ctl->scale, &rot, &ctl->pos);
        PSMTXConcat(m3, m4, ctl->full);
    }
    ctl->flags = 0;
}

static void fx_beam_step(FxWaveCtl* ctl, s32 unused, FxBeamTop* w)
{
    FxBeamScratch sc;
    Vec a;
    Vec b;
    Vec a2;
    Vec b2;
    HSD_LightPointDesc desc;
    GXColor col;
    s32 i;
    s32 t;
    s32 st;

    w->center = ctl->src;
    sc.src = ctl->src;
    sc.dst = ctl->dst;
    ctl->pos = ctl->src;
    PSVECSubtract(&sc.dst, &sc.src, &sc.dir);
    sc.len = PSVECMag(&sc.dir);
    a = sc.src;
    b = sc.dst;
    fx_beam_aim(ctl, &a, &b);
    fx_beam_mtx(ctl);
    w->p674 = sc.src;
    ctl->pos = w->p674;
    PSVECSubtract(&ctl->dst, &w->p674, &w->d680);
    w->len68c = PSVECMag(&w->d680);
    a2 = w->p674;
    b2 = ctl->dst;
    fx_beam_aim(ctl, &a2, &b2);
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
    if (w->stage < 0x10000) {
        desc.ref_br = 0.99000001f;
        desc.ref_dist = 3.5f;
        desc.dist_func = 2;
        w->light_pos = sc.src;
        st = w->stage;
        if (st < 3) {
            w->light_lv += 0x100;
            if (w->light_lv > 0x100) {
                w->light_lv = 0x100;
            }
        } else if (st < 4) {
            w->light_lv += 0x800;
            if (w->light_lv > 0x2000) {
                w->light_lv = 0x2000;
            }
        } else if (st < 5) {
            w->k7fc += w->rate2;
            t = w->k7fc;
            if (t < 0) {
                t = 0;
            } else if (t >= 0x4000) {
                t = 0x4000;
            }
            w->light_pos.x = sc.src.x + w->d680.x * (f32)t / 16384.0f;
            w->light_pos.y = sc.src.y + w->d680.y * (f32)t / 16384.0f;
            w->light_pos.z = sc.src.z + w->d680.z * (f32)t / 16384.0f;
            w->light_lv = 0x4000;
        } else if (st < 0xFFFF) {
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
        col.a = 0xFF;
        col.b = (w->lb * w->light_lv) / 16384;
        fn_800A46E4(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        fn_800A3740(w->light_slot);
    }
    if (w->stage >= 1) {
        for (i = 0; i < 64; i++) {
            w->prog1[i] += w->rate1;
            if (w->prog1[i] >= 0x4000) {
                if (w->stage < 0xFFFE) {
                    w->prog1[i] -= 0x4000;
                    w->lap1[i] += 1;
                } else {
                    w->prog1[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 2) {
        if (w->stage < 0xFFFE) {
            w->k498 += w->k4a0;
            if (w->k498 >= 0x4000) {
                w->k498 = 0x4000;
            }
        } else {
            w->k498 -= 0x800;
            if (w->k498 < 0) {
                w->k498 = 0;
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 32; i++) {
            w->prog2[i] += w->rate2;
            if (w->prog2[i] >= 0x4000) {
                if (w->stage < 0xFFFE) {
                    w->prog2[i] -= 0x4000;
                    w->lap2[i] += 1;
                } else {
                    w->prog2[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < 0xFFFF) {
            ctl->running = 1;
        }
        for (i = 0; i < 64; i++) {
            w->prog3[i] += w->rate3;
            if (w->prog3[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog3[i] -= 0x4000;
                    w->lap3[i] += 1;
                } else {
                    w->prog3[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < 0xFFFF) {
            w->k49c += w->k4a0;
            if (w->k49c >= 0x4000) {
                w->k49c = 0x4000;
            }
        } else {
            w->k49c -= 0x800;
            if (w->k49c < 0) {
                w->k49c = 0;
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 16; i++) {
            w->prog4[i] += w->rate4;
            if (w->stage < 0xFFFF) {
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
        if (w->stage < 0xFFFE) {
            w->k7a4 += w->k7a8;
            if (w->k7a4 > 0x4000) {
                w->k7a4 = 0x4000;
                w->k7ac = 1;
            }
        } else {
            w->k7a4 = 0x4000;
            w->k7b0 += w->k7a8;
            if (w->k7b0 >= 0x4000) {
                w->k7b0 = 0x4000;
            }
        }
    }
    if (w->stage >= 3) {
        w->k7f0 += w->k7f4;
        if (w->k7f0 > 0x4000) {
            w->k7f0 = 0x4000;
        }
    }
    w->frame += 1;
}
