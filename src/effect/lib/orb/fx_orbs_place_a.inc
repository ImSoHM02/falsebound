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
        k = w->radius * math_sin(r);
        ky = k * math_sin(a + 0x4000);
        kx = k * math_sin(a);
        s->scale[i] = math_sin(r) * (w->height + w->wobble * math_sin(c));
        s->pos[i].x = kx * math_sin(b);
        s->pos[i].y = ky;
        s->pos[i].z = kx * math_sin(b + 0x4000);
        PSVECAdd(&w->center, &s->pos[i], &s->pos[i]);
        if (t < 0x2000) {
            s->alpha[i] = w->alpha * t / 8192;
        } else {
            s->alpha[i] = w->alpha;
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
