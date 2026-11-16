/* Same code as fx_pairs160_place, with other field offsets and constants. */
/*
 * Places the 160 spark pairs of the b078 family: spark i has the time left remain = 0x4000 - progress (progress
 * clamped to 0..0x4000); its two points are on the XZ plane round the work-area position, the radius being
 * radius_base + radius_swing * sin(remain) and the angle a seed that accelerates from spark to spark (the second point 0x4358 and
 * 0x8358 further round), the glow size is size_base + size_swing * sin(remain) and the alpha is constant until r reaches 0x2000,
 * then fades.
 */
typedef struct FxPairs160PlaceR3Work {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ Vec pos;
    /* 0x054 */ u8 pad54[0x10];
    /* 0x064 */ s32 k60;
    /* 0x068 */ u8 pad68[0xA0];
    /* 0x108 */ s32 fade;
    /* 0x10C */ u8 pad10C[0x1A8];
    /* 0x2B4 */ s32 prog[160];
    /* 0x534 */ u8 pad534[0x4];
    /* 0x538 */ s32 turn_rate;
    /* 0x53C */ f32 radius_base;
    /* 0x540 */ f32 radius_swing;
    /* 0x544 */ u8 pad544[0x4];
    /* 0x548 */ f32 size_base;
    /* 0x54C */ f32 size_swing;
    /* 0x550 */ u8 pad550[0x7];
    /* 0x557 */ u8 amax;
} FxPairs160PlaceR3Work;

typedef struct FxPairs160PlaceR3Scratch {
    /* 0x000 */ u8 pad0[0x485C];
    /* 0x485C */ Vec pts1[160];
    /* 0x4FDC */ f32 size[160];
    /* 0x525C */ u8 alpha[160];
    /* 0x52FC */ Vec pts2[160];
} FxPairs160PlaceR3Scratch;

static void fx_pairs160_place_r3(void* unused, FxPairs160PlaceR3Work* w, FxPairs160PlaceR3Scratch* s)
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
