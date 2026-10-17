/*
 * z061's copy of fx_wave_rings16_pts: the work offsets of z061, the ring points at +0x78 of each 0xCC-byte scratch
 * record, and the height scale taken from the beam length of the ring's target (s->u.hdr.mag[w->tgt16[e]], kept by address per ring) instead of
 * the first record's k24.
 */
typedef struct FxWaveWork_z061pts {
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
} FxWaveWork_z061pts;

typedef struct FxWaveScratch_z061pts {
    union {
        struct {
            /* 0x00 */ u8 pad0[0x54];
            /* 0x54 */ f32 mag[6];
        } hdr;
        struct {
            /* 0x00 */ u8 pad0[0x78];
            /* 0x78 */ Vec v[17];
        } rec[16];
    } u;
} FxWaveScratch_z061pts;

static void fx_wave_rings16_pts_z061(void* unused, FxWaveWork_z061pts* w, FxWaveScratch_z061pts* s)
{
    f32 y;
    f32 big;
    f32 small;
    Vec off;
    s32 e;
    s32 k;
    s32 t;
    s32 tt;
    f32* mk;
    s32 a0 = 0;
    s32 a1 = 0x2358;
    s32 a2 = 0x5863;
    s32 a3 = 0x9863;

    for (e = 0; e < 16; e++) {
        t = w->life16[e];
        if (t < 0) {
            t = 0;
        }
        mk = &s->u.hdr.mag[w->tgt16[e]];
        for (k = 0; k <= 16; k++) {
            tt = t;
            if (t > 0x4000) {
                tt = 0x4000;
            } else if (t < 0) {
                tt = 0;
            }
            switch (w->mode) {
            case 0:
                y = *mk * (f32)tt / 16384.0f;
                break;
            case 1:
                small = *mk * (f32)tt / 16384.0f;
                y = small * -fn_800A99F4(tt * 3);
                break;
            case 2:
                if (e % 2 == 0) {
                    y = *mk * (f32)tt / 16384.0f;
                    y = y * -fn_800A99F4(tt * 3);
                } else {
                    y = *mk * (1.0f - fn_800A99F4(tt + 0x4000));
                }
                break;
            case 3:
                y = *mk * (1.0f - fn_800A99F4(tt + 0x4000));
                break;
            }
            big = w->amp_r * fn_800A99F4(tt * 2);
            s->u.rec[e].v[k].x = big * fn_800A99F4(a0);
            s->u.rec[e].v[k].y = y;
            s->u.rec[e].v[k].z = big * fn_800A99F4(a0 + 0x4000);
            small = w->rr * (f32)tt / 16384.0f;
            off.x = small * fn_800A99F4(a1);
            off.y = small * fn_800A99F4(a2 + 0x4000);
            off.z = small * fn_800A99F4(a3);
            PSVECAdd(&off, &s->u.rec[e].v[k], &s->u.rec[e].v[k]);
            t -= w->step;
        }
        a0 += 0x9235;
        a1 += 0x7863;
        a2 += 0x6863;
        a3 += 0x9876;
    }
}
