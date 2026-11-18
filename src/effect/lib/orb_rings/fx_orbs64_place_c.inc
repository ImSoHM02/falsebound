/*
 * The 64-orb ring of the z030 family (fx_orbs64_place_a_r1 for 64 orbs, with one birth point per section: the ring's
 * orbs are born at `org[sec]` of the scratch and kept in the section's own array).
 */
typedef struct FxOrbs64WorkC {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x60 - 0x40];
    /* 0x060 */ s32 sec;
    /* 0x064 */ u8 pad64[0x404 - 0x64];
    /* 0x404 */ Vec org[2][64];
    /* 0xA04 */ s32 prog[64];
    /* 0xB04 */ f32 flick;
    /* 0xB08 */ u8 padB08[0xB14 - 0xB08];
    /* 0xB14 */ f32 ra;
    /* 0xB18 */ f32 rb;
    /* 0xB1C */ f32 rd;
    /* 0xB20 */ f32 re;
    /* 0xB24 */ f32 rf;
    /* 0xB28 */ u8 col[4];
} FxOrbs64WorkC;

typedef struct FxOrbs64ScratchC {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org[2];
    /* 0x01C */ u8 pad1C[0x598 - 0x1C];
    /* 0x598 */ Vec pos[64];
    /* 0x898 */ Vec trail[64];
    /* 0xB98 */ f32 scale[64];
    /* 0xC98 */ u8 alpha[64];
} FxOrbs64ScratchC;

static void fx_orbs64_place_c(void* unused, FxOrbs64WorkC* w, FxOrbs64ScratchC* s)
{
    s32 i;
    s32 progress;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 wob_seed = 0x5423;
    f32 sin_v;
    f32 rad_tmp;
    f32 pt_y;
    f64 wobble;
    f32 pt_xz;
    f32 zero = 0.0f;
    s32 sec = w->sec;

    for (i = 0; i < 64; i++) {
        progress = w->prog[i];
        if (progress <= 0) {
            progress = 0;
            w->org[sec][i] = s->org[sec];
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        rad_tmp = w->ra + w->rb * math_sin(elev_seed);
        sin_v = math_sin(progress);
        wobble = __fabs(sin_v * rad_tmp);
        pt_y = (f32)wobble;
        rad_tmp = w->rb * math_sin(progress);
        pt_xz = math_sin(elev_seed);
        pt_xz = pt_xz * rad_tmp;
        wobble = __fabs(w->rf * math_sin(wob_seed));
        rad_tmp = math_sin(progress);
        rad_tmp = rad_tmp * (w->re + (f32)wobble);
        s->scale[i] = w->rd + rad_tmp;
        s->pos[i].x = pt_xz * math_sin(turn_seed);
        s->pos[i].y = pt_y;
        s->pos[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->org[sec][i], &s->pos[i], &s->pos[i]);
        s->trail[i].x = 1.2f * (pt_xz * math_sin(turn_seed + 0x4853));
        s->trail[i].y = 1.2f * pt_y;
        s->trail[i].z = 1.2f * (pt_xz * math_sin(turn_seed + 0x8853));
        PSVECAdd(&w->org[sec][i], &s->trail[i], &s->trail[i]);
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
