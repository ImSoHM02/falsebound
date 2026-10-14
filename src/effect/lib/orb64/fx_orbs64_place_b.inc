/*
 * Positions of the 64 orbs of ring 2 of the double orb ring: like fx_orbs64_place_a with ring 2's own settings,
 * without the trail, and with the orb raised by a constant 10 and the wobble of the height added to the
 * progress term.
 */
static void fx_orbs64_place_b(void* unused, FxOrb64Work* w, FxOrb64Scratch* s)
{
    s32 i;
    s32 t;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 r;
    f64 h;
    f32 k;
    f32 y;
    f32 v;
    f32 g;
    f32 zero = 0.0f;

    for (i = 0; i < 64; i++) {
        t = w->prog2[i];
        if (t > 0x4000) {
            t = 0x4000;
        } else if (t <= 0) {
            t = 0;
            w->org2[i] = s->org;
        }
        r = w->r2a + w->r2b * fn_800A99F4(a);
        v = fn_800A99F4(t);
        r = v * r;
        v = fn_800A99F4(a + 0x4000);
        h = __fabs(v * r);
        k = w->r2b * fn_800A99F4(t);
        g = fn_800A99F4(a);
        y = 10.0f + g * k;
        r = w->r2d + w->r2e * fn_800A99F4(c);
        v = fn_800A99F4(t);
        s->scale2[i] = w->r2c + (f32)__fabs(v * r);
        s->pos2[i].x = y * fn_800A99F4(b);
        s->pos2[i].y = (f32)h + 40.0f * fn_800A99F4(t);
        s->pos2[i].z = y * fn_800A99F4(b + 0x4000);
        if (t < 0x2000) {
            s->alpha2[i] = w->col2[3];
        } else {
            s->alpha2[i] = w->col2[3] * (0x4000 - t) / 8192;
        }
        if (w->flick2 != zero) {
            if (w->frame % 2 != 0) {
                s->scale2[i] *= 1.2f;
                s->alpha2[i] *= 0.7f;
            }
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
