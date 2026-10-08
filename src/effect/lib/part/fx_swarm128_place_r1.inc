/* Retargeted from fx_swarm128_place (same code at other offsets and constants). */
/*
 * Places the 128 sparks of a swarm (the b032 family; like fx_swarm256_place): spark i lies on a shell of
 * radius k3468 * sin(progress) at angles that advance by fixed steps per spark, lifted by a wobble, and is
 * moved to its own origin (reset to one of two start points, by parity of i, while the progress is 0 or less).
 * Glow size and alpha follow the progress; when k3450 is set, odd frames enlarge the glow by 1.2 and dim the
 * alpha by 0.7.
 */
typedef struct FxSwarm128Work_fxswarm128placer1 {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ s32 frame;
    /* 0x044 */ u8 pad44[0x2B74];
    /* 0x2BB8 */ Vec start[2];
    /* 0x2BD0 */ Vec org[128];
    /* 0x31D0 */ s32 prog[128];
    /* 0x33D0 */ u8 pad33D0[0x100];
    /* 0x34D0 */ f32 k3450;
    /* 0x34D4 */ u8 pad34D4[0x14];
    /* 0x34E8 */ f32 k3468;
    /* 0x34EC */ f32 k346c;
    /* 0x34F0 */ f32 k3470;
    /* 0x34F4 */ f32 k3474;
    /* 0x34F8 */ u8 pad34F8[0x3];
    /* 0x34FB */ u8 amax;
} FxSwarm128Work_fxswarm128placer1;

typedef struct FxSwarm128Scratch_fxswarm128placer1 {
    /* 0x000 */ u8 pad0[0x460];
    /* 0x460 */ Vec pts[128];
    /* 0xA60 */ f32 size[128];
    /* 0xC60 */ u8 alpha[128];
} FxSwarm128Scratch_fxswarm128placer1;

static void fx_swarm128_place_r1(void* unused, FxSwarm128Work_fxswarm128placer1* w, FxSwarm128Scratch_fxswarm128placer1* s)
{
    f32 zero = 0.0f;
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
            w->org[i] = w->start[i % 2];
        }
        r = w->k3468 * fn_800A99F4(p);
        y = r * fn_800A99F4(a1 + 0x4000);
        x = r * fn_800A99F4(a1);
        f2 = w->k3474;
        f1 = f2 * fn_800A99F4(a3);
        r = w->k3470 + f1;
        f1 = fn_800A99F4(p) * r;
        s->size[i] = w->k346c + f1;
        s->pts[i].x = x * fn_800A99F4(a2);
        s->pts[i].y = y;
        s->pts[i].z = x * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
        if (p < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - p)) / 8192;
        }
        if (w->k3450 != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] = s->size[i] * 1.2f;
                s->alpha[i] = (f32)s->alpha[i] * 0.7f;
            }
        }
        a1 += 0x2358;
        a2 += 0x5358;
        a3 += 0x5853;
    }
}
