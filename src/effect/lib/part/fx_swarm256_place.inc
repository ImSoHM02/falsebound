/*
 * Places the 256 sparks of a swarm: spark i lies on a sphere-like shell of radius k24cc * sin(progress), at
 * angles that advance by fixed steps per spark, lifted by a wobble of the progress, and is moved to its own
 * origin (reset to the effect position while the progress is 0 or less); its glow size and its alpha follow
 * the progress.
 */
typedef struct FxSwarm256Work {
    /* 0x0000 */ u8 pad0[0x18];
    /* 0x0018 */ Vec pos;
    /* 0x0024 */ u8 pad24[0x12BC - 0x24];
    /* 0x12BC */ Vec out[256];
    /* 0x1EBC */ s32 prog[256];
    /* 0x22BC */ u8 pad22bc[0x24CC - 0x22BC];
    /* 0x24CC */ f32 k24cc;
    /* 0x24D0 */ f32 k24d0;
    /* 0x24D4 */ f32 k24d4;
    /* 0x24D8 */ u8 pad24d8[3];
    /* 0x24DB */ u8 amax;
} FxSwarm256Work;

typedef struct FxSwarm256Scratch {
    /* 0x0000 */ u8 pad0[0x1500];
    /* 0x1500 */ Vec pts[256];
    /* 0x2100 */ f32 size[256];
    /* 0x2500 */ u8 pad2500[0x2900 - 0x2500];
    /* 0x2900 */ u8 alpha[256];
} FxSwarm256Scratch;

static void fx_swarm256_place(void* unused, FxSwarm256Work* w, FxSwarm256Scratch* s)
{
    s32 i;
    s32 p;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 r;
    f32 y;
    f32 x;
    f32 f1;
    f32 f2;

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    for (i = 0; i < 256; i++) {
        p = w->prog[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->out[i] = w->pos;
        }
        r = w->k24cc * fn_800A99F4(p);
        y = r * fn_800A99F4(a1 + 0x4000);
        x = r * fn_800A99F4(a1);
        f2 = w->k24d0 * fn_800A99F4(a3);
        f2 = w->k24d4 + f2;
        f1 = fn_800A99F4(p);
        s->size[i] = f1 * f2;
        s->pts[i].x = x * fn_800A99F4(a2);
        s->pts[i].y = y;
        s->pts[i].z = x * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&w->out[i], &s->pts[i], &s->pts[i]);
        if (p < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - p)) / 8192;
        }
        a3 += 0x5853;
        a1 += 0x2358;
        a2 += 0x5358;
    }
}
