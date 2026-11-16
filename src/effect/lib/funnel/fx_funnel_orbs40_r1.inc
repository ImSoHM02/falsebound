/* Same code as fx_funnel_orbs40, with other field offsets and constants. */
/*
 * The 40-orb variant of the funnel orbs (state at +0xB78 of the work area):
 * like fx_funnel_orbs, each orb gets two positions: the spiral point and a
 * second point (the same radius scaled by 1.2, at another angle phase),
 * both relative to the orb's origin. The scale uses the absolute value of a
 * sine wobble. The alpha ramps like in fx_funnel_orbs; `flicker` makes odd
 * frames enlarge the scale by 1.2 and dim the alpha to 0.7.
 */
typedef struct FxFunnelOrbs40R1Work {
    /* 0x000 */ u8 pad0[0x64];
    /* 0x064 */ s32 frame;
    /* 0x068 */ s32 mode;
    /* 0x06C */ u8 pad6C[0x954];
    /* 0x9C0 */ Vec pos[40];
    /* 0xBA0 */ s32 prog[40];
    /* 0xC40 */ f32 flicker;
    /* 0xC44 */ u8 padC44[0xC];
    /* 0xC50 */ f32 radius;
    /* 0xC54 */ f32 scale_base;
    /* 0xC58 */ f32 scale_swing;
    /* 0xC5C */ f32 scale_wobble;
    /* 0xC60 */ u8 padC60[0x3];
    /* 0xC63 */ u8 alpha;
} FxFunnelOrbs40R1Work;

static void fx_funnel_orbs40_r1(void* unused, FxFunnelOrbs40R1Work* w, FxFn40Scratch* s)
{
    s32 orb;
    s32 progress;
    s32 phase;
    s32 turn = 0x5863;
    s32 tilt = 0x2356;
    s32 size_ang = 0x5423;
    f32 radius;
    f32 height;
    f32 ring_r;
    f32 k = 1.2f;

    for (orb = 0; orb < 40; orb++) {
        progress = w->prog[orb];
        if (progress <= 0) {
            w->pos[orb] = s->origin;
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        if (w->mode < 2) {
            w->pos[orb] = s->origin;
            phase = 0x4000 - progress;
        } else {
            phase = progress;
        }
        radius = w->radius * math_sin(phase);
        height = radius * math_sin(turn + 0x4000);
        ring_r = radius * math_sin(turn);
        s->scale[orb] = w->scale_base + math_sin(phase) * (w->scale_swing + (f32)fx_fabs(w->scale_wobble * math_sin(size_ang)));
        s->pos2[orb].x = ring_r * math_sin(tilt);
        s->pos2[orb].y = height;
        s->pos2[orb].z = ring_r * math_sin(tilt + 0x4000);
        PSVECAdd(&w->pos[orb], &s->pos2[orb], &s->pos2[orb]);
        s->pos3[orb].x = k * (ring_r * math_sin(tilt + 0x4853));
        s->pos3[orb].y = k * height;
        s->pos3[orb].z = k * (ring_r * math_sin(tilt + 0x10000 - 0x77AD));
        PSVECAdd(&w->pos[orb], &s->pos3[orb], &s->pos3[orb]);
        if (phase < 0x2000) {
            s->alpha[orb] = w->alpha;
        } else {
            s->alpha[orb] = w->alpha * (0x4000 - phase) / 8192;
        }
        if (w->flicker && w->frame % 2 != 0) {
            s->scale[orb] *= 1.2f;
            s->alpha[orb] *= 0.7f;
        }
        size_ang += 0x5853;
        turn += 0x2358;
        tilt += 0x5358;
    }
}
