/*
 * Places z298's screen swirl: 65 rings of 33 points round the screen centre (radius i x 400 / 64, angle
 * j x 0x18000 / 32, at z = -633). The plain grid gives the texture coordinates; the twisted grid, which is drawn, turns
 * every ring back by twist x (1 - sin(i x 0x4000 / 64)), so the twist is strongest at the centre.
 */
static void fx_z298_swirl_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    f32 tw;
    f32 r;
    f32 x;
    f32 y;
    s32 a;
    s32 b;
    int i;
    int j;

    for (i = 0; i <= 0x40; i++) {
        r = (f32)((i * 400) / 64);
        tw = (f32)w->twist * (1.0f - math_sin((i * 0x4000) / 64));
        for (j = 0; j <= 0x20; j++) {
            a = (j * 0x18000) / 32;
            x = r * math_sin(a);
            y = r * math_sin(a + 0x4000);
            s->plain[i][j].x = x;
            s->plain[i][j].y = y;
            s->plain[i][j].z = -633.0f;
            b = (s32)((f32)a - tw);
            x = r * math_sin(b);
            y = r * math_sin(b + 0x4000);
            s->twisted[i][j].x = x;
            s->twisted[i][j].y = y;
            s->twisted[i][j].z = -633.0f;
        }
    }
}
