/* Same code as fx_motes96_place, with other field offsets and constants. */
/*
 * Places the 96 motes of the b115 family's burst: like fx_motes128b_place (point on a sphere round the start
 * point, radius `radius` * sin(progress), glow size size_base + sin(progress) * (size_swing + size_wobble * sin(seed)),
 * two alphas that rise and fall over the progress), but a mote at progress 0 restarts at the work area's source point
 * and the first alpha fades out at 0x3200 (down to 0 over 3584 steps).
 */
typedef struct FxMotes96PlaceR1Work {
    /* 0x000 */ u8 pad0[0xD4];
    /* 0x0D4 */ Vec src;
    /* 0x0E0 */ u8 padE0[0x24A4];
    /* 0x2584 */ Vec start[96];
    /* 0x2A04 */ s32 prog[96];
    /* 0x2B84 */ u8 pad2B84[0xD0];
    /* 0x2C54 */ f32 radius;
    /* 0x2C58 */ f32 size_base;
    /* 0x2C5C */ f32 size_swing;
    /* 0x2C60 */ f32 size_wobble;
    /* 0x2C64 */ u8 pad2C64[0x3];
    /* 0x2C67 */ u8 amax1;
    /* 0x2C68 */ u8 pad2C68[0x3];
    /* 0x2C6B */ u8 amax2;
} FxMotes96PlaceR1Work;

typedef struct FxMotes96PlaceR1Scratch {
    /* 0x000 */ u8 pad0[0x2DD0];
    /* 0x2DD0 */ Vec pts[96];
    /* 0x3250 */ f32 size[96];
    /* 0x33D0 */ u8 alpha1[96];
    /* 0x3430 */ u8 alpha2[96];
} FxMotes96PlaceR1Scratch;

static void fx_motes96_place_r1(void* unused, FxMotes96PlaceR1Work* w, FxMotes96PlaceR1Scratch* s)
{
    s32 i;
    s32 progress;
    s32 fade_left;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 tmp;
    f32 lift;
    f32 flat;
    f32 glow_span;

    for (i = 0; i < 96; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->start[i] = w->src;
        }
        tmp = w->radius * math_sin(progress);
        lift = tmp * math_sin(tilt_seed + 0x4000);
        flat = tmp * math_sin(tilt_seed);
        glow_span = w->size_wobble * math_sin(size_seed);
        glow_span = w->size_swing + glow_span;
        tmp = math_sin(progress);
        tmp = tmp * glow_span;
        s->size[i] = w->size_base + tmp;
        s->pts[i].x = flat * math_sin(turn_seed);
        s->pts[i].y = lift;
        s->pts[i].z = flat * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x2200) {
            s->alpha1[i] = w->amax1;
        } else {
            fade_left = 0x3200 - progress;
            if (fade_left < 0) {
                fade_left = 0;
            }
            s->alpha1[i] = (w->amax1 * fade_left) / 3584;
        }
        if (progress < 0x2000) {
            s->alpha2[i] = 0;
        } else if (progress < 0x3000) {
            s->alpha2[i] = (w->amax2 * (progress - 0x2000)) / 4096;
        } else {
            s->alpha2[i] = (w->amax2 * (0x4000 - progress)) / 4096;
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
