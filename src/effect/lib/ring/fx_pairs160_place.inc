/*
 * Places the 160 spark pairs of the b078 family: spark i has the time left r = 0x4000 - progress (progress
 * clamped to 0..0x4000); its two points are on the XZ plane round the work-area position, the radius being
 * k50C + k510 * sin(r) and the angle a seed that accelerates from spark to spark (the second point 0x4358 and
 * 0x8358 further round), the glow size is k518 + k51C * sin(r) and the alpha is constant until r reaches 0x2000,
 * then fades.
 */
typedef struct FxPairs160Work {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ Vec pos;
    /* 0x050 */ u8 pad50[0x60 - 0x50];
    /* 0x060 */ s32 k60;
    /* 0x064 */ u8 pad64[0x98 - 0x64];
    /* 0x098 */ s32 k98;
    /* 0x09C */ u8 pad9c[0x284 - 0x9C];
    /* 0x284 */ s32 prog[160];
    /* 0x504 */ u8 pad504[4];
    /* 0x508 */ s32 k508;
    /* 0x50C */ f32 k50C;
    /* 0x510 */ f32 k510;
    /* 0x514 */ u8 pad514[4];
    /* 0x518 */ f32 k518;
    /* 0x51C */ f32 k51C;
    /* 0x520 */ u8 pad520[7];
    /* 0x527 */ u8 amax;
} FxPairs160Work;

typedef struct FxPairs160Scratch {
    /* 0x0000 */ u8 pad0[0x68F4];
    /* 0x68F4 */ Vec pts1[160];
    /* 0x7074 */ f32 size[160];
    /* 0x72F4 */ u8 alpha[160];
    /* 0x7394 */ Vec pts2[160];
} FxPairs160Scratch;

static void fx_pairs160_place(void* unused, FxPairs160Work* w, FxPairs160Scratch* s)
{
    s32 d;
    s32 t;
    s32 i;
    s32 r;
    s32 c = 0x8352;
    s32 base = w->k508 * w->k60;
    s32 q;
    s32 al = (w->amax * w->k98) / 16384;
    f32 f;
    f32 g;

    for (i = 0, d = 0; i < 160; i++) {
        q = w->prog[i];
        if (q < 0) {
            q = 0;
        } else if (q > 0x4000) {
            q = 0x4000;
        }
        r = 0x4000 - q;
        f = w->k510 * fn_800A99F4(r);
        t = c + base;
        g = w->k50C + f;
        s->pts1[i].x = g * fn_800A99F4(t);
        s->pts1[i].y = 4.0f;
        s->pts1[i].z = g * fn_800A99F4(t + 0x4000);
        PSVECAdd(&w->pos, &s->pts1[i], &s->pts1[i]);
        s->pts2[i].x = g * fn_800A99F4(t + 0x4358);
        s->pts2[i].y = 4.0f;
        s->pts2[i].z = g * fn_800A99F4(t + 0x8358);
        PSVECAdd(&w->pos, &s->pts2[i], &s->pts2[i]);
        s->size[i] = w->k518 + w->k51C * fn_800A99F4(r);
        if (r < 0x2000) {
            s->alpha[i] = al;
        } else {
            s->alpha[i] = (al * (0x4000 - r)) / 8192;
        }
        c += d;
        d += 0x075CA41F;
    }
}
