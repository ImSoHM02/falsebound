/*
 * Places the 160 spark pairs of the b078 family: spark i has the time left remain = 0x4000 - progress (progress
 * clamped to 0..0x4000); its two points are on the XZ plane round the work-area position, the radius being
 * radius_base + radius_swing * sin(remain) and the angle a seed that accelerates from spark to spark (the second point
 * 0x4358 and 0x8358 further round), the glow size is size_base + size_swing * sin(remain) and the alpha is constant
 * until r reaches 0x2000, then fades.
 */
typedef struct FxPairs160Work {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ Vec pos;
    /* 0x050 */ u8 pad50[0x60 - 0x50];
    /* 0x060 */ s32 k60;
    /* 0x064 */ u8 pad64[0x98 - 0x64];
    /* 0x098 */ s32 fade;
    /* 0x09C */ u8 pad9c[0x284 - 0x9C];
    /* 0x284 */ s32 prog[160];
    /* 0x504 */ u8 pad504[4];
    /* 0x508 */ s32 turn_rate;
    /* 0x50C */ f32 radius_base;
    /* 0x510 */ f32 radius_swing;
    /* 0x514 */ u8 pad514[4];
    /* 0x518 */ f32 size_base;
    /* 0x51C */ f32 size_swing;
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
    s32 seed_step;
    s32 angle;
    s32 i;
    s32 remain;
    s32 turn_seed = 0x8352;
    s32 turn_base = w->turn_rate * w->k60;
    s32 progress;
    s32 alpha_full = (w->amax * w->fade) / 16384;
    f32 grow;
    f32 radius;

    for (i = 0, seed_step = 0; i < 160; i++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        remain = 0x4000 - progress;
        grow = w->radius_swing * math_sin(remain);
        angle = turn_seed + turn_base;
        radius = w->radius_base + grow;
        s->pts1[i].x = radius * math_sin(angle);
        s->pts1[i].y = 4.0f;
        s->pts1[i].z = radius * math_sin(angle + 0x4000);
        PSVECAdd(&w->pos, &s->pts1[i], &s->pts1[i]);
        s->pts2[i].x = radius * math_sin(angle + 0x4358);
        s->pts2[i].y = 4.0f;
        s->pts2[i].z = radius * math_sin(angle + 0x8358);
        PSVECAdd(&w->pos, &s->pts2[i], &s->pts2[i]);
        s->size[i] = w->size_base + w->size_swing * math_sin(remain);
        if (remain < 0x2000) {
            s->alpha[i] = alpha_full;
        } else {
            s->alpha[i] = (alpha_full * (0x4000 - remain)) / 8192;
        }
        turn_seed += seed_step;
        seed_step += 0x075CA41F;
    }
}
