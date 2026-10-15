/*
 * One frame of the second effect of the z030 family (the 48-orb swarm and the two 64-orb rings, drawn once for each of
 * two sections): remembers the controller's target point, picks the section's start point from the controller's
 * phase, builds the scratch and draws everything, lights the scene, then advances the progress of every orb (an orb
 * that passes its end starts again at its birth point while the effect runs, else it stays at the end; the swarm ends
 * the effect when its time is up).
 */
struct FxOrbs48Work;
struct FxOrbs48Scratch;
struct FxOrbs64WorkC;
struct FxOrbs64ScratchC;
struct FxOrbs64WorkD;
struct FxOrbs64ScratchD;
struct FxSwarm40DrawWork_fxswarm40drawr4;
struct FxFn40Scratch_fxswarm40drawr4;
struct FxSwarm40DrawWork_fxswarm40drawr3;
struct FxFn40Scratch_fxswarm40drawr3;
struct FxSwarm128fWork_fxswarm128fdrawr3;
struct FxSwarm128fScratch_fxswarm128fdrawr3;
static void fx_orbs48_place(void* unused, struct FxOrbs48Work* w, struct FxOrbs48Scratch* s);
static void fx_orbs64_place_c(void* unused, struct FxOrbs64WorkC* w, struct FxOrbs64ScratchC* s);
static void fx_orbs64_place_d(void* unused, struct FxOrbs64WorkD* w, struct FxOrbs64ScratchD* s);
static void fx_swarm40_draw_r4(FxWaveHost230* host, struct FxSwarm40DrawWork_fxswarm40drawr4* w, struct FxFn40Scratch_fxswarm40drawr4* s);
static void fx_swarm40_draw_r3(FxWaveHost230* host, struct FxSwarm40DrawWork_fxswarm40drawr3* w, struct FxFn40Scratch_fxswarm40drawr3* s);
static void fx_swarm128f_draw_r3(FxWaveHost230* host, struct FxSwarm128fWork_fxswarm128fdrawr3* w, struct FxSwarm128fScratch_fxswarm128fdrawr3* s);

typedef struct FxZ30UpdBCtl {
    /* 0x000 */ u8 pad0[0x34];
    /* 0x034 */ s32 phase;
    /* 0x038 */ u8 pad38[0x74 - 0x38];
    /* 0x074 */ Vec dst;
    /* 0x080 */ u8 pad80[0x2CC - 0x80];
    /* 0x2CC */ s32 running;
} FxZ30UpdBCtl;

typedef struct FxZ30UpdBWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec dst;
    /* 0x020 */ Vec cur;
    /* 0x02C */ u8 pad2C[0x3C - 0x2C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ s32 stage;
    /* 0x044 */ u8 pad44[0x60 - 0x44];
    /* 0x060 */ s32 sec;
    /* 0x064 */ Vec p64;
    /* 0x070 */ Vec p70;
    /* 0x07C */ Vec p7c;
    /* 0x088 */ u8 pad88[0xAC - 0x88];
    /* 0x0AC */ Vec org1[48];
    /* 0x2EC */ s32 prog1[48];
    /* 0x3AC */ u8 pad3AC[4];
    /* 0x3B0 */ s32 rate1;
    /* 0x3B4 */ u8 pad3B4[0x404 - 0x3B4];
    /* 0x404 */ Vec org2[2][64];
    /* 0xA04 */ s32 prog2[64];
    /* 0xB04 */ u8 padB04[4];
    /* 0xB08 */ s32 rate2;
    /* 0xB0C */ u8 padB0C[0xB5C - 0xB0C];
    /* 0xB5C */ Vec org3[2][64];
    /* 0x115C */ s32 prog3[64];
    /* 0x125C */ u8 pad125C[0x12E0 - 0x125C];
    /* 0x12E0 */ s32 rate3;
    /* 0x12E4 */ u8 pad12E4[0x1330 - 0x12E4];
    /* 0x1330 */ s32 light_mode;
    /* 0x1334 */ s32 light_lv;
    /* 0x1338 */ s32 light_slot;
    /* 0x133C */ s32 light_flags;
    /* 0x1340 */ u8 light_rgb[3];
    /* 0x1343 */ u8 pad1343;
    /* 0x1344 */ Vec light_pos;
} FxZ30UpdBWork;

