/*
 * Places the 32 rings of the b073 family's ribbon effect on the scratch area: ring k has the progress prog[k]
 * (the first 0x4000 grow the ring along the line, the next 0x4000 spin it round the end point). The ring's centre
 * (s->pts), its two radii (s->uv, used as the texture offset too) and the three alpha bytes of its colours
 * (s->ca, cb, cc: full for the first half of the second phase, then fading out) are stored for fx_rib_draw.
 * `len` (the first word of the scratch) is the length of the line.
 */
typedef struct FxRibScratch {
    /* 0x000 */ f32 len;
    /* 0x004 */ Vec pts[32];
    /* 0x184 */ struct {
        f32 u;
        f32 v;
    } uv[32];
    /* 0x284 */ u8 ca[32];
    /* 0x2A4 */ u8 cb[32];
    /* 0x2C4 */ u8 cc[32];
} FxRibScratch;

static void fx_rib_place(void* unused, FxRibTop* w, FxRibScratch* s)
{
    s32 i;
    s32 a;
    s32 b;
    s32 t;
    s32 t4;
    s32 p20;
    s32 p21;
    s32 p22;
    s32 p26;
    f32 fa;
    f32 fb;
    f32 k;

    p22 = 0x5423;
    p21 = 0x5863;
    p20 = 0x2356;
    p26 = 0;
    for (i = 0; i < 32; i++) {
        t = w->prog[i];
        a = t;
        b = t - 0x4000;
        if (t > 0x4000) {
            a = 0x4000;
        } else if (t <= 0) {
            a = 0;
        }
        if (b > 0x4000) {
            b = 0x4000;
        } else if (b <= 0) {
            b = 0;
        }
        if (a < 0x4000) {
            s->pts[i].x = 0.0f;
            s->pts[i].y = (s->len * (f32)a) / 16384.0f;
            s->pts[i].z = -w->kd8 * fn_800A99F4(a * 4);
        } else {
            fa = (w->kf4 * (f32)b / 16384.0f) * fn_800A99F4(p21 + 0x4000);
            fb = (w->kf4 * (f32)b / 16384.0f) * fn_800A99F4(p21);
            s->pts[i].x = fb * fn_800A99F4(p20);
            s->pts[i].y = s->len + fa;
            s->pts[i].z = fb * fn_800A99F4(p20 + 0x4000);
        }
        k = ((f32)a * (w->kdc * fn_800A99F4(p22))) / 16384.0f;
        if (a < 0x4000) {
            s->uv[i].u = k + (w->ke0 + ((w->ke8 * (f32)a) / 16384.0f));
            s->uv[i].v = k + (w->ke4 + ((w->kec * (f32)a) / 16384.0f));
        } else {
            s->uv[i].u = k + (w->ke0 + (w->ke8 * (1.0f + ((w->kf0 * (f32)b) / 16384.0f))));
            s->uv[i].v = k + (w->ke4 + (w->kec * (1.0f + ((w->kf0 * (f32)b) / 16384.0f))));
        }
        fn_800A99F4(p26);
        fn_800A99F4(p26 + 0x4000);
        if (b < 0x2000) {
            s->ca[i] = w->col[3];
            s->cb[i] = w->col[7];
            s->cc[i] = w->col[11];
        } else {
            t4 = 0x4000 - b;
            s->ca[i] = (w->col[3] * t4) / 8192;
            s->cb[i] = (w->col[7] * t4) / 8192;
            s->cc[i] = (w->col[11] * t4) / 8192;
        }
        p21 += 0x2358;
        p20 += 0x5358;
        p26 += 0x3832;
        p22 += 0x5853;
    }
}
