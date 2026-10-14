/*
 * Places the 128 motes of the b009 family's cloud: like fx_motes256_place, but a mote that restarts takes the one
 * source point of the work area, the glow size has a base (k2F2C + sin(progress) * (k2F30 + k2F34 * sin(seed))) and
 * the angle seeds advance by one step per mote.
 */
typedef struct FxMotes128dWork {
    /* 0x0000 */ u8 pad0[0x20];
    /* 0x0020 */ Vec src;
    /* 0x002C */ u8 pad2c[0x3C - 0x2C];
    /* 0x003C */ s32 frame;
    /* 0x0040 */ u8 pad40[0x2614 - 0x40];
    /* 0x2614 */ Vec start[128];
    /* 0x2C14 */ s32 prog[128];
    /* 0x2E14 */ u8 pad2e14[0x2F14 - 0x2E14];
    /* 0x2F14 */ f32 k2F14;
    /* 0x2F18 */ u8 pad2f18[0x2F28 - 0x2F18];
    /* 0x2F28 */ f32 k2F28;
    /* 0x2F2C */ f32 k2F2C;
    /* 0x2F30 */ f32 k2F30;
    /* 0x2F34 */ f32 k2F34;
    /* 0x2F38 */ u8 pad2f38[3];
    /* 0x2F3B */ u8 amax;
} FxMotes128dWork;

typedef struct FxMotes128dScratch {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec pts[128];
    /* 0x618 */ f32 size[128];
    /* 0x818 */ u8 alpha[128];
} FxMotes128dScratch;

static void fx_motes128d_place(void* unused, FxMotes128dWork* w, FxMotes128dScratch* s)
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
