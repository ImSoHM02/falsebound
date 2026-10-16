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
    s32 e;
    s32 t;
    s32 r;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 rad;
    f32 sy;
    f32 sx;
    f32 k = 1.2f;

    for (e = 0; e < 40; e++) {
        t = w->prog[e];
        if (t <= 0) {
            w->pos[e] = s->origin;
            t = 0;
        } else if (t > 0x4000) {
            t = 0x4000;
        }
        if (w->mode < 2) {
            w->pos[e] = s->origin;
            r = 0x4000 - t;
        } else {
            r = t;
        }
        rad = RA_O40_KR * fn_800A99F4(r);
        sy = rad * fn_800A99F4(a + 0x4000);
        sx = rad * fn_800A99F4(a);
        s->scale[e] = RA_O40_KH0 + fn_800A99F4(r) * (RA_O40_KH1 + (f32)fx_fabs(RA_O40_KW * fn_800A99F4(c)));
        s->pos2[e].x = sx * fn_800A99F4(b);
        s->pos2[e].y = sy;
        s->pos2[e].z = sx * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->pos[e], &s->pos2[e], &s->pos2[e]);
        s->pos3[e].x = k * (sx * fn_800A99F4(b + 0x4853));
        s->pos3[e].y = k * sy;
        s->pos3[e].z = k * (sx * fn_800A99F4(b + 0x10000 - 0x77AD));
        PSVECAdd(&w->pos[e], &s->pos3[e], &s->pos3[e]);
        if (r < 0x2000) {
            s->alpha[e] = 0x18;
        } else {
            s->alpha[e] = (0x4000 - r) * 0x18 / 8192;
        }
        if (w->flicker && w->frame % 2 != 0) {
            s->scale[e] *= 1.2f;
            s->alpha[e] *= 0.7f;
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
