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
    s32 t;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 k;
    f32 r;
    f32 h;
    f64 cs;
    f32 cx;
    f32 zero = 0.0f;

    for (i = 0; i < 32; i++) {
        t = w->prog1[i];
        if (t <= 0) {
            t = 0;
            w->org1[i] = s->org;
        } else if (t > 0x4000) {
            t = 0x4000;
        }
        r = w->r1a + w->r1b * fn_800A99F4(a);
        k = fn_800A99F4(t);
        h = (f32)__fabs(k * r);
        r = w->r1b * fn_800A99F4(t);
        cx = fn_800A99F4(a);
        cx = cx * r;
        cs = __fabs(w->r1f * fn_800A99F4(c));
        r = fn_800A99F4(t);
        r = r * (w->r1e + (f32)cs);
        s->scale1[i] = w->r1d + r;
        s->pos1[i].x = cx * fn_800A99F4(b);
        s->pos1[i].y = h;
        s->pos1[i].z = cx * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->org1[i], &s->pos1[i], &s->pos1[i]);
        s->trail1[i].x = 1.2f * (cx * fn_800A99F4(b + 0x4853));
        s->trail1[i].y = 1.2f * h;
        s->trail1[i].z = 1.2f * (cx * fn_800A99F4(b + 0x8853));
        PSVECAdd(&w->org1[i], &s->trail1[i], &s->trail1[i]);
        if (t < 0x2000) {
            s->alpha1[i] = w->col1[3];
        } else {
            s->alpha1[i] = w->col1[3] * (0x4000 - t) / 8192;
        }
        if (w->flick1 != zero) {
            if (w->frame % 2 != 0) {
                s->scale1[i] *= 1.2f;
                s->alpha1[i] *= 0.7f;
            }
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
