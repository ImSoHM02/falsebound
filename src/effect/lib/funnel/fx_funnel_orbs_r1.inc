/* Same code as fx_funnel_orbs, with other field offsets and constants. */
/*
 * Positions of the 128 orbs of the funnel effect (the state at +0xC6C of the
 * work area; the same spiral as fx_orbs_place_a/b). The progress prog[e] is
 * clamped to 0x4000; at or below 0 the orb's origin is set to the scratch's
 * origin. In modes 0 and 1 the orb runs backwards (phase = 0x4000 - progress). The radius
 * is radius_base + radius_swing * sin(phase), the height scale_base + sin(phase) * (scale_swing + scale_wobble *
 * sin(size_ang)), and the alpha ramps up over the first half. With `flicker` set, odd frames enlarge the scale by 1.2
 * and dim the alpha to 0.7.
 */
typedef struct FxFunnelOrbsR1Work {
    /* 0x000 */ u8 pad0[0x64];
    /* 0x064 */ s32 frame;
    /* 0x068 */ s32 mode;
    /* 0x06C */ u8 pad6C[0xC28];
    /* 0xC94 */ Vec pos[128];
    /* 0x1294 */ s32 prog[128];
    /* 0x1494 */ u8 pad1494[0x100];
    /* 0x1594 */ f32 flicker;
    /* 0x1598 */ u8 pad1598[0xC];
    /* 0x15A4 */ f32 radius_base;
    /* 0x15A8 */ f32 radius_swing;
    /* 0x15AC */ u8 pad15AC[0x4];
    /* 0x15B0 */ f32 scale_base;
    /* 0x15B4 */ f32 scale_swing;
    /* 0x15B8 */ f32 scale_wobble;
    /* 0x15BC */ u8 pad15BC[0x3];
    /* 0x15BF */ u8 alpha;
} FxFunnelOrbsR1Work;

static void fx_funnel_orbs_r1(void* unused, FxFunnelOrbsR1Work* w, FxFnScratch* s)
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

    for (orb = 0; orb < 128; orb++) {
        progress = w->prog[orb];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            w->pos[orb] = s->origin;
            progress = 0;
        }
        if (w->mode < 2) {
            w->pos[orb] = s->origin;
            phase = 0x4000 - progress;
        } else {
            phase = progress;
        }
        radius = w->radius_base + w->radius_swing * math_sin(phase);
        height = radius * math_sin(turn + 0x4000);
        ring_r = radius * math_sin(turn);
        s->scale[orb] = w->scale_base + math_sin(phase) * (w->scale_swing + w->scale_wobble * math_sin(size_ang));
        s->pos2[orb].x = ring_r * math_sin(tilt);
        s->pos2[orb].y = height;
        s->pos2[orb].z = ring_r * math_sin(tilt + 0x4000);
        PSVECAdd(&w->pos[orb], &s->pos2[orb], &s->pos2[orb]);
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
