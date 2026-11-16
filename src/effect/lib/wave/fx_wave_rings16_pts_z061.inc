/*
 * z061's copy of fx_wave_rings16_pts: the work offsets of z061, the ring points at +0x78 of each 0xCC-byte scratch
 * record, and the height scale taken from the beam length of the ring's target (s->u.hdr.mag[target], the target index
 * read first in each ring) instead of the first record's k24. Otherwise fx_wave_rings16_pts' body (ring_ang = e *
 * 0x9235, prog3 = prog * 3).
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
    f32 ring_r;
    f32 off_r;
    f32 z;
    f32 rise;
    Vec off;
    s32 e;
    s32 k;
    s32 life;
    s32 prog;
    s32 prog3;
    s32 ring_ang;
    s32 target;
    s32 off_ax = 0x2358;
    s32 off_ay = 0x5863;
    s32 off_az = 0x9863;

    for (e = 0; e < 16; e++) {
        target = w->tgt16[e];
        life = w->life16[e];
        if (life < 0) {
            life = 0;
        }
        ring_ang = e * 0x9235;
        for (k = 0; k <= 16; k++) {
            prog = life;
            if (life > 0x4000) {
                prog = 0x4000;
            } else if (life < 0) {
                prog = 0;
            }
            prog3 = prog * 3;
            switch (w->mode) {
            case 0:
                y = s->u.hdr.mag[target] * (f32)prog / 16384.0f;
                break;
            case 1:
                rise = s->u.hdr.mag[target] * (f32)prog / 16384.0f;
                y = rise * -math_sin(prog3);
                break;
            case 2:
                if (e % 2 == 0) {
                    y = s->u.hdr.mag[target] * (f32)prog / 16384.0f;
                    y = y * -math_sin(prog3);
                } else {
                    y = s->u.hdr.mag[target] * (1.0f - math_sin(prog + 0x4000));
                }
                break;
            case 3:
                y = s->u.hdr.mag[target] * (1.0f - math_sin(prog + 0x4000));
                break;
            }
            ring_r = w->amp_r * math_sin(prog * 2);
            x = ring_r * math_sin(ring_ang);
            z = ring_r * math_sin(ring_ang + 0x4000);
            (&s->u.rec[e].v78)[k].x = x;
            (&s->u.rec[e].v78)[k].y = y;
            (&s->u.rec[e].v78)[k].z = z;
            off_r = w->rr * (f32)prog / 16384.0f;
            off.x = off_r * math_sin(off_ax);
            off.y = off_r * math_sin(off_ay + 0x4000);
            off.z = off_r * math_sin(off_az);
            PSVECAdd(&off, &(&s->u.rec[e].v78)[k], &(&s->u.rec[e].v78)[k]);
            life -= w->step;
        }
        off_ax += 0x7863;
        off_ay += 0x6863;
        off_az += 0x9876;
    }
}
