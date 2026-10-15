/*
 * The 16-orb ring of the z030 family (fx_orbs64_place_b_r1 for 16 orbs at other offsets, the height term is the first
 * radius times the sine of the progress, the scale is its own wobble).
 */
typedef struct FxOrbs16Work {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ s32 frame;
    /* 0x04C */ u8 pad4C[0x22C - 0x4C];
    /* 0x22C */ Vec org[16];
    /* 0x2EC */ s32 prog[16];
    /* 0x32C */ u8 pad32C[0x34C - 0x32C];
    /* 0x34C */ f32 flick;
    /* 0x350 */ u8 pad350[0x35C - 0x350];
    /* 0x35C */ f32 ra;
    /* 0x360 */ f32 rb;
    /* 0x364 */ f32 rc;
    /* 0x368 */ f32 rd;
    /* 0x36C */ f32 re;
    /* 0x370 */ u8 col[4];
} FxOrbs16Work;

typedef struct FxOrbs16Scratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec org;
    /* 0x018 */ u8 pad18[0x458 - 0x18];
    /* 0x458 */ Vec pos[16];
    /* 0x518 */ f32 scale[16];
    /* 0x558 */ u8 alpha[16];
} FxOrbs16Scratch;

static void fx_orbs16_place(void* unused, FxOrbs16Work* w, FxOrbs16Scratch* s)
{
    s32 i;
    s32 t;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 r;
    f32 v;
    f32 k;
    f32 y;
    f32 x;
    f32 zero = 0.0f;

    for (i = 0; i < 16; i++) {
        t = w->prog[i];
        if (t > 0x4000) {
            t = 0x4000;
        } else if (t <= 0) {
            t = 0;
            w->org[i] = s->org;
        }
        k = w->ra * fn_800A99F4(t);
        v = fn_800A99F4(a + 0x4000);
        y = v * k;
        k = w->rb * fn_800A99F4(t);
        v = fn_800A99F4(a);
        x = v * k;
        r = w->rd + w->re * fn_800A99F4(c);
        v = fn_800A99F4(t);
        s->scale[i] = w->rc + (f32)__fabs(v * r);
        s->pos[i].x = x * fn_800A99F4(b);
        s->pos[i].y = y;
        s->pos[i].z = x * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->org[i], &s->pos[i], &s->pos[i]);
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
