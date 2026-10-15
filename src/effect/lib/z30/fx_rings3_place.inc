/*
 * Three rings of 16 points of the z030 family: each ring's radius is its base plus a wobble of the point's phase, its
 * height-free position goes around a circle of the same radius (a leftover first sine call of the angle is kept), the
 * scale grows with the progress, and the alpha fades in (the third ring fades in and out). A point whose progress
 * runs past 0x4000 starts again.
 */
typedef struct FxRing3Cfg {
    /* 0x00 */ f32 amp;
    /* 0x04 */ f32 base;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 amp2;
    /* 0x10 */ f32 base2;
    /* 0x14 */ u8 col[4];
    /* 0x18 */ u8 pad18[4];
} FxRing3Cfg;

typedef struct FxRings3Work {
    /* 0x000 */ u8 pad0[0x94];
    /* 0x094 */ Vec org[16];
    /* 0x154 */ s32 prog[16];
    /* 0x194 */ s32 phase[16];
    /* 0x1D4 */ u8 pad1D4[4];
    /* 0x1D8 */ FxRing3Cfg cfg[3];
} FxRings3Work;

typedef struct FxRing3Out {
    /* 0x000 */ Vec pos[16];
    /* 0x0C0 */ f32 scale[16];
    /* 0x100 */ u8 alpha[16];
} FxRing3Out;

typedef struct FxRings3Scratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec org;
    /* 0x018 */ u8 pad18[0x128 - 0x18];
    /* 0x128 */ FxRing3Out out[3];
} FxRings3Scratch;

static void fx_rings3_place(void* unused, FxRings3Work* w, FxRings3Scratch* s)
{
    s32 a1;
    s32 j = 7;
    f32 y;
    s32 ang;
    s32 t;
    s32 over;
    f64 cs;
    f32 base;
    s32 ph;
    s32 a = 0;
    f32 amp2;
    f32 amp;
    f32 base2;
    s32 i;

    for (i = 0; i < 16; i++) {
        t = w->prog[i];
        ph = w->phase[i];
        if (t <= 0) {
            t = 0;
            w->org[i] = s->org;
        } else if (t > 0x4000) {
            over = t;
            t = 0x4000;
            w->prog[i] = over - 0x4000;
            w->org[i] = s->org;
        }
        {
            amp = w->cfg[0].amp;
            base = w->cfg[0].base;
            amp2 = w->cfg[0].amp2;
            base2 = w->cfg[0].base2;
            a1 = ph * 0x7358 + (j + 7) * 0x5865;
            ang = ph * 0x4358 + (j + 7) * 0x6635;
            base = base + (f32)__fabs(amp * fn_800A99F4(a1));
            fn_800A99F4(ang);
            y = base * fn_800A99F4(ang + 0x4000);
            s->out[0].pos[i].x = base * fn_800A99F4(ang);
            s->out[0].pos[i].y = y;
            s->out[0].pos[i].z = base * fn_800A99F4(ang + 0x4000);
            cs = __fabs(0.4f * amp2 * fn_800A99F4(a));
            s->out[0].scale[i] = base2 + ((f32)t * (amp2 + (f32)cs)) / 16384.0f;
            PSVECAdd(&w->org[i], &s->out[0].pos[i], &s->out[0].pos[i]);
            if (t < 0x2000) {
                s->out[0].alpha[i] = w->cfg[0].col[3];
            } else {
                s->out[0].alpha[i] = w->cfg[0].col[3] * (0x4000 - t) / 8192;
            }
        }
        {
            amp = w->cfg[1].amp;
            base = w->cfg[1].base;
            amp2 = w->cfg[1].amp2;
            base2 = w->cfg[1].base2;
            a1 = ph * 0x9358 + (j + 7) * 0x6865;
            ang = ph * 0x6358 + (j + 7) * 0x4635;
            base = base + (f32)__fabs(amp * fn_800A99F4(a1));
            fn_800A99F4(ang);
            y = base * fn_800A99F4(ang + 0x4000);
            s->out[1].pos[i].x = base * fn_800A99F4(ang);
            s->out[1].pos[i].y = y;
            s->out[1].pos[i].z = base * fn_800A99F4(ang + 0x4000);
            cs = __fabs(0.4f * amp2 * fn_800A99F4(a));
            s->out[1].scale[i] = base2 + ((f32)t * (amp2 + (f32)cs)) / 16384.0f;
            PSVECAdd(&w->org[i], &s->out[1].pos[i], &s->out[1].pos[i]);
            if (t < 0x2000) {
                s->out[1].alpha[i] = w->cfg[1].col[3];
            } else {
                s->out[1].alpha[i] = w->cfg[1].col[3] * (0x4000 - t) / 8192;
            }
        }
        {
            amp = w->cfg[2].amp;
            base = w->cfg[2].base;
            amp2 = w->cfg[2].amp2;
            base2 = w->cfg[2].base2;
            a1 = ph * 0x7358 + (j + 7) * 0x6865;
            ang = ph * 0x9358 + (j + 7) * 0x4635;
            base = base + (f32)__fabs(amp * fn_800A99F4(a1));
            fn_800A99F4(ang);
            y = base * fn_800A99F4(ang + 0x4000);
            s->out[2].pos[i].x = base * fn_800A99F4(ang);
            s->out[2].pos[i].y = y;
            s->out[2].pos[i].z = base * fn_800A99F4(ang + 0x4000);
            cs = __fabs(0.4f * amp2 * fn_800A99F4(a));
            s->out[2].scale[i] = base2 + ((f32)t * (amp2 + (f32)cs)) / 16384.0f;
            PSVECAdd(&w->org[i], &s->out[2].pos[i], &s->out[2].pos[i]);
            if (t < 0x1000) {
                s->out[2].alpha[i] = 0;
            } else if (t < 0x3000) {
                s->out[2].alpha[i] = w->cfg[2].col[3] * (t - 0x1000) / 8192;
            } else {
                s->out[2].alpha[i] = w->cfg[2].col[3] * (0x4000 - t) / 4096;
            }
        }
        j++;
        a += 0x3268;
    }
}
