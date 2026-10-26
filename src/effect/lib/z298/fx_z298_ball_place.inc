/*
 * Places z298's ball: 48 points on a sphere round the screen centre whose radius grows with bprog (1.05 x brad on even
 * frames), turning by bspin per frame; the strip widths shrink as bfade grows.
 */
static void fx_z298_ball_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    f32 rad;
    f32 r;
    f32 y;
    f32 h;
    s32 a;
    s32 b;
    int i;
    int j;

    if (w->frame % 2 != 0) {
        rad = w->brad;
    } else {
        rad = 1.05f * w->brad;
    }
    a = w->bspin * w->frame + 0x2B8A3;
    b = (w->bspin / 4) * w->frame + 0x407BC;
    for (j = 0; j < 1; j++) {
        s->bcenter = s->org;
        r = (rad * (f32)w->bprog) / 16384.0f;
        for (i = 0; i < 48; i++) {
            y = r * math_sin(a);
            h = r * math_sin(a + 0x4000);
            s->bpts[i].x = h * math_sin(b);
            s->bpts[i].y = y;
            s->bpts[i].z = h * math_sin(b + 0x4000);
            PSVECAdd(&s->bcenter, &s->bpts[i], &s->bpts[i]);
            a += 0x6385;
            b += 0x9364;
        }
        s->balpha = w->balpha;
        s->bw1 = (w->bw1 * (f32)(0x4000 - w->bfade)) / 16384.0f;
        s->bw2 = (w->bw2 * (f32)(0x4000 - w->bfade)) / 16384.0f;
    }
}
