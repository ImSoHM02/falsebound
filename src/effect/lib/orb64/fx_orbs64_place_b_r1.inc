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
    s32 t;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 r;
    f64 h;
    f32 k;
    f32 y;
    f32 v;
    f32 g;
    f32 zero = 0.0f;

    for (i = 0; i < 32; i++) {
        t = w->prog2[i];
        if (t > 0x4000) {
            t = 0x4000;
        } else if (t <= 0) {
            t = 0;
            w->org2[i] = s->org;
        }
        r = w->r2a + w->r2b * fn_800A99F4(a);
        v = fn_800A99F4(t);
        r = v * r;
        v = fn_800A99F4(a + 0x4000);
        h = __fabs(v * r);
        k = w->r2b * fn_800A99F4(t);
        g = fn_800A99F4(a);
        y = g * k;
        r = w->r2d + w->r2e * fn_800A99F4(c);
        v = fn_800A99F4(t);
        s->scale2[i] = w->r2c + (f32)__fabs(v * r);
        s->pos2[i].x = y * fn_800A99F4(b);
        s->pos2[i].y = (f32)h;
        s->pos2[i].z = y * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->org2[i], &s->pos2[i], &s->pos2[i]);
        if (t < 0x2000) {
            s->alpha2[i] = w->col2[3];
        } else {
            s->alpha2[i] = w->col2[3] * (0x4000 - t) / 8192;
        }
        if (w->flick2 != zero) {
            if (w->frame % 2 != 0) {
                s->scale2[i] *= 1.2f;
                s->alpha2[i] *= 0.7f;
            }
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
