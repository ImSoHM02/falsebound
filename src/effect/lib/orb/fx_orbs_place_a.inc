/*
 * Positions of the 128 orbs of the large orb ring (variant A: the state at
 * +0x330 of the work area). Each orb has a progress value (0..0x4000, clamped)
 * that moves it from the centre outwards on a spiral: the angles advance by
 * fixed steps per orb, the radius follows the sine of the remaining progress
 * and wobbles; the position is stored relative to the centre. Its scale is
 * sin(remaining) times the wobbling height, and its alpha ramps up over the
 * first half of the progress.
 */
static void fx_orbs_place_a(void* unused, FxOrbWorkA* w, FxOrbScratchA* s)
{
    s32 i;
    s32 t;
    s32 r;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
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
        a += 0x2358;
        b += 0x5358;
        c += 0x5853;
    }
}
