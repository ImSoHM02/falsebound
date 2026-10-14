/* Retargeted from fx_motes128d_place (same code at other offsets and constants). */
/*
 * Places the 128 motes of the b009 family's cloud: like fx_motes256_place, but a mote that restarts takes the one
 * source point of the work area, the glow size has a base (k2F2C + sin(progress) * (k2F30 + k2F34 * sin(seed))) and
 * the angle seeds advance by one step per mote.
 */
typedef struct FxMotes128dWork_fxmotes128dplacer1 {
    /* 0x000 */ u8 pad0[0x9C];
    /* 0x09C */ Vec src;
    /* 0x0A8 */ u8 padA8[0x1C];
    /* 0x0C4 */ s32 frame;
    /* 0x0C8 */ u8 padC8[0x1C3C];
    /* 0x1D04 */ Vec start[128];
    /* 0x2304 */ s32 prog[128];
    /* 0x2504 */ u8 pad2504[0x100];
    /* 0x2604 */ f32 k2F14;
    /* 0x2608 */ u8 pad2608[0x10];
    /* 0x2618 */ f32 k2F28;
    /* 0x261C */ f32 k2F2C;
    /* 0x2620 */ f32 k2F30;
    /* 0x2624 */ f32 k2F34;
    /* 0x2628 */ u8 pad2628[0x3];
    /* 0x262B */ u8 amax;
} FxMotes128dWork_fxmotes128dplacer1;

typedef struct FxMotes128dScratch_fxmotes128dplacer1 {
    /* 0x000 */ u8 pad0[0x1200];
    /* 0x1200 */ Vec pts[128];
    /* 0x1800 */ f32 size[128];
    /* 0x1A00 */ u8 pad1A00[0x200];
    /* 0x1C00 */ u8 alpha[128];
} FxMotes128dScratch_fxmotes128dplacer1;

static void fx_motes128d_place_r1(void* unused, FxMotes128dWork_fxmotes128dplacer1* w, FxMotes128dScratch_fxmotes128dplacer1* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 q;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f32 f;
    f32 g;
    f32 h;
    f32 m;

    for (i = 0; i < 128; i++) {
        q = w->prog[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->start[i] = w->src;
        }
        f = w->k2F28 * fn_800A99F4(q);
        g = f * fn_800A99F4(c3 + 0x4000);
        h = f * fn_800A99F4(c3);
        m = w->k2F34 * fn_800A99F4(c1);
        m = w->k2F30 + m;
        f = fn_800A99F4(q);
        f = f * m;
        s->size[i] = w->k2F2C + f;
        s->pts[i].x = h * fn_800A99F4(c2);
        s->pts[i].y = g;
        s->pts[i].z = h * fn_800A99F4(c2 + 0x4000);
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (q < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - q)) / 8192;
        }
        if (w->k2F14 != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.4f;
            }
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}
