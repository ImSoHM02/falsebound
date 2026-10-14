/* Retargeted from fx_swarm256_place (same code at other offsets and constants). */
/*
 * Places the 256 sparks of a swarm: spark i lies on a sphere-like shell of radius k24cc * sin(progress), at
 * angles that advance by fixed steps per spark, lifted by a wobble of the progress, and is moved to its own
 * origin (reset to the effect position while the progress is 0 or less); its glow size and its alpha follow
 * the progress.
 */
typedef struct FxSwarm256Work_fxswarm256placer1 {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec pos;
    /* 0x024 */ u8 pad24[0x934];
    /* 0x958 */ Vec out[128];
    /* 0xF58 */ s32 prog[128];
    /* 0x1158 */ u8 pad1158[0x110];
    /* 0x1268 */ f32 k24cc;
    /* 0x126C */ f32 k24d0;
    /* 0x1270 */ f32 k24d4;
    /* 0x1274 */ u8 pad1274[0x3];
    /* 0x1277 */ u8 amax;
} FxSwarm256Work_fxswarm256placer1;

typedef struct FxSwarm256Scratch_fxswarm256placer1 {
    /* 0x000 */ u8 pad0[0xA80];
    /* 0xA80 */ Vec pts[128];
    /* 0x1080 */ f32 size[128];
    /* 0x1280 */ u8 pad1280[0x200];
    /* 0x1480 */ u8 alpha[128];
} FxSwarm256Scratch_fxswarm256placer1;

static void fx_swarm256_place_r1(void* unused, FxSwarm256Work_fxswarm256placer1* w, FxSwarm256Scratch_fxswarm256placer1* s)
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
    for (i = 0; i < 128; i++) {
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
