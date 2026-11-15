/*
 * z061's copy of fx_wave_rings16_pts: the work offsets of z061, the ring points at +0x78 of each 0xCC-byte scratch
 * record, and the height scale taken from the beam length of the ring's target (s->u.hdr.mag[tg], the target index read first
 * in each ring) instead of the first record's k24. Otherwise fx_wave_rings16_pts' body (a0 = e * 0x9235, t3 = tt * 3).
 */
typedef struct FxWaveRings16PtsZ061Work {
    /* 0x000 */ u8 pad0[0x198];
    /* 0x198 */ s32 tgt16[16]; /* the target of each ring */
    /* 0x1D8 */ u8 pad1D8[0x1E0 - 0x1D8];
    /* 0x1E0 */ s32 mode;
    /* 0x1E4 */ u8 pad1E4[0x3A4 - 0x1E4];
    /* 0x3A4 */ s32 life16[16];
    /* 0x3E4 */ u8 pad3E4[0x3E8 - 0x3E4];
    /* 0x3E8 */ s32 step;
    /* 0x3EC */ u8 pad3EC[0x3F8 - 0x3EC];
    /* 0x3F8 */ f32 rr;
    /* 0x3FC */ f32 amp_r;
} FxWaveRings16PtsZ061Work;

typedef struct FxWaveRings16PtsZ061Scratch {
    union {
        struct {
            /* 0x00 */ u8 pad0[0x54];
            /* 0x54 */ f32 mag[6];
        } hdr;
        struct {
            /* 0x00 */ u8 pad0[0x78];
            /* 0x78 */ Vec v78; /* the first of 17 points, running on past the record */
            /* 0x84 */ u8 pad84[0xCC - 0x84];
        } rec[16];
    } u;
} FxWaveRings16PtsZ061Scratch;

static void fx_wave_rings16_pts_z061(void* unused, FxWaveRings16PtsZ061Work* w, FxWaveRings16PtsZ061Scratch* s)
{
    f32 y;
    f32 x;
    f32 big;
    f32 small;
    f32 z;
    f32 r;
    Vec off;
    s32 e;
    s32 k;
    s32 t;
    s32 tt;
    s32 t3;
    s32 a0;
    s32 tg;
    s32 a1 = 0x2358;
    s32 a2 = 0x5863;
    s32 a3 = 0x9863;

    for (e = 0; e < 16; e++) {
        tg = w->tgt16[e];
        t = w->life16[e];
        if (t < 0) {
            t = 0;
        }
        a0 = e * 0x9235;
        for (k = 0; k <= 16; k++) {
            tt = t;
            if (t > 0x4000) {
                tt = 0x4000;
            } else if (t < 0) {
                tt = 0;
            }
            t3 = tt * 3;
            switch (w->mode) {
            case 0:
                y = s->u.hdr.mag[tg] * (f32)tt / 16384.0f;
                break;
            case 1:
                r = s->u.hdr.mag[tg] * (f32)tt / 16384.0f;
                y = r * -math_sin(t3);
                break;
            case 2:
                if (e % 2 == 0) {
                    y = s->u.hdr.mag[tg] * (f32)tt / 16384.0f;
                    y = y * -math_sin(t3);
                } else {
                    y = s->u.hdr.mag[tg] * (1.0f - math_sin(tt + 0x4000));
                }
                break;
            case 3:
                y = s->u.hdr.mag[tg] * (1.0f - math_sin(tt + 0x4000));
                break;
            }
            big = w->amp_r * math_sin(tt * 2);
            x = big * math_sin(a0);
            z = big * math_sin(a0 + 0x4000);
            (&s->u.rec[e].v78)[k].x = x;
            (&s->u.rec[e].v78)[k].y = y;
            (&s->u.rec[e].v78)[k].z = z;
            small = w->rr * (f32)tt / 16384.0f;
            off.x = small * math_sin(a1);
            off.y = small * math_sin(a2 + 0x4000);
            off.z = small * math_sin(a3);
            PSVECAdd(&off, &(&s->u.rec[e].v78)[k], &(&s->u.rec[e].v78)[k]);
            t -= w->step;
        }
        a1 += 0x7863;
        a2 += 0x6863;
        a3 += 0x9876;
    }
}
