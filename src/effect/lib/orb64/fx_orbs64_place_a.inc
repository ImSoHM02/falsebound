/*
 * Positions of the 64 orbs of ring 1 of the double orb ring (FxOrb64Work / FxOrb64Scratch). An orb with progress 0
 * (not started) is born at the origin of the scratch; progress is clamped to 0..0x4000. The orb is on a
 * flattened spiral: radius from a wobble of angle a, height from the progress, scale from the wobble of angle c
 * and the progress; the trail point is 1.2 times further out, shifted by a fixed angle. The alpha is the ring's
 * alpha up to half progress and then fades; with `flick1` set the odd frames enlarge and dim the orbs.
 */
static void fx_orbs64_place_a(void* unused, FxOrb64Work* w, FxOrb64Scratch* s)
{
    s32 i;
    s32 t;
    s32 a = 0x4863;
    s32 b = 0x3356;
    s32 c = 0x5423;
    f32 k;
    f32 r;
    f32 h;
    f32 cx;
    f64 cs;
    f32 zero = 0.0f;

    for (i = 0; i < 64; i++) {
        t = w->prog1[i];
        if (t <= 0) {
            t = 0;
            w->org1[i] = s->org;
        } else if (t > 0x4000) {
            t = 0x4000;
        }
        r = w->r1a + w->r1b * fn_800A99F4(a);
        k = fn_800A99F4(t);
        h = (f32)__fabs(k * r);
        r = w->r1b * fn_800A99F4(t);
        cx = fn_800A99F4(a);
        cx = cx * r;
        cx = w->r1c + cx;
        cs = __fabs(w->r1f * fn_800A99F4(c));
        r = fn_800A99F4(t);
        r = r * (w->r1e + (f32)cs);
        s->scale1[i] = w->r1d + r;
        s->pos1[i].x = cx * fn_800A99F4(b);
        s->pos1[i].y = h;
        s->pos1[i].z = cx * fn_800A99F4(b + 0x4000);
        s->trail1[i].x = 1.2f * (cx * fn_800A99F4(b + 0x4853));
        s->trail1[i].y = 1.2f * h;
        s->trail1[i].z = 1.2f * (cx * fn_800A99F4(b + 0x8853));
        if (t < 0x2000) {
            s->alpha1[i] = w->col1[3];
        } else {
            s->alpha1[i] = w->col1[3] * (0x4000 - t) / 8192;
        }
        if (w->flick1 != zero) {
            if (w->frame % 2 != 0) {
                s->scale1[i] *= 1.2f;
                s->alpha1[i] *= 0.7f;
            }
        }
        c += 0x4853;
        a += 0x3358;
        b += 0x5358;
    }
}
