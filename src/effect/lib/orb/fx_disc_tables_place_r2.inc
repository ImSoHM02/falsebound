/* Same code as fx_disc_tables_place, with other field offsets and constants. */
/*
 * Fills the four 16 x 33 tables of the layered discs in the work area: layer j (j = 0..15) has two circles
 * of 33 points, of the radii rad_a * progress * (j + 1) / 16 and rad_b * progress * (j + 1) / 16 (1.05 times that
 * on odd frames from stage 5), the second wobbling with the layer number (the angle moves by
 * 16384 * sin(spin angle)). Also fills the 17 alphas of the layers (full for the first 8, then fading
 * out) and the three scratch values.
 */
typedef struct FxDiscTablesPlaceR2Work {
    /* 0x000 */ u8 pad0[0x2E0];
    /* 0x2E0 */ s32 kfc;
    /* 0x2E4 */ u8 pad2E4[0x4];
    /* 0x2E8 */ s32 k104;
    /* 0x2EC */ u8 pad2EC[0x4];
    /* 0x2F0 */ f32 ta[16][33];
    /* 0xB30 */ f32 tb[16][33];
    /* 0x1370 */ f32 tc[16][33];
    /* 0x1BB0 */ f32 td[16][33];
} FxDiscTablesPlaceR2Work;

typedef struct FxDiscTablesPlaceR2Scratch {
    /* 0x000 */ f32 k0;
    /* 0x004 */ u8 pad4[0x1340];
    /* 0x1344 */ f32 k440;
    /* 0x1348 */ f32 k444;
    /* 0x134C */ f32 k448;
} FxDiscTablesPlaceR2Scratch;

typedef struct FxDiscTablesPlaceR2TabView {
    /* 0x000 */ u8 pad0[0x98];
    /* 0x098 */ s32 frame;
    /* 0x09C */ s32 stage;
    /* 0x0A0 */ u8 padA0[0x2350];
    /* 0x23F0 */ s32 spin;
    /* 0x23F4 */ f32 ra;
    /* 0x23F8 */ f32 rb;
    /* 0x23FC */ s32 prog;
    /* 0x2400 */ u8 pad2400[0x1B];
    /* 0x241B */ u8 amax;
    /* 0x241C */ u8 alpha[17];
} FxDiscTablesPlaceR2TabView;

static void fx_disc_tables_place_r2(void* unused, FxDiscTablesPlaceR2Work* w, FxDiscTablesPlaceR2Scratch* s)
{
    FxDiscTablesPlaceR2TabView* v = (FxDiscTablesPlaceR2TabView*)w;
    f32 ring_a;
    f32 ring_b;
    f32 warp;
    f32 rad_a;
    f32 rad_b;
    s32 i;
    s32 angle;
    s32 j;
    s32 k;
    s32 warped_angle;
    s32 warp_seed;
    s32 progress;
    s32 spin_base;

    progress = v->prog;
    rad_a = (v->ra * (f32)progress) / 16384.0f;
    rad_b = (v->rb * (f32)progress) / 16384.0f;
    spin_base = v->spin * v->frame;
    if (v->stage >= 5) {
        if (v->frame % 2 != 0) {
            rad_a *= 1.05f;
            rad_b *= 1.05f;
        }
    }
    for (i = 0; i < 17; i++) {
        if (i < 8) {
            v->alpha[i] = (v->amax * w->k104) / 16384;
        } else {
            v->alpha[i] = (w->k104 * (v->amax - (v->amax * (i - 8)) / 8)) / 16384;
        }
    }
    for (j = 0; j < 16; j++) {
        warp_seed = spin_base + j * 0x2453;
        ring_a = rad_a * (f32)(j + 1) / 16.0f;
        ring_b = rad_b * (f32)(j + 1) / 16.0f;
        for (k = 0; k <= 32; k++) {
            angle = (k * 0x10000) / 32;
            warp = 16384.0f * math_sin(warp_seed);
            warped_angle = (s32)((f32)angle + warp);
            w->ta[j][k] = ring_a * math_sin(angle + 0x4000);
            w->tb[j][k] = ring_a * math_sin(angle);
            w->tc[j][k] = ring_b * math_sin(warped_angle + 0x4000);
            w->td[j][k] = ring_b * math_sin(warped_angle);
        }
    }
    s->k440 = 0.0f;
    s->k444 = (s->k0 * (f32)w->kfc) / 16384.0f;
    s->k448 = 0.0f;
}
