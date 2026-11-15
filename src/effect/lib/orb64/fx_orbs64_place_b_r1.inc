/*
 * The 32-orb second ring of the z064 family (fx_orbs64_place_b at other offsets): no constant raise, the height is
 * the wobble term alone, and every orb's position is moved by its own birth position.
 */
typedef struct FxOrbs64WorkR2 {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ s32 frame;
    /* 0x04C */ u8 pad4C[0x2C4 - 0x4C];
    /* 0x2C4 */ Vec org2[32];
    /* 0x444 */ s32 prog2[32];
    /* 0x4C4 */ u8 pad4C4[0x504 - 0x4C4];
    /* 0x504 */ f32 flick2;
    /* 0x508 */ u8 pad508[0x514 - 0x508];
    /* 0x514 */ f32 r2a;
    /* 0x518 */ f32 r2b;
    /* 0x51C */ f32 r2c;
    /* 0x520 */ f32 r2d;
    /* 0x524 */ f32 r2e;
    /* 0x528 */ u8 col2[4];
} FxOrbs64WorkR2;

typedef struct FxOrbs64ScratchR2 {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org;
    /* 0x010 */ u8 pad10[0x3BC - 0x10];
    /* 0x3BC */ Vec pos2[32];
    /* 0x53C */ f32 scale2[32];
    /* 0x5BC */ u8 alpha2[32];
} FxOrbs64ScratchR2;

static void fx_orbs64_place_b_r1(void* unused, FxOrbs64WorkR2* w, FxOrbs64ScratchR2* s)
{
    s32 i;
    s32 progress;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 tmp;
    f64 lift;
    f32 grow;
    f32 flat;
    f32 trig;
    f32 sin_tilt;
    f32 zero = 0.0f;

    for (i = 0; i < 32; i++) {
        progress = w->prog2[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->org2[i] = s->org;
        }
        tmp = w->r2a + w->r2b * math_sin(tilt_seed);
        trig = math_sin(progress);
        tmp = trig * tmp;
        trig = math_sin(tilt_seed + 0x4000);
        lift = __fabs(trig * tmp);
        grow = w->r2b * math_sin(progress);
        sin_tilt = math_sin(tilt_seed);
        flat = sin_tilt * grow;
        tmp = w->r2d + w->r2e * math_sin(size_seed);
        trig = math_sin(progress);
        s->scale2[i] = w->r2c + (f32)__fabs(trig * tmp);
        s->pos2[i].x = flat * math_sin(turn_seed);
        s->pos2[i].y = (f32)lift;
        s->pos2[i].z = flat * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->org2[i], &s->pos2[i], &s->pos2[i]);
        if (progress < 0x2000) {
            s->alpha2[i] = w->col2[3];
        } else {
            s->alpha2[i] = w->col2[3] * (0x4000 - progress) / 8192;
        }
        if (w->flick2 != zero) {
            if (w->frame % 2 != 0) {
                s->scale2[i] *= 1.2f;
                s->alpha2[i] *= 0.7f;
            }
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
