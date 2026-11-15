/*
 * The 32-orb ring of the z064 family (fx_orbs64_place_a at other offsets, 32 orbs, without the ring centre
 * offset): the orbs are born at the origin of the scratch and kept in `org1`, and every orb's position and trail
 * point is moved by its own birth position.
 */
typedef struct FxOrbs64WorkR1 {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ s32 frame;
    /* 0x04C */ u8 pad4C[0x6C - 0x4C];
    /* 0x06C */ Vec org1[32];
    /* 0x1EC */ s32 prog1[32];
    /* 0x26C */ f32 flick1;
    /* 0x270 */ u8 pad270[0x27C - 0x270];
    /* 0x27C */ f32 r1a;
    /* 0x280 */ f32 r1b;
    /* 0x284 */ f32 r1d;
    /* 0x288 */ f32 r1e;
    /* 0x28C */ f32 r1f;
    /* 0x290 */ u8 col1[4];
} FxOrbs64WorkR1;

typedef struct FxOrbs64ScratchR1 {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org;
    /* 0x010 */ u8 pad10[0x1C - 0x10];
    /* 0x01C */ Vec pos1[32];
    /* 0x19C */ Vec trail1[32];
    /* 0x31C */ f32 scale1[32];
    /* 0x39C */ u8 alpha1[32];
} FxOrbs64ScratchR1;

static void fx_orbs64_place_a_r1(void* unused, FxOrbs64WorkR1* w, FxOrbs64ScratchR1* s)
{
    s32 i;
    s32 progress;
    s32 shape_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 tmp2;
    f32 tmp;
    f32 lift;
    f64 wobble;
    f32 flat;
    f32 zero = 0.0f;

    for (i = 0; i < 32; i++) {
        progress = w->prog1[i];
        if (progress <= 0) {
            progress = 0;
            w->org1[i] = s->org;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        tmp = w->r1a + w->r1b * math_sin(shape_seed);
        tmp2 = math_sin(progress);
        lift = fx_fabs(tmp2 * tmp);
        tmp = w->r1b * math_sin(progress);
        flat = math_sin(shape_seed);
        flat = flat * tmp;
        wobble = __fabs(w->r1f * math_sin(size_seed));
        tmp = math_sin(progress);
        tmp = tmp * (w->r1e + (f32)wobble);
        s->scale1[i] = w->r1d + tmp;
        s->pos1[i].x = flat * math_sin(turn_seed);
        s->pos1[i].y = lift;
        s->pos1[i].z = flat * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->org1[i], &s->pos1[i], &s->pos1[i]);
        s->trail1[i].x = 1.2f * (flat * math_sin(turn_seed + 0x4853));
        s->trail1[i].y = 1.2f * lift;
        s->trail1[i].z = 1.2f * (flat * math_sin(turn_seed + 0x8853));
        PSVECAdd(&w->org1[i], &s->trail1[i], &s->trail1[i]);
        if (progress < 0x2000) {
            s->alpha1[i] = w->col1[3];
        } else {
            s->alpha1[i] = w->col1[3] * (0x4000 - progress) / 8192;
        }
        if (w->flick1 != zero) {
            if (w->frame % 2 != 0) {
                s->scale1[i] *= 1.2f;
                s->alpha1[i] *= 0.7f;
            }
        }
        size_seed += 0x5853;
        shape_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
