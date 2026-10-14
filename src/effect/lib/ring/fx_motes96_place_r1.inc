/* Retargeted from fx_motes96_place (same code at other offsets and constants). */
/*
 * Places the 96 motes of the b115 family's burst: like fx_motes128b_place (point on a sphere round the start
 * point, radius k2558 * sin(progress), glow size k255C + sin(progress) * (k2560 + k2564 * sin(seed)), two alphas
 * that rise and fall over the progress), but a mote at progress 0 restarts at the work area's source point and the
 * first alpha fades out at 0x3200 (down to 0 over 3584 steps).
 */
typedef struct FxMotes96Work_fxmotes96placer1 {
    /* 0x000 */ u8 pad0[0xD4];
    /* 0x0D4 */ Vec src;
    /* 0x0E0 */ u8 padE0[0x24A4];
    /* 0x2584 */ Vec start[96];
    /* 0x2A04 */ s32 prog[96];
    /* 0x2B84 */ u8 pad2B84[0xD0];
    /* 0x2C54 */ f32 k2558;
    /* 0x2C58 */ f32 k255C;
    /* 0x2C5C */ f32 k2560;
    /* 0x2C60 */ f32 k2564;
    /* 0x2C64 */ u8 pad2C64[0x3];
    /* 0x2C67 */ u8 amax1;
    /* 0x2C68 */ u8 pad2C68[0x3];
    /* 0x2C6B */ u8 amax2;
} FxMotes96Work_fxmotes96placer1;

typedef struct FxMotes96Scratch_fxmotes96placer1 {
    /* 0x000 */ u8 pad0[0x2DD0];
    /* 0x2DD0 */ Vec pts[96];
    /* 0x3250 */ f32 size[96];
    /* 0x33D0 */ u8 alpha1[96];
    /* 0x3430 */ u8 alpha2[96];
} FxMotes96Scratch_fxmotes96placer1;

static void fx_motes96_place_r1(void* unused, FxMotes96Work_fxmotes96placer1* w, FxMotes96Scratch_fxmotes96placer1* s)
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

    for (i = 0; i < 96; i++) {
        q = w->prog[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->start[i] = w->src;
        }
        f = w->k2558 * fn_800A99F4(q);
        g = f * fn_800A99F4(c3 + 0x4000);
        h = f * fn_800A99F4(c3);
        k = w->k2564 * fn_800A99F4(c1);
        k = w->k2560 + k;
        f = fn_800A99F4(q);
        f = f * k;
        s->size[i] = w->k255C + f;
        s->pts[i].x = h * fn_800A99F4(c2);
        s->pts[i].y = g;
        s->pts[i].z = h * fn_800A99F4(c2 + 0x4000);
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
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
