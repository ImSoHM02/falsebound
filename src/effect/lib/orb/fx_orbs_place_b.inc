/*
 * The same spiral placement for the 128 orbs of the small orb ring (variant
 * B: the state at +0x0 of the work area); when the frame counter is odd the
 * scale is multiplied by a constant.
 */
static void fx_orbs_place_b(void* unused, FxOrbWorkB* w, FxOrbScratchB* s)
{
    s32 i;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    s32 t;
    s32 r;
    f32 k;
    f32 ky;
    f32 h;
    f32 kx;

    for (i = 0; i < 128; i++) {
        t = w->prog[i];
        if (t > 0x4000) {
            t = 0x4000;
        } else if (t < 0) {
            t = 0;
        }
        r = 0x4000 - t;
        k = w->radius * fn_800A99F4(r);
        ky = k * fn_800A99F4(a + 0x4000);
        kx = k * fn_800A99F4(a);
        h = w->height + w->wobble * fn_800A99F4(c);
        s->scale[i] = h * fn_800A99F4(r);
        s->pos[i].x = kx * fn_800A99F4(b);
        s->pos[i].y = ky;
        s->pos[i].z = kx * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->center, &s->pos[i], &s->pos[i]);
        if (t < 0x2000) {
            s->alpha[i] = w->alpha * t / 8192;
        } else {
            s->alpha[i] = w->alpha;
        }
        if (w->frame % 2 != 0) {
            s->scale[i] = 1.4f * s->scale[i];
        }
        a += 0x2358;
        b += 0x5358;
        c += 0x5853;
    }
}
