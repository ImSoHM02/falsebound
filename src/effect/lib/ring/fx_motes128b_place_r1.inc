/* Retargeted from fx_motes128b_place (same code at other offsets and constants). */
/*
 * Places the 128 motes of the b001 family's burst: mote i has the progress prog[i] (clamped to 0..0x4000); the
 * point is on a sphere around the work-area origin (radius k2A18 * sin(progress), two angle seeds advancing by
 * fixed steps per mote), the glow size is k2A1C + (k2A20 + k2A24 * sin(seed)) * sin(progress), and the two alphas
 * fade in and out over the progress.
 */
typedef struct FxMotes128bWork_fxmotes128bplacer1 {
    /* 0x000 */ u8 pad0[0x88];
    /* 0x088 */ Vec origin;
    /* 0x094 */ u8 pad94[0x1D90];
    /* 0x1E24 */ s32 prog[128];
    /* 0x2024 */ u8 pad2024[0x110];
    /* 0x2134 */ f32 k2A18;
    /* 0x2138 */ f32 k2A1C;
    /* 0x213C */ f32 k2A20;
    /* 0x2140 */ f32 k2A24;
    /* 0x2144 */ u8 pad2144[0x3];
    /* 0x2147 */ u8 amax1;
    /* 0x2148 */ u8 pad2148[0x3];
    /* 0x214B */ u8 amax2;
} FxMotes128bWork_fxmotes128bplacer1;

typedef struct FxMotes128bScratch_fxmotes128bplacer1 {
    /* 0x000 */ u8 pad0[0x2560];
    /* 0x2560 */ Vec pts[128];
    /* 0x2B60 */ f32 size[128];
    /* 0x2D60 */ u8 alpha1[128];
    /* 0x2DE0 */ u8 alpha2[128];
} FxMotes128bScratch_fxmotes128bplacer1;

static void fx_motes128b_place_r1(void* unused, FxMotes128bWork_fxmotes128bplacer1* w, FxMotes128bScratch_fxmotes128bplacer1* s)
{
    s32 i;
    s32 q;
    s32 r;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f32 f;
    f32 g;
    f32 h;
    f32 k;

    for (i = 0; i < 128; i++) {
        q = w->prog[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
        }
        f = w->k2A18 * fn_800A99F4(q);
        g = f * fn_800A99F4(c3 + 0x4000);
        h = f * fn_800A99F4(c3);
        k = w->k2A24 * fn_800A99F4(c1);
        k = w->k2A20 + k;
        f = fn_800A99F4(q);
        f = f * k;
        s->size[i] = w->k2A1C + f;
        s->pts[i].x = h * fn_800A99F4(c2);
        s->pts[i].y = g;
        s->pts[i].z = h * fn_800A99F4(c2 + 0x4000);
        PSVECAdd(&w->origin, &s->pts[i], &s->pts[i]);
        if (q < 0x2200) {
            s->alpha1[i] = w->amax1;
        } else {
            r = 0x3200 - q;
            if (r < 0) {
                r = 0;
            }
            s->alpha1[i] = (w->amax1 * r) / 3584;
        }
        if (q < 0x2000) {
            s->alpha2[i] = 0;
        } else if (q < 0x3000) {
            s->alpha2[i] = (w->amax2 * (q - 0x2000)) / 4096;
        } else {
            s->alpha2[i] = (w->amax2 * (0x4000 - q)) / 4096;
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}
