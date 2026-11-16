/* Same code as fx_disc_tables_place, with other field offsets and constants. */
/*
 * Fills the four 16 x 33 tables of the layered discs in the work area: layer j (j = 0..15) has two circles
 * of 33 points, of the radii rad_a * progress * (j + 1) / 16 and rad_b * progress * (j + 1) / 16 (1.05 times that
 * on odd frames from stage 5), the second wobbling with the layer number (the angle moves by
 * 16384 * sin(spin angle)). Also fills the 17 alphas of the layers (full for the first 8, then fading
 * out) and the three scratch values.
 */
typedef struct FxDiscTablesPlaceR1Work {
    /* 0x000 */ u8 pad0[0x98];
    /* 0x098 */ s32 along;
    /* 0x09C */ u8 pad9C[0x4];
    /* 0x0A0 */ s32 fade;
    /* 0x0A4 */ u8 padA4[0x4];
    /* 0x0A8 */ f32 ring_a_x[16][33];
    /* 0x8E8 */ f32 ring_a_z[16][33];
    /* 0x1128 */ f32 ring_b_x[16][33];
    /* 0x1968 */ f32 ring_b_z[16][33];
} FxDiscTablesPlaceR1Work;

typedef struct FxDiscTablesPlaceR1Scratch {
    /* 0x000 */ f32 len;
    /* 0x004 */ f32 disc_x;
    /* 0x008 */ f32 disc_y;
    /* 0x00C */ f32 disc_z;
} FxDiscTablesPlaceR1Scratch;

typedef struct FxDiscTablesPlaceR1TabView {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ s32 frame;
    /* 0x044 */ s32 stage;
    /* 0x048 */ u8 pad48[0x2160];
    /* 0x21A8 */ s32 spin;
    /* 0x21AC */ f32 rad_a;
    /* 0x21B0 */ f32 rad_b;
    /* 0x21B4 */ s32 prog;
    /* 0x21B8 */ u8 pad21B8[0x1B];
    /* 0x21D3 */ u8 amax;
    /* 0x21D4 */ u8 alpha[17];
} FxDiscTablesPlaceR1TabView;

static void fx_disc_tables_place_r1(void* unused, FxDiscTablesPlaceR1Work* w, FxDiscTablesPlaceR1Scratch* s)
{
    FxDiscTablesPlaceR1TabView* v = (FxDiscTablesPlaceR1TabView*)w;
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
    rad_a = (v->rad_a * (f32)progress) / 16384.0f;
    rad_b = (v->rad_b * (f32)progress) / 16384.0f;
    spin_base = v->spin * v->frame;
    if (v->stage >= 5) {
        if (v->frame % 2 != 0) {
            rad_a *= 1.05f;
            rad_b *= 1.05f;
        }
    }
    for (i = 0; i < 17; i++) {
        if (i < 8) {
            v->alpha[i] = (v->amax * w->fade) / 16384;
        } else {
            v->alpha[i] = (w->fade * (v->amax - (v->amax * (i - 8)) / 8)) / 16384;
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
            w->ring_a_x[j][k] = ring_a * math_sin(angle + 0x4000);
            w->ring_a_z[j][k] = ring_a * math_sin(angle);
            w->ring_b_x[j][k] = ring_b * math_sin(warped_angle + 0x4000);
            w->ring_b_z[j][k] = ring_b * math_sin(warped_angle);
        }
    }
    s->disc_x = 0.0f;
    s->disc_y = (s->len * (f32)w->along) / 16384.0f;
    s->disc_z = 0.0f;
}
