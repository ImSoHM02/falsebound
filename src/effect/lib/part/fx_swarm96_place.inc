/*
 * Places the 96 trailing sparks of a swarm: spark i has two points on a sphere of radius k3ec * sin(q) round
 * the effect centre (q is the spark progress, 0xA00 less for the second point; the angles come from fixed
 * offsets per spark), a glow size of 1 and an alpha that is full until the progress reaches 0x2000.
 */
typedef struct FxSwarm96Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ u8 pad20[0xE8 - 0x20];
    /* 0x0E8 */ s32 prog[96];
    /* 0x268 */ u8 pad268[0x3EC - 0x268];
    /* 0x3EC */ f32 k3ec;
    /* 0x3F0 */ u8 pad3f0[0x3FA - 0x3F0];
    /* 0x3FA */ u8 amax;
} FxSwarm96Work;

typedef struct FxSwarm96Scratch {
    /* 0x0000 */ u8 pad0[0x119C];
    /* 0x119C */ Vec pts[96][2];
    /* 0x1A9C */ f32 size[96];
    /* 0x1C1C */ u8 alpha[96];
} FxSwarm96Scratch;

static void fx_swarm96_place(void* unused, FxSwarm96Work* w, FxSwarm96Scratch* s)
{
    f32 one = 1.0f;
    s32 i;
    s32 j;
    s32 p;
    s32 q;
    s32 a1;
    s32 a2;
    s32 b1;
    s32 b2;
    f32 f;
    f32 y;
    f32 x;

    a1 = 0x12845;
    a2 = 0x2AF5E;
    for (i = 0; i < 96; i++) {
        p = w->prog[i];
        if (p < 0) {
            p = 0;
        }
        if (p > 0x4000) {
            p = 0x4000;
        }
        q = p;
        b1 = a1 + ((7 + i) % 3) * 0x2356;
        b2 = a2 + ((7 + i) % 5) * 0x1235;
        for (j = 0; j < 2; j++) {
            if (q < 0) {
                q = 0;
            }
            if (q > 0x4000) {
                q = 0x4000;
            }
            f = w->k3ec * fn_800A99F4(q);
            y = f * fn_800A99F4(b1);
            x = f * fn_800A99F4(b1 + 0x4000);
            s->pts[i][j].x = x * fn_800A99F4(b2);
            s->pts[i][j].y = y;
            s->pts[i][j].z = x * fn_800A99F4(b2 + 0x4000);
            PSVECAdd(&w->center, &s->pts[i][j], &s->pts[i][j]);
            q -= 0xA00;
        }
        s->size[i] = one;
        if (p < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - p)) / 16384;
        }
        a1 += 0x2A53;
        a2 += 0x6232;
    }
}
