/*
 * Places z298's ball: 48 points on a sphere round the screen centre whose radius grows with bprog (1.05 x brad on even
 * frames), turning by bspin per frame; the strip widths shrink as bfade grows. A shell library body (like
 * fx_shells2_place) instantiated for one shell: the `[1]` arrays are indexed by the shell counter j (the target's
 * `stbx` alpha store keeps j in a register) and the angles run on one point counter m from the two seeds. As in
 * fx_helix64b_place, bprog is read into p in the shell body and the radius is computed inside the point loop (loop
 * code motion hoists it; this gives the target's entry-block schedule).
 */
static void fx_z298_ball_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    f32 rad;
    f32 y;
    f32 h;
    f32 r;
    s32 a;
    s32 fr;
    s32 sp;
    s32 b;
    s32 m;
    s32 p;
    int j;
    int i;

    sp = w->bspin;
    fr = w->frame;
    a = sp / 4;
    b = a * fr;
    b += 0x407BC;
    a = sp * fr + 0x2B8A3;
    m = 0;
    for (j = 0; j < 1; j++) {
        if (w->frame % 2 != 0) {
            rad = w->brad;
        } else {
            rad = 1.05f * w->brad;
        }
        p = w->bprog;
        s->bcenter[j] = s->org;
        for (i = 0; i < 48; i++) {
            r = (rad * (f32)p) / 16384.0f;
            y = r * math_sin(a + m * 0x6385);
            h = r * math_sin(a + m * 0x6385 + 0x4000);
            s->bpts[j][i].x = h * math_sin(b + m * 0x9364);
            s->bpts[j][i].y = y;
            s->bpts[j][i].z = h * math_sin(b + m * 0x9364 + 0x4000);
            PSVECAdd(&s->bcenter[j], &s->bpts[j][i], &s->bpts[j][i]);
            m++;
        }
        s->balpha[j] = w->balpha;
        s->bw1 = (w->bw1 * (f32)(0x4000 - w->bfade)) / 16384.0f;
        s->bw2 = (w->bw2 * (f32)(0x4000 - w->bfade)) / 16384.0f;
    }
}
