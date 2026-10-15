/* Retargeted from fx_funnel_orbs40 (same code at other offsets and constants). */
/*
 * The 40-orb variant of the funnel orbs (state at +0xB78 of the work area):
 * like fx_funnel_orbs, each orb gets two positions: the spiral point and a
 * second point (the same radius scaled by 1.2, at another angle phase),
 * both relative to the orb's origin. The scale uses the absolute value of a
 * sine wobble. The alpha ramps like in fx_funnel_orbs; `flicker` makes odd
 * frames enlarge the scale by 1.2 and dim the alpha to 0.7.
 */
typedef struct FxFn40Work_fxfunnelorbs40r1 {
    /* 0x000 */ u8 pad0[0x64];
    /* 0x064 */ s32 frame;
    /* 0x068 */ s32 mode;
    /* 0x06C */ u8 pad6C[0x954];
    /* 0x9C0 */ Vec pos[40];
    /* 0xBA0 */ s32 prog[40];
    /* 0xC40 */ f32 flicker;
    /* 0xC44 */ u8 padC44[0xC];
    /* 0xC50 */ f32 kr;
    /* 0xC54 */ f32 kh0;
    /* 0xC58 */ f32 kh1;
    /* 0xC5C */ f32 kw;
    /* 0xC60 */ u8 padC60[0x3];
    /* 0xC63 */ u8 alpha;
} FxFn40Work_fxfunnelorbs40r1;

static void fx_funnel_orbs40_r1(void* unused, FxFn40Work_fxfunnelorbs40r1* w, FxFn40Scratch* s)
{
    s32 e;
    s32 t;
    s32 r;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 rad;
    f32 sy;
    f32 sx;
    f32 k = 1.2f;

    for (e = 0; e < 40; e++) {
        t = w->prog[e];
        if (t <= 0) {
            w->pos[e] = s->origin;
            t = 0;
        } else if (t > 0x4000) {
            t = 0x4000;
        }
        if (w->mode < 2) {
            w->pos[e] = s->origin;
            r = 0x4000 - t;
        } else {
            r = t;
        }
        rad = w->kr * fn_800A99F4(r);
        sy = rad * fn_800A99F4(a + 0x4000);
        sx = rad * fn_800A99F4(a);
        s->scale[e] = w->kh0 + fn_800A99F4(r) * (w->kh1 + (f32)fx_fabs(w->kw * fn_800A99F4(c)));
        s->pos2[e].x = sx * fn_800A99F4(b);
        s->pos2[e].y = sy;
        s->pos2[e].z = sx * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->pos[e], &s->pos2[e], &s->pos2[e]);
        s->pos3[e].x = k * (sx * fn_800A99F4(b + 0x4853));
        s->pos3[e].y = k * sy;
        s->pos3[e].z = k * (sx * fn_800A99F4(b + 0x10000 - 0x77AD));
        PSVECAdd(&w->pos[e], &s->pos3[e], &s->pos3[e]);
        if (r < 0x2000) {
            s->alpha[e] = w->alpha;
        } else {
            s->alpha[e] = w->alpha * (0x4000 - r) / 8192;
        }
        if (w->flicker && w->frame % 2 != 0) {
            s->scale[e] *= 1.2f;
            s->alpha[e] *= 0.7f;
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
