/*
 * Fills the four 16 x 33 tables of the layered discs in the work area: layer j (j = 0..15) has two circles
 * of 33 points, of the radii ra * progress * (j + 1) / 16 and rb * progress * (j + 1) / 16 (1.05 times that
 * on odd frames from stage 5), the second wobbling with the layer number (the angle moves by
 * 16384 * sin(spin angle)). Also fills the 17 alphas of the layers (full for the first 8, then fading
 * out) and the three scratch values.
 */
typedef struct FxDiscTabWork {
    /* 0x0000 */ u8 pad0[0xFC];
    /* 0x00FC */ s32 kfc;
    /* 0x0100 */ u8 pad100[4];
    /* 0x0104 */ s32 k104;
    /* 0x0108 */ u8 pad108[4];
    /* 0x010C */ f32 ta[16][33];
    /* 0x094C */ f32 tb[16][33];
    /* 0x118C */ f32 tc[16][33];
    /* 0x19CC */ f32 td[16][33];
    /* 0x220C */ u8 pad220c[4];
    /* 0x2210 */ f32 ra_unused;
} FxDiscTabWork;

typedef struct FxDiscTabView {
    /* 0x0000 */ u8 pad0[0x40];
    /* 0x0040 */ s32 frame;
    /* 0x0044 */ s32 stage;
    /* 0x0048 */ u8 pad48[0x2208 - 0x48];
    /* 0x2208 */ u8 pad2208[4];
    /* 0x220C */ s32 spin;
    /* 0x2210 */ f32 ra;
    /* 0x2214 */ f32 rb;
    /* 0x2218 */ s32 prog;
    /* 0x221C */ u8 pad221c[0x2237 - 0x221C];
    /* 0x2237 */ u8 amax;
    /* 0x2238 */ u8 alpha[17];
} FxDiscTabView;

typedef struct FxDiscTabScratch {
    /* 0x000 */ f32 k0;
    /* 0x004 */ u8 pad4[0x440 - 0x4];
    /* 0x440 */ f32 k440;
    /* 0x444 */ f32 k444;
    /* 0x448 */ f32 k448;
} FxDiscTabScratch;

static void fx_disc_tables_place(void* unused, FxDiscTabWork* w, FxDiscTabScratch* s)
{
    FxDiscTabView* v = (FxDiscTabView*)w;
    f32 fz;
    f32 fy;
    f32 f1;
    f32 ra;
    f32 rb;
    s32 i;
    s32 a;
    s32 j;
    s32 k;
    s32 b;
    s32 a3;
    s32 t;
    s32 a0;

    t = v->prog;
    ra = (v->ra * (f32)t) / 16384.0f;
    rb = (v->rb * (f32)t) / 16384.0f;
    a0 = v->spin * v->frame;
    if (v->stage >= 5) {
        if (v->frame % 2 != 0) {
            ra *= 1.05f;
            rb *= 1.05f;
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
        a3 = a0 + j * 0x2453;
        fz = ra * (f32)(j + 1) / 16.0f;
        fy = rb * (f32)(j + 1) / 16.0f;
        for (k = 0; k <= 32; k++) {
            a = (k * 0x10000) / 32;
            f1 = 16384.0f * math_sin(a3);
            b = (s32)((f32)a + f1);
            w->ta[j][k] = fz * math_sin(a + 0x4000);
            w->tb[j][k] = fz * math_sin(a);
            w->tc[j][k] = fy * math_sin(b + 0x4000);
            w->td[j][k] = fy * math_sin(b);
        }
    }
    s->k440 = 0.0f;
    s->k444 = (s->k0 * (f32)w->kfc) / 16384.0f;
    s->k448 = 0.0f;
}
