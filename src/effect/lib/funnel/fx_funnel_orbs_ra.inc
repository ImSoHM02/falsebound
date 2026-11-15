/*
 * fx_funnel_orbs of the Ra effects (z164, z182; 128 orbs at +0xBBC, scratch with a second origin): radius, height
 * and alpha (0x80) are constants and odd frames always flicker. Parameters (z164's are the defaults): RA_OB_KR0,
 * RA_OB_KR1 (radius = KR0 + KR1 * sin), RA_OB_KH0 and RA_OB_H(x) (height = KH0 + sin * RA_OB_H(sin)).
 */
#ifndef RA_OB_KR0
#define RA_OB_KR0 8.0f
#define RA_OB_KR1 96.0f
#define RA_OB_KH0 1.0f
#define RA_OB_H(x) (0.5f + (x))
#endif

static void fx_funnel_orbs_ra(void* unused, FxFnWork_ra* w, FxFnScratch_ra* s)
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
        radius = RA_OB_KR0 + RA_OB_KR1 * math_sin(phase);
        height = radius * math_sin(turn + 0x4000);
        ring_r = radius * math_sin(turn);
        s->scale[orb] = RA_OB_KH0 + math_sin(phase) * RA_OB_H(math_sin(size_ang));
        s->pos2[orb].x = ring_r * math_sin(tilt);
        s->pos2[orb].y = height;
        s->pos2[orb].z = ring_r * math_sin(tilt + 0x4000);
        PSVECAdd(&w->pos[orb], &s->pos2[orb], &s->pos2[orb]);
        if (phase < 0x2000) {
            s->alpha[orb] = 0x80;
        } else {
            s->alpha[orb] = 0x80 * (0x4000 - phase) / 8192;
        }
        if (w->frame % 2 != 0) {
            s->scale[orb] *= 1.2f;
            s->alpha[orb] *= 0.7f;
        }
        size_ang += 0x5853;
        turn += 0x2358;
        tilt += 0x5358;
    }
}
