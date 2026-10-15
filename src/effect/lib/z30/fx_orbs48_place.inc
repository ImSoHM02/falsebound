/*
 * The 48-orb swarm of the z030 family (fx_swarm128b_place for 48 orbs, with a trail point and both points moved by
 * an offset that follows the target: every orb drifts from its birth point towards the target by its progress).
 */
typedef struct FxOrbs48Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec src;
    /* 0x020 */ Vec tgt;
    /* 0x02C */ u8 pad2C[0x3C - 0x2C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xAC - 0x40];
    /* 0x0AC */ Vec org[48];
    /* 0x2EC */ s32 prog[48];
    /* 0x3AC */ f32 flick;
    /* 0x3B0 */ u8 pad3B0[0x3BC - 0x3B0];
    /* 0x3BC */ f32 base;
    /* 0x3C0 */ f32 amp;
    /* 0x3C4 */ f32 rc;
    /* 0x3C8 */ f32 rd;
    /* 0x3CC */ f32 re;
    /* 0x3D0 */ u8 col[4];
} FxOrbs48Work;

typedef struct FxOrbs48Scratch {
    /* 0x000 */ u8 pad0[0x28];
    /* 0x028 */ Vec pos[48];
    /* 0x268 */ Vec trail[48];
    /* 0x4A8 */ f32 scale[48];
    /* 0x568 */ u8 alpha[48];
} FxOrbs48Scratch;

static void fx_orbs48_place(void* unused, FxOrbs48Work* w, FxOrbs48Scratch* s)
{
    s32 i;
    s32 t;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 x;
    f32 r;
    f32 k;
    f32 zero = 0.0f;
    f32 v;
    f64 cs;
    f32 h;
    Vec d;
    Vec e;

    for (i = 0; i < 48; i++) {
        t = w->prog[i];
        if (t <= 0) {
            t = 0;
            w->org[i] = w->src;
        } else if (t > 0x4000) {
            t = 0x4000;
        }
        PSVECSubtract(&w->tgt, &w->org[i], &d);
        e.x = (d.x * (f32)t) / 12288.0f;
        e.y = (d.y * (f32)t) / 12288.0f;
        e.z = (d.z * (f32)t) / 12288.0f;
        PSVECAdd(&w->org[i], &e, &e);
        k = w->amp * fn_800A99F4(t);
        v = fn_800A99F4(a);
        h = v * k;
        h = w->base + h;
        k = w->amp * fn_800A99F4(t);
        v = fn_800A99F4(a);
        x = v * k;
        x = w->base + x;
        cs = __fabs(w->re * fn_800A99F4(c));
        v = fn_800A99F4(t);
        r = w->rd + (f32)cs;
        v = v * r;
        s->scale[i] = w->rc + v;
        s->pos[i].x = x * fn_800A99F4(b);
        s->pos[i].y = h;
        s->pos[i].z = x * fn_800A99F4(b + 0x4000);
        PSVECAdd(&s->pos[i], &e, &s->pos[i]);
        s->trail[i].x = 1.2f * (x * fn_800A99F4(b + 0x4853));
        s->trail[i].y = 1.2f * h;
        s->trail[i].z = 1.2f * (x * fn_800A99F4(b + 0x8853));
        PSVECAdd(&s->trail[i], &e, &s->trail[i]);
        if (t < 0x3000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = w->col[3] * (0x4000 - t) / 4096;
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
