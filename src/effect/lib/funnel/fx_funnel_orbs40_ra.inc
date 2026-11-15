/*
 * fx_funnel_orbs40 of the Ra effects (z164, z182; state at +0xB18, scratch with a second origin): the radius, the
 * scale terms and the alpha (0x18) are constants. Parameters (z164's are the defaults): RA_O40_KR (spiral radius),
 * RA_O40_KH0 / RA_O40_KH1 / RA_O40_KW (scale = KH0 + sin * (KH1 + |KW * sin|)).
 */
#ifndef RA_O40_KR
#define RA_O40_KR 80.0f
#define RA_O40_KW 16.0f
#define RA_O40_KH1 30.0f
#define RA_O40_KH0 20.0f
#endif

static void fx_funnel_orbs40_ra(void* unused, FxFn40Work_ra* w, FxFn40Scratch_ra* s)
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
        radius = RA_O40_KR * math_sin(phase);
        height = radius * math_sin(turn + 0x4000);
        ring_r = radius * math_sin(turn);
        s->scale[orb] = RA_O40_KH0 + math_sin(phase) * (RA_O40_KH1 + (f32)fx_fabs(RA_O40_KW * math_sin(size_ang)));
        s->pos2[orb].x = ring_r * math_sin(tilt);
        s->pos2[orb].y = height;
        s->pos2[orb].z = ring_r * math_sin(tilt + 0x4000);
        PSVECAdd(&w->pos[orb], &s->pos2[orb], &s->pos2[orb]);
        s->pos3[orb].x = k * (ring_r * math_sin(tilt + 0x4853));
        s->pos3[orb].y = k * height;
        s->pos3[orb].z = k * (ring_r * math_sin(tilt + 0x10000 - 0x77AD));
        PSVECAdd(&w->pos[orb], &s->pos3[orb], &s->pos3[orb]);
        if (phase < 0x2000) {
            s->alpha[orb] = 0x18;
        } else {
            s->alpha[orb] = (0x4000 - phase) * 0x18 / 8192;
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
