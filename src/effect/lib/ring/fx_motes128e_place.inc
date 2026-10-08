/*
 * Places the 128 motes of the b035 family's fountain: mote i has the time left r = 0x4000 - progress (progress
 * clamped to 0..0x4000); the radius is k2738 * (1 - cos(r)), the point is on the sphere round the scratch's origin
 * (+4) with two angle seeds that advance by fixed steps per mote, the glow size is k2740 + sin(r) * (k2744 + k2748 *
 * sin(seed) + k2754 * sin(seed + k274C)) and the alpha fades over the second half of r. While k2720 is set, odd
 * frames make the glow 1.2 times larger and the alpha 0.7 times.
 */
typedef struct FxMotes128eWork {
    /* 0x0000 */ u8 pad0[0x3C];
    /* 0x003C */ s32 frame;
    /* 0x0040 */ u8 pad40[0x2420 - 0x40];
    /* 0x2420 */ s32 prog[128];
    /* 0x2620 */ u8 pad2620[0x2720 - 0x2620];
    /* 0x2720 */ f32 k2720;
    /* 0x2724 */ u8 pad2724[0x2738 - 0x2724];
    /* 0x2738 */ f32 k2738;
    /* 0x273C */ u8 pad273c[4];
    /* 0x2740 */ f32 k2740;
    /* 0x2744 */ f32 k2744;
    /* 0x2748 */ f32 k2748;
    /* 0x274C */ s32 k274C;
    /* 0x2750 */ u8 pad2750[4];
    /* 0x2754 */ f32 k2754;
    /* 0x2758 */ u8 pad2758[3];
    /* 0x275B */ u8 amax;
} FxMotes128eWork;

typedef struct FxMotes128eScratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec org;
    /* 0x0010 */ u8 pad10[0x144 - 0x10];
    /* 0x0144 */ Vec pts[128];
    /* 0x0744 */ f32 size[128];
    /* 0x0944 */ u8 alpha[128];
} FxMotes128eScratch;

static void fx_motes128e_place(void* unused, FxMotes128eWork* w, FxMotes128eScratch* s)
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

    for (i = 0; i < 128; i++) {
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
        c1 += 0x2358;
        c2 += 0x5358;
        c3 += 0x5853;
    }
}
