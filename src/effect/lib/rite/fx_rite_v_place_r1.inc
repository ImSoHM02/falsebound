/* Same code as fx_rite_v_place, with other field offsets and constants. */
/*
 * Places the eight columns of the rite: column e is six rings of 17 points at the height base * progress[e]
 * / 16384. The radii of the six rings are the column radius plus -dv1, -dv0, 0, +dv0, +dv1 and a sixth
 * ring of the same radius as the fifth. The circles are turned by `ph_v` on odd frames.
 */
typedef struct FxRiteVPlaceR1Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x138];
    /* 0x15C */ s32 prog_v[16];
    /* 0x19C */ u8 pad19C[0x8];
    /* 0x1A4 */ f32 rad_v[16];
    /* 0x1E4 */ u8 pad1E4[0x8];
    /* 0x1EC */ f32 dv0;
    /* 0x1F0 */ f32 dv1;
    /* 0x1F4 */ u8 pad1F4[0x34];
    /* 0x228 */ s32 ph_v;
} FxRiteVPlaceR1Work;

typedef struct FxRiteVPlaceR1Scratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ f32 height;
    /* 0x010 */ u8 pad10[0xC80];
    /* 0xC90 */ Vec ring_v[16][6][17];
} FxRiteVPlaceR1Scratch;

static void fx_rite_v_place_r1(void* unused, FxRiteVPlaceR1Work* w, FxRiteVPlaceR1Scratch* s)
{
    s32 off = 0;
    s32 ring;
    s32 band;
    s32 k;
    s32 progress;
    s32 angle;
    f32 radius;
    f32 height;

    if (w->frame % 2 != 0) {
        off = w->ph_v;
    }
    for (ring = 0; ring < 16; ring++) {
        progress = w->prog_v[ring];
        if (progress < 0) {
            progress = 0;
        }
        if (progress > 0x4000) {
            progress = 0x4000;
        }
        height = (s->height * (f32)progress) / 16384.0f;
        for (band = 0; band <= 5; band++) {
            if (band == 0) {
                radius = w->rad_v[ring] - w->dv1;
            } else if (band == 1) {
                radius = w->rad_v[ring] - w->dv0;
            } else if (band == 2) {
                radius = w->rad_v[ring];
            } else if (band == 3) {
                radius = w->rad_v[ring] + w->dv0;
            } else if (band == 4) {
                radius = w->rad_v[ring] + w->dv1;
            }
            for (k = 0; k <= 16; k++) {
                angle = off + (k * 0x10000) / 16;
                s->ring_v[ring][band][k].x = radius * math_sin(angle);
                s->ring_v[ring][band][k].y = height;
                s->ring_v[ring][band][k].z = radius * math_sin(angle + 0x4000);
            }
        }
    }
}
