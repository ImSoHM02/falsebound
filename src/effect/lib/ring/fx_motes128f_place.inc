/*
 * Places the 128 motes of the b031 family's spray: mote i flies from a start point to an end point (both are
 * the host's two points plus a random-looking offset on a sphere, chosen when the mote is (re)started: its
 * `live` flag is 0) at the fraction progress / 0x4000. The glow size is a base plus the progress times a
 * wobbling rate, the alpha fades out over the last quarter of the progress. The angle seeds advance by fixed
 * steps per mote, like fx_motes128_place.
 */
typedef struct FxMotes128fWork {
    /* 0x0000 */ u8 pad0[0x20];
    /* 0x0020 */ Vec src;
    /* 0x002C */ Vec dst;
    /* 0x0038 */ u8 pad38[0x44 - 0x38];
    /* 0x0044 */ Vec start[128];
    /* 0x0644 */ Vec end[128];
    /* 0x0C44 */ s32 prog[128];
    /* 0x0E44 */ s16 live[128];
    /* 0x0F44 */ u8 padF44[4];
    /* 0x0F48 */ f32 r0;
    /* 0x0F4C */ f32 r1;
    /* 0x0F50 */ f32 r2;
    /* 0x0F54 */ f32 s0;
    /* 0x0F58 */ f32 s1;
    /* 0x0F5C */ f32 s2;
    /* 0x0F60 */ u8 padF60[0xF73 - 0xF60];
    /* 0x0F73 */ u8 amax;
} FxMotes128fWork;

typedef struct FxMotes128fScratch {
    /* 0x000 */ Vec pts[128];
    /* 0x600 */ f32 size[128];
    /* 0x800 */ u8 alpha[128];
} FxMotes128fScratch;

static void fx_motes128f_place(void* unused, FxMotes128fWork* w, FxMotes128fScratch* s)
{
    f32 k_pts;
    f32 k_size;
    Vec path;
    Vec offset;
    f32 radius;
    f64 wobble;
    f32 lift;
    f32 flat;
    s32 i;
    s32 progress;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;

    k_pts = 14336.0f;
    k_size = 16384.0f;
    for (i = 0; i < 128; i++) {
        progress = w->prog[i];
        if (progress <= 0) {
            progress = 0;
            w->live[i] = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        if (w->live[i] == 0) {
            progress = 0;
            w->start[i] = w->src;
            w->end[i] = w->dst;
            wobble = __fabs(w->r2 * math_sin(-size_seed));
            radius = w->r0;
            lift = radius * math_sin(tilt_seed + 0x4000);
            flat = radius * math_sin(tilt_seed);
            offset.x = flat * math_sin(turn_seed);
            offset.y = lift;
            offset.z = flat * math_sin(turn_seed + 0x4000);
            PSVECAdd(&offset, &w->start[i], &w->start[i]);
            radius = w->r0 + (w->r1 + (f32)wobble);
            lift = radius * math_sin(tilt_seed + 0x4000);
            flat = radius * math_sin(tilt_seed);
            offset.x = flat * math_sin(turn_seed);
            offset.y = lift;
            offset.z = flat * math_sin(turn_seed + 0x4000);
            PSVECAdd(&offset, &w->end[i], &w->end[i]);
            w->live[i] = 1;
        }
        PSVECSubtract(&w->end[i], &w->start[i], &path);
        s->pts[i].x = (path.x * (f32)progress) / k_pts;
        s->pts[i].y = (path.y * (f32)progress) / k_pts;
        s->pts[i].z = (path.z * (f32)progress) / k_pts;
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        wobble = __fabs(w->s2 * math_sin(size_seed));
        s->size[i] = w->s0 + (((f32)progress * (w->s1 + (f32)wobble)) / k_size);
        if (progress < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 4096;
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
