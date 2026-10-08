/* Retargeted from fx_trails_place (same code at other offsets and constants). */
/*
 * Positions of the 5 points of each of the 128 trails (FxTrailWork /
 * FxTrailScratch). Trail e has a progress value prog[e]; point k lags behind
 * it by k * step. The progress (clamped to 0..0x4000) drives the radius
 * (sin of progress + 90 degrees), a height wobble (sin of twice the
 * progress), and the fade-in of the alpha over the first half; the angles
 * advance by fixed steps per trail. live[e][k] is 0 for a point that has
 * reached the end of its path.
 */
typedef struct FxTrailWork_fxtrailsplacer1 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec center;
    /* 0x010 */ u8 pad10[0xC];
    /* 0x01C */ s32 prog[128];
    /* 0x21C */ u8 pad21C[0x100];
    /* 0x31C */ s32 base;
    /* 0x320 */ u8 pad320[0x4];
    /* 0x324 */ f32 radius;
    /* 0x328 */ u8 pad328[0x8];
    /* 0x330 */ s32 step;
    /* 0x334 */ f32 height;
    /* 0x338 */ u8 pad338[0xF];
    /* 0x347 */ u8 alpha;
} FxTrailWork_fxtrailsplacer1;

typedef struct FxTrailScratch_fxtrailsplacer1 {
    /* 0x000 */ Vec pos[128][2];
    /* 0xC00 */ u8 padC00[0x400];
    /* 0x1000 */ s32 live[128][2];
    /* 0x1400 */ u8 alpha[128][2];
} FxTrailScratch_fxtrailsplacer1;

static void fx_trails_place_r1(FxTrailHost* host, FxTrailWork_fxtrailsplacer1* w, FxTrailScratch_fxtrailsplacer1* s)
{
    s32 a;
    s32 b;
    s32 e;
    s32 k;
    s32 lag;
    s32 t;
    s32 base;
    f32 radius = w->radius;
    f32 hgt;
    f32 r;
    f32 py;
    f32 px;

    a = 0;
    b = 0;
    for (e = 0; e < 128; e++) {
        base = w->prog[e];
        lag = 0;
        for (k = 0; k <= 4; k++) {
            t = base - lag;
            if (t < 0) {
                t = 0;
                s->live[e][k] = 1;
            } else if (t < 0x4000) {
                s->live[e][k] = 1;
            } else {
                t = 0x4000;
                s->live[e][k] = 0;
            }
            if (t < 0x2000) {
                s->alpha[e][k] = w->alpha * t / 8192;
            } else {
                s->alpha[e][k] = w->alpha;
            }
            r = radius * fn_800A99F4(t + 0x4000);
            hgt = w->height * fn_800A99F4(t * 2);
            py = r * fn_800A99F4(a);
            px = r * fn_800A99F4(a + 0x4000);
            s->pos[e][k].x = px * fn_800A99F4(b);
            s->pos[e][k].y = py;
            s->pos[e][k].z = hgt + px * fn_800A99F4(b + 0x4000);
            PSVECAdd(&w->center, &s->pos[e][k], &s->pos[e][k]);
            lag += w->step;
        }
        a += 0x6385;
        b += 0x9364;
    }
}
