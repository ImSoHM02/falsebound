/*
 * Places the 256 motes of the b091 family's cloud: mote i has the progress prog[i] (a mote at 0 restarts at one
 * of the nsrc source points, round robin), flies on a sphere round its start (radius k129C * sin(progress)) with
 * three angle seeds that advance by nsrc fixed steps per mote, a glow size sin(progress) * (k12A4 + k12A0 *
 * sin(seed)) (grown by 1.4 on odd frames while k1288 is set) and an alpha that fades over the second half.
 */
typedef struct FxMotes256Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ s32 frame;
    /* 0x018 */ u8 pad18[0x24 - 0x18];
    /* 0x024 */ Vec src[5];
    /* 0x060 */ u8 pad60[0x84 - 0x60];
    /* 0x084 */ s32 nsrc;
    /* 0x088 */ Vec start[256];
    /* 0xC88 */ s32 prog[256];
    /* 0x1088 */ u8 pad1088[0x1288 - 0x1088];
    /* 0x1288 */ f32 k1288;
    /* 0x128C */ u8 pad128c[0x129C - 0x128C];
    /* 0x129C */ f32 k129C;
    /* 0x12A0 */ f32 k12A0;
    /* 0x12A4 */ f32 k12A4;
    /* 0x12A8 */ u8 pad12a8[3];
    /* 0x12AB */ u8 amax;
} FxMotes256Work;

typedef struct FxMotes256Scratch {
    /* 0x0000 */ Vec pts[256];
    /* 0x0C00 */ f32 size[256];
    /* 0x1000 */ u8 pad1000[0x400];
    /* 0x1400 */ u8 alpha[256];
} FxMotes256Scratch;

static void fx_motes256_place(void* unused, FxMotes256Work* w, FxMotes256Scratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 progress;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 tmp;
    f32 lift;
    f32 size_wobble;
    f32 glow_span;
    f32 flat;

    for (i = 0; i < 256; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->start[i] = w->src[FX_MOD(i, w->nsrc)];
        }
        tmp = w->k129C * math_sin(progress);
        lift = tmp * math_sin(tilt_seed + 0x4000);
        flat = tmp * math_sin(tilt_seed);
        size_wobble = w->k12A0 * math_sin(size_seed);
        glow_span = w->k12A4 + size_wobble;
        tmp = math_sin(progress);
        s->size[i] = tmp * glow_span;
        s->pts[i].x = flat * math_sin(turn_seed);
        s->pts[i].y = lift;
        s->pts[i].z = flat * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 8192;
        }
        if (w->k1288 != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.4f;
            }
        }
        size_seed += w->nsrc * 0x5853;
        tilt_seed += w->nsrc * 0x2358;
        turn_seed += w->nsrc * 0x5358;
    }
}
