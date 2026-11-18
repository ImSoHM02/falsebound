/*
 * The 64-orb second ring of the z030 family (fx_orbs64_place_b_r1 for 64 orbs, with one birth point per section as in
 * fx_orbs64_place_c): no ring centre offset, the height is the wobble term alone.
 */
typedef struct FxOrbs64WorkD {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x60 - 0x40];
    /* 0x060 */ s32 sec;
    /* 0x064 */ u8 pad64[0xB5C - 0x64];
    /* 0xB5C */ Vec org[2][64];
    /* 0x115C */ s32 prog[64];
    /* 0x125C */ u8 pad125C[0x12DC - 0x125C];
    /* 0x12DC */ f32 flick;
    /* 0x12E0 */ u8 pad12E0[0x12EC - 0x12E0];
    /* 0x12EC */ f32 ra;
    /* 0x12F0 */ f32 rb;
    /* 0x12F4 */ f32 rc;
    /* 0x12F8 */ f32 rd;
    /* 0x12FC */ f32 re;
    /* 0x1300 */ u8 col[4];
} FxOrbs64WorkD;

typedef struct FxOrbs64ScratchD {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org[2];
    /* 0x01C */ u8 pad1C[0xCD8 - 0x1C];
    /* 0xCD8 */ Vec pos[64];
    /* 0xFD8 */ f32 scale[64];
    /* 0x10D8 */ u8 alpha[64];
} FxOrbs64ScratchD;

static void fx_orbs64_place_d(void* unused, FxOrbs64WorkD* w, FxOrbs64ScratchD* s)
{
    s32 i;
    s32 progress;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 wob_seed = 0x5423;
    s32 sec = w->sec;
    f32 rad_tmp;
    f64 pt_y;
    f32 reach;
    f32 pt_xz;
    f32 sin_v;
    f32 g;
    f32 zero = 0.0f;

    for (i = 0; i < 64; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->org[sec][i] = s->org[sec];
        }
        rad_tmp = w->ra + w->rb * math_sin(elev_seed);
        sin_v = math_sin(progress);
        rad_tmp = sin_v * rad_tmp;
        sin_v = math_sin(elev_seed + 0x4000);
        pt_y = __fabs(sin_v * rad_tmp);
        reach = w->rb * math_sin(progress);
        sin_v = math_sin(elev_seed);
        pt_xz = sin_v * reach;
        rad_tmp = w->rd + w->re * math_sin(wob_seed);
        sin_v = math_sin(progress);
        s->scale[i] = w->rc + (f32)__fabs(sin_v * rad_tmp);
        s->pos[i].x = pt_xz * math_sin(turn_seed);
        s->pos[i].y = (f32)pt_y;
        s->pos[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->org[sec][i], &s->pos[i], &s->pos[i]);
        if (progress < 0x2000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = w->col[3] * (0x4000 - progress) / 8192;
        }
        if (w->flick != zero) {
            if (w->frame % 2 != 0) {
                s->scale[i] *= 1.2f;
                s->alpha[i] *= 0.7f;
            }
        }
        wob_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
