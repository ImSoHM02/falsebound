/*
 * The 64-orb second ring of the z030 family (fx_orbs64_place_b_r1 for 64 orbs, with one birth point per section as in
 * fx_orbs64_place_c): no ring centre offset, the height is the wobble term alone.
 */
typedef struct FxOrbs64WorkD {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x60 - 0x40];
    /* 0x060 */ s32 sec;
    /* 0x064 */ u8 pad64[0xB5C - 0x64];
    /* 0xB5C */ Vec org[2][64];
    /* 0x115C */ s32 prog[64];
    /* 0x125C */ u8 pad125C[0x12DC - 0x125C];
    /* 0x12DC */ f32 flick;
    /* 0x12E0 */ u8 pad12E0[0x12EC - 0x12E0];
    /* 0x12EC */ f32 ra;
    /* 0x12F0 */ f32 rb;
    /* 0x12F4 */ f32 rc;
    /* 0x12F8 */ f32 rd;
    /* 0x12FC */ f32 re;
    /* 0x1300 */ u8 col[4];
} FxOrbs64WorkD;

typedef struct FxOrbs64ScratchD {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org[2];
    /* 0x01C */ u8 pad1C[0xCD8 - 0x1C];
    /* 0xCD8 */ Vec pos[64];
    /* 0xFD8 */ f32 scale[64];
    /* 0x10D8 */ u8 alpha[64];
} FxOrbs64ScratchD;

static void fx_orbs64_place_d(void* unused, FxOrbs64WorkD* w, FxOrbs64ScratchD* s)
{
    s32 i;
    s32 t;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    s32 sec = w->sec;
    f32 r;
    f64 h;
    f32 k;
    f32 y;
    f32 v;
    f32 g;
    f32 zero = 0.0f;

    for (i = 0; i < 64; i++) {
        t = w->prog[i];
        if (t > 0x4000) {
            t = 0x4000;
        } else if (t <= 0) {
            t = 0;
            w->org[sec][i] = s->org[sec];
        }
        r = w->ra + w->rb * fn_800A99F4(a);
        v = fn_800A99F4(t);
        r = v * r;
        v = fn_800A99F4(a + 0x4000);
        h = __fabs(v * r);
        k = w->rb * fn_800A99F4(t);
        v = fn_800A99F4(a);
        y = v * k;
        r = w->rd + w->re * fn_800A99F4(c);
        v = fn_800A99F4(t);
        s->scale[i] = w->rc + (f32)__fabs(v * r);
        s->pos[i].x = y * fn_800A99F4(b);
        s->pos[i].y = (f32)h;
        s->pos[i].z = y * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->org[sec][i], &s->pos[i], &s->pos[i]);
        if (t < 0x2000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = w->col[3] * (0x4000 - t) / 8192;
        }
        if (w->flick != zero) {
            if (w->frame % 2 != 0) {
                s->scale[i] *= 1.2f;
                s->alpha[i] *= 0.7f;
            }
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
