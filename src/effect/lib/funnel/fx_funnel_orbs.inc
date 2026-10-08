/*
 * Positions of the 128 orbs of the funnel effect (the state at +0xC6C of the
 * work area; the same spiral as fx_orbs_place_a/b). The progress prog[e] is
 * clamped to 0x4000; at or below 0 the orb's origin is set to the scratch's
 * origin. In modes 0 and 1 the orb runs backwards (r = 0x4000 - t). The radius
 * is kr0 + kr1 * sin(r), the height kh0 + sin(r) * (kh1 + kh2 * sin(c)), and
 * the alpha ramps up over the first half. With `flicker` set, odd frames
 * enlarge the scale by 1.2 and dim the alpha to 0.7.
 */
static void fx_funnel_orbs(void* unused, FxFnWork* w, FxFnScratch* s)
{
    s32 a;
    s32 b;
    s32 c;
    s32 e;
    s32 t;
    s32 r;
    f32 rad;
    f32 sx;
    f32 sy;
    f32 hh;

    a = 0x5863;
    b = 0x2356;
    c = 0x5423;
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
        rad = w->kr0 + w->kr1 * fn_800A99F4(r);
        sy = rad * fn_800A99F4(a + 0x4000);
        sx = rad * fn_800A99F4(a);
        hh = w->kh1 + w->kh2 * fn_800A99F4(c);
        s->scale[e] = w->kh0 + fn_800A99F4(r) * hh;
        s->pos2[e].x = sx * fn_800A99F4(b);
        s->pos2[e].y = sy;
        s->pos2[e].z = sx * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->pos[e], &s->pos2[e], &s->pos2[e]);
        if (r < 0x2000) {
            s->alpha[e] = w->alpha;
        } else {
            s->alpha[e] = w->alpha * (0x4000 - r) / 8192;
        }
        if (w->flicker != 0.0f && w->frame % 2 != 0) {
            s->scale[e] = s->scale[e] * 1.2f;
            s->alpha[e] = (u8)((f32)s->alpha[e] * 0.7f);
        }
        a += 0x2358;
        b += 0x5358;
        c += 0x5853;
    }
}