typedef struct FxZ30UpdBScratch {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org[2];
    /* 0x01C */ u8 pad1C[0x28 - 0x1C];
    /* 0x028 */ Vec pos0;
    /* 0x034 */ u8 pad34[0x110C - 0x34];
} FxZ30UpdBScratch;

static void fx_z30_update_b(FxZ30UpdBCtl* ctl, s32 cmd, FxZ30UpdBWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxZ30UpdBScratch sb;
    FxZ30UpdBScratch* sp = &sb;
    HSD_LightPointDesc desc;
    GXColor col;
    GfxOT* ot;
    f32 zero = 0.0f;
    s32 m;
    s32 i;

    ot = fn_800A1998();
    w->dst = ctl->dst;
    w->dst.y = zero;
    for (m = 0; m < 2; m++) {
        w->sec = m;
        if (ctl->phase >= 3) {
            if (m == 0) {
                w->cur = w->p70;
            } else {
                w->cur = w->p7c;
            }
        } else if (ctl->phase == 2) {
            if (m == 0) {
                w->cur = w->p64;
            } else {
                w->cur = w->p70;
            }
        } else {
            w->cur = w->p64;
            if (m == 0) {
                w->cur.x += 32.0f;
            } else {
                w->cur.x -= 32.0f;
            }
        }
        w->cur.y = zero;
        fx_orbs48_place(ctl, (struct FxOrbs48Work*)w, (struct FxOrbs48Scratch*)sp);
        sp->org[m] = sp->pos0;
        fx_orbs64_place_c(ctl, (struct FxOrbs64WorkC*)w, (struct FxOrbs64ScratchC*)sp);
        fx_orbs64_place_d(ctl, (struct FxOrbs64WorkD*)w, (struct FxOrbs64ScratchD*)sp);
        fx_swarm40_draw_r4((FxWaveHost230*)ctl, (struct FxSwarm40DrawWork_fxswarm40drawr4*)w,
                           (struct FxFn40Scratch_fxswarm40drawr4*)sp);
        fx_swarm40_draw_r3((FxWaveHost230*)ctl, (struct FxSwarm40DrawWork_fxswarm40drawr3*)w,
                           (struct FxFn40Scratch_fxswarm40drawr3*)sp);
        fx_swarm128f_draw_r3((FxWaveHost230*)ctl, (struct FxSwarm128fWork_fxswarm128fdrawr3*)w,
                             (struct FxSwarm128fScratch_fxswarm128fdrawr3*)sp);
    }
    fn_800A0848(3, ot, 0);
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = w->dst;
        if (w->light_mode == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x1000;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_mode == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x300;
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
    ctl->running = 1;
    if (w->stage < 0xFFFF && w->light_mode == 0) {
        w->light_mode = 1;
    }
    if (0xFFFF <= w->stage && w->light_mode == 1) {
        w->light_mode = 2;
    }
    for (i = 0; i < 48; i++) {
        w->prog1[i] = w->prog1[i] + w->rate1;
        if (w->prog1[i] >= 0x4000) {
            if (w->stage < 0xFFFE) {
                w->prog1[i] = w->prog1[i] - 0x4000;
                w->org1[i] = w->dst;
            } else {
                w->stage = 0xFFFF;
                ctl->running = 0;
                w->prog1[i] = 0x4000;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        w->prog2[i] = w->prog2[i] + w->rate2;
        if (w->prog2[i] >= 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog2[i] = w->prog2[i] - 0x4000;
                w->org2[0][i] = sp->org[0];
                w->org2[1][i] = sp->org[1];
            } else {
                w->prog2[i] = 0x4000;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        w->prog3[i] = w->prog3[i] + w->rate3;
        if (w->prog3[i] >= 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog3[i] = w->prog3[i] - 0x4000;
                w->org3[0][i] = sp->org[0];
                w->org3[1][i] = sp->org[1];
            } else {
                w->prog3[i] = 0x4000;
            }
        }
    }
    w->frame++;
}
