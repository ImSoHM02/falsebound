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
    s32 e;
    s32 t;
    s32 r;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 rad;
    f32 sy;
    f32 sx;

    for (e = 0; e < 128; e++) {
        t = w->prog[e];
        if (t > 0x4000) {
            t = 0x4000;
        } else if (t <= 0) {
            w->pos[e] = s->origin;
            t = 0;
        }
        if (w->mode < 2) {
            w->pos[e] = s->origin;
            r = 0x4000 - t;
        } else {
            r = t;
        }
        rad = RA_OB_KR0 + RA_OB_KR1 * fn_800A99F4(r);
        sy = rad * fn_800A99F4(a + 0x4000);
        sx = rad * fn_800A99F4(a);
        s->scale[e] = RA_OB_KH0 + fn_800A99F4(r) * RA_OB_H(fn_800A99F4(c));
        s->pos2[e].x = sx * fn_800A99F4(b);
        s->pos2[e].y = sy;
        s->pos2[e].z = sx * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->pos[e], &s->pos2[e], &s->pos2[e]);
        if (r < 0x2000) {
            s->alpha[e] = 0x80;
        } else {
            s->alpha[e] = 0x80 * (0x4000 - r) / 8192;
        }
        if (w->frame % 2 != 0) {
            s->scale[e] *= 1.2f;
            s->alpha[e] *= 0.7f;
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
