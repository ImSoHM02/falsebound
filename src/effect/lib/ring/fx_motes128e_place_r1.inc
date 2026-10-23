/* Retargeted from fx_motes128e_place (same code at other offsets and constants). */
/*
 * Places the 128 motes of the b035 family's fountain: mote i has the time left r = 0x4000 - progress (progress
 * clamped to 0..0x4000); the radius is k2738 * (1 - cos(r)), the point is on the sphere round the scratch's origin
 * (+4) with two angle seeds that advance by fixed steps per mote, the glow size is k2740 + sin(r) * (k2744 + k2748 *
 * sin(seed) + k2754 * sin(seed + k274C)) and the alpha fades over the second half of r. While k2720 is set, odd
 * frames make the glow 1.2 times larger and the alpha 0.7 times.
 */
typedef struct FxMotes128eWork_fxmotes128eplacer1 {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xB14];
    /* 0xB54 */ s32 prog[48];
    /* 0xC14 */ u8 padC14[0x60];
    /* 0xC74 */ f32 k2720;
    /* 0xC78 */ u8 padC78[0x14];
    /* 0xC8C */ f32 k2738;
    /* 0xC90 */ u8 padC90[0x4];
    /* 0xC94 */ f32 k2740;
    /* 0xC98 */ f32 k2744;
    /* 0xC9C */ f32 k2748;
    /* 0xCA0 */ s32 k274C;
    /* 0xCA4 */ u8 padCA4[0x4];
    /* 0xCA8 */ f32 k2754;
    /* 0xCAC */ u8 padCAC[0x3];
    /* 0xCAF */ u8 amax;
} FxMotes128eWork_fxmotes128eplacer1;

typedef struct FxMotes128eScratch_fxmotes128eplacer1 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec org;
    /* 0x010 */ u8 pad10[0xEC];
    /* 0x0FC */ Vec pts[48];
    /* 0x33C */ f32 size[48];
    /* 0x3FC */ u8 alpha[48];
} FxMotes128eScratch_fxmotes128eplacer1;

static void fx_motes128e_place_r1(void* unused, FxMotes128eWork_fxmotes128eplacer1* w, FxMotes128eScratch_fxmotes128eplacer1* s)
{
    f32 one = 1.0f;
    f32 zero = 0.0f;
    s32 i;
    s32 q;
    s32 r;
    s32 c1 = 0x5863;
    s32 c2 = 0x2356;
    s32 c3 = 0x5423;
    f32 f;
    f32 g;
    f32 n;
    f32 h;
    f32 m;

    for (i = 0; i < 48; i++) {
        q = w->prog[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
        }
        r = 0x4000 - q;
        f = one - fn_800A99F4(r + 0x4000);
        f = w->k2738 * f;
        g = f * fn_800A99F4(c1 + 0x4000);
        h = f * fn_800A99F4(c1);
        n = w->k2754 * fn_800A99F4(w->k274C + c3);
        m = w->k2748 * fn_800A99F4(c3);
        m = w->k2744 + m + n;
        s->size[i] = w->k2740 + fn_800A99F4(r) * m;
        s->pts[i].x = h * fn_800A99F4(c2);
        s->pts[i].y = g;
        s->pts[i].z = h * fn_800A99F4(c2 + 0x4000);
        PSVECAdd(&s->org, &s->pts[i], &s->pts[i]);
        if (r < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - r)) / 8192;
        }
        if (w->k2720 != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] = s->size[i] * 1.2f;
                s->alpha[i] = (f32)s->alpha[i] * 0.7f;
            }
        }
        c3 += 0x5853;
        c1 += 0x2358;
        c2 += 0x5358;
    }
}
