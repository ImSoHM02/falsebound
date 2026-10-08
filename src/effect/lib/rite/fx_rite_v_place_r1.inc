/* Retargeted from fx_rite_v_place (same code at other offsets and constants). */
/*
 * Places the eight columns of the rite: column e is six rings of 17 points at the height base * progress[e]
 * / 16384; the radii of the six rings are the column radius plus -dv1, -dv0, 0, +dv0, +dv1 and a sixth
 * ring of the same radius as the fifth. The circles are turned by `ph_v` on odd frames.
 */
typedef struct FxRiteWork_fxritevplacer1 {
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
} FxRiteWork_fxritevplacer1;

typedef struct FxRiteScratch_fxritevplacer1 {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ f32 k24;
    /* 0x010 */ u8 pad10[0xC80];
    /* 0xC90 */ Vec ring_v[16][6][17];
} FxRiteScratch_fxritevplacer1;

static void fx_rite_v_place_r1(void* unused, FxRiteWork_fxritevplacer1* w, FxRiteScratch_fxritevplacer1* s)
{
    s32 off = 0;
    s32 e;
    s32 c;
    s32 k;
    s32 t;
    s32 a;
    f32 r;
    f32 h;

    if (w->frame % 2 != 0) {
        off = w->ph_v;
    }
    for (e = 0; e < 16; e++) {
        t = w->prog_v[e];
        if (t < 0) {
            t = 0;
        }
        if (t > 0x4000) {
            t = 0x4000;
        }
        h = (s->k24 * (f32)t) / 16384.0f;
        for (c = 0; c <= 5; c++) {
            switch (c) {
            case 0:
                r = w->rad_v[e] - w->dv1;
                break;
            case 1:
                r = w->rad_v[e] - w->dv0;
                break;
            case 2:
                r = w->rad_v[e];
                break;
            case 3:
                r = w->rad_v[e] + w->dv0;
                break;
            case 4:
                r = w->rad_v[e] + w->dv1;
                break;
            }
            for (k = 0; k <= 16; k++) {
                a = off + (k * 0x10000) / 16;
                s->ring_v[e][c][k].x = r * fn_800A99F4(a);
                s->ring_v[e][c][k].y = h;
                s->ring_v[e][c][k].z = r * fn_800A99F4(a + 0x4000);
            }
        }
    }
}
