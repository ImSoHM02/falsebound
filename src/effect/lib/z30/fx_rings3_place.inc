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
    s32 i;
    s32 wobble_ang;
    s32 j;
    f32 y;
    s32 ang;
    s32 progress;
    s32 over;
    f64 wobble;
    f32 fb;
    s32 ph;
    f32 fc;
    f32 fa;
    f32 fd;

    for (i = 0, j = 7; i < 16; i++, j++) {
        progress = w->prog[i];
        ph = w->phase[i];
        if (progress <= 0) {
            progress = 0;
            w->org[i] = s->org;
        } else if (progress > 0x4000) {
            over = progress;
            progress = 0x4000;
            w->prog[i] = over - 0x4000;
            w->org[i] = s->org;
        }
        {
            fa = w->cfg[0].amp;
            fb = w->cfg[0].base;
            fc = w->cfg[0].amp2;
            fd = w->cfg[0].base2;
            ang = ph * 0x4358 + (j + 7) * 0x6635;
            wobble_ang = ph * 0x7358 + (j + 7) * 0x5865;
            fb = fb + (f32)__fabs(fa * math_sin(wobble_ang));
            math_sin(ang);
            y = fb * math_sin(ang + 0x4000);
            s->out[0].pos[i].x = fb * math_sin(ang);
            s->out[0].pos[i].y = y;
            s->out[0].pos[i].z = fb * math_sin(ang + 0x4000);
            wobble = __fabs(0.4f * fc * math_sin(i * 0x3268));
            s->out[0].scale[i] = fd + ((f32)progress * (fc + (f32)wobble)) / 16384.0f;
            PSVECAdd(&w->org[i], &s->out[0].pos[i], &s->out[0].pos[i]);
            if (progress < 0x2000) {
                s->out[0].alpha[i] = w->cfg[0].col[3];
            } else {
                s->out[0].alpha[i] = w->cfg[0].col[3] * (0x4000 - progress) / 8192;
            }
        }
        {
            fb = w->cfg[1].amp;
            fc = w->cfg[1].base;
            fa = w->cfg[1].amp2;
            fd = w->cfg[1].base2;
            ang = ph * 0x6358 + (j + 7) * 0x4635;
            wobble_ang = ph * 0x9358 + (j + 7) * 0x6865;
            fc = fc + (f32)__fabs(fb * math_sin(wobble_ang));
            math_sin(ang);
            y = fc * math_sin(ang + 0x4000);
            s->out[1].pos[i].x = fc * math_sin(ang);
            s->out[1].pos[i].y = y;
            s->out[1].pos[i].z = fc * math_sin(ang + 0x4000);
            wobble = __fabs(0.4f * fa * math_sin(i * 0x3268));
            s->out[1].scale[i] = fd + ((f32)progress * (fa + (f32)wobble)) / 16384.0f;
            PSVECAdd(&w->org[i], &s->out[1].pos[i], &s->out[1].pos[i]);
            if (progress < 0x2000) {
                s->out[1].alpha[i] = w->cfg[1].col[3];
            } else {
                s->out[1].alpha[i] = w->cfg[1].col[3] * (0x4000 - progress) / 8192;
            }
        }
        {
            fb = w->cfg[2].amp;
            fc = w->cfg[2].base;
            fa = w->cfg[2].amp2;
            fd = w->cfg[2].base2;
            ang = ph * 0x9358 + (j + 7) * 0x4635;
            wobble_ang = ph * 0x7358 + (j + 7) * 0x6865;
            fc = fc + (f32)__fabs(fb * math_sin(wobble_ang));
            math_sin(ang);
            y = fc * math_sin(ang + 0x4000);
            s->out[2].pos[i].x = fc * math_sin(ang);
            s->out[2].pos[i].y = y;
            s->out[2].pos[i].z = fc * math_sin(ang + 0x4000);
            wobble = __fabs(0.4f * fa * math_sin(i * 0x3268));
            s->out[2].scale[i] = fd + ((f32)progress * (fa + (f32)wobble)) / 16384.0f;
            PSVECAdd(&w->org[i], &s->out[2].pos[i], &s->out[2].pos[i]);
            if (progress < 0x1000) {
                s->out[2].alpha[i] = 0;
            } else if (progress < 0x3000) {
                s->out[2].alpha[i] = w->cfg[2].col[3] * (progress - 0x1000) / 8192;
            } else {
                s->out[2].alpha[i] = w->cfg[2].col[3] * (0x4000 - progress) / 4096;
            }
        }
    }
}
